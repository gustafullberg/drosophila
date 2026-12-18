#include <string.h>
#include "search_nullwindow.h"
#include "defines.h"
#include "hashtable.h"
#include "search.h"
#include "eval.h"
#include "moveorder.h"
#include "clock.h"
#include "see.h"

static inline short SEARCH_transpositiontable_retrieve(const hashtable_t *hashtable, const bitboard_t hash, const unsigned char depth, const unsigned char ply, short beta, move_t *best_move, int *cutoff);
static inline void SEARCH_transpositiontable_store(hashtable_t *hashtable, const bitboard_t hash, const unsigned char depth, const unsigned char ply, short best_score, move_t best_move, const short beta);
static inline short SEARCH_eval(const chess_state_t *state, search_state_t *search_state);

static short SEARCH_move(const chess_state_t *state, search_state_t *search_state, unsigned char depth, unsigned char ply, move_t move, int move_number, int do_futility_pruning, int num_checkers, short best_score, short beta)
{
    short score;
    move_t next_move;

    /* Apply move */
    chess_state_t next_state = *state;
    STATE_apply_move(&next_state, move);

    /* Futility pruning */
    if(do_futility_pruning) {
        if(move_number > 1 && !MOVE_IS_CAPTURE_OR_PROMOTION(move) && best_score > -SEARCH_MATE_THRESHOLD && !SEARCH_is_check(&next_state, next_state.player)) {
            return best_score;
        }
    }

    HISTORY_push(search_state->history, next_state.hash);
    if(HISTORY_is_repetition(search_state->history, next_state.halfmove_clock, ply+1) || EVAL_draw(&next_state)) {
        /* Draw detected */
        score = 0;
        search_state->pv_table[ply+1].size = 0;
    } else {
        /* Late move reduction */
        unsigned char R;
        if(move_number < 4 || depth < 3 || MOVE_IS_CAPTURE_OR_PROMOTION(move) || num_checkers) R = 0;
        else if(move_number < 12 || depth <= 3) R = 1;
        else if(move_number < 16 || depth <= 4) R = 2;
        else R = 3;

        /* Reduced search */
        if(R) {
            score = -SEARCH_nullwindow(&next_state, search_state, depth-1-R, ply+1, &next_move, -beta+1);
        }

        /* Full search */
        if(!R || score > best_score) {
            score = -SEARCH_nullwindow(&next_state, search_state, depth-1, ply+1, &next_move, -beta+1);
        }
    }
    HISTORY_pop(search_state->history);

    return score;
}

/* Alpha-Beta search with Nega Max and null-window */
short SEARCH_nullwindow(const chess_state_t *state, search_state_t *search_state, unsigned char depth, unsigned char ply, move_t *move, short beta)
{
    *move = 0;
    if(ply >= MAX_SEARCH_DEPTH) {
        search_state->pv_table[MAX_SEARCH_DEPTH].size = 0;
        return SEARCH_eval(state, search_state);
    }
    search_state->pv_table[ply].size = 0;

    /* Check if time is up */
    search_state->next_clock_check--;
    if(search_state->next_clock_check <= 0 && search_state->check_time) {
        search_state->next_clock_check = SEARCH_ITERATIONS_BETWEEN_CLOCK_CHECK;
        if(CLOCK_time_passed(search_state->start_time_ms) >= search_state->time_for_move_ms) {
            search_state->abort_search = 1;
        }
    }
    if(search_state->abort_search) {
        return 0;
    }

    /* We will query the transition table soon, time to prefetch */
    HASHTABLE_transition_prefetch(search_state->hashtable, state->hash);

    /* Is playing side in check? */
    bitboard_t block_check, pinners, pinned;
    int num_checkers = STATE_checkers_and_pinners(state, &block_check, &pinners, &pinned);

    /* Check extension */
    if(num_checkers) {
        depth += 1;
    }

    /* Quiescence search */
    if(depth == 0) {
        return SEARCH_nullwindow_quiescence(state, search_state, ply, beta);
    }

    /* Query the transposition table */
    int cutoff = 0;
    short ttable_score = SEARCH_transpositiontable_retrieve(search_state->hashtable, state->hash, depth, ply, beta, move, &cutoff);
    if(cutoff && ply > 0) {
        return ttable_score;
    }

    short static_eval = SEARCH_eval(state, search_state);

    /* Reverse futility pruning */
    if(ply > 0 && depth <= 4 && !num_checkers && beta > -SEARCH_MATE_THRESHOLD && beta < SEARCH_MATE_THRESHOLD) {
        short eval = static_eval - 15 * depth;
        if(eval > beta) {
            return eval;
        }
    }

    short best_score = SEARCH_MIN_RESULT(ply);

    /* Null move pruning */
    if(ply > 0 && depth >= 3 && state->last_move && !num_checkers && !STATE_risk_zugzwang(state) && static_eval >= beta) {
        unsigned char R_plus_1 = ((depth > 5) ? 4 : 3);
        chess_state_t next_state = *state;
        STATE_apply_move(&next_state, 0);
        move_t next_move;
        short score = -SEARCH_nullwindow(&next_state, search_state, depth-R_plus_1, ply+1, &next_move, -beta+1);
        if(score >= beta) {
            return beta;
        }
    }

    if(best_score < beta) {
        /* Generate and rate moves */
        move_t moves[256];
        int num_moves = STATE_generate_moves(state, num_checkers, block_check, pinners, pinned, moves);
        MOVEORDER_rate_moves(state, moves, num_moves, *move, search_state->killer_move[ply], search_state->history_heuristic[state->player]);

        /* Check if node is eligible for futility pruning */
        int do_futility_pruning = 0;
        if(ply > 0 && depth <= 3 && !num_checkers) {
            const int margin[4] = { 0, 20, 25, 30 };
            if(beta > static_eval + margin[depth]) {
                do_futility_pruning = 1;
            }
        }

        /* Iterate over all moves */
        for(int i = 0; i < num_moves; i++) {
            /* Pick move with the highest score */
            MOVEORDER_best_move_first(&moves[i], num_moves - i);

            short score = SEARCH_move(state, search_state, depth, ply, moves[i], i, do_futility_pruning, num_checkers, best_score, beta);

            /* Check if score improved by this move */
            if(score > best_score) {
                best_score = score;
                *move = moves[i];

                search_state->pv_table[ply].moves[0] = *move;
                memcpy(&search_state->pv_table[ply].moves[1], search_state->pv_table[ply+1].moves, search_state->pv_table[ply+1].size * sizeof(move_t));
                search_state->pv_table[ply].size = 1 + search_state->pv_table[ply+1].size;

                /* Beta-cuttoff */
                if(best_score >= beta) {
                    if(!MOVE_IS_CAPTURE_OR_PROMOTION(*move)) {
                        /* Killer move */
                        if(*move != search_state->killer_move[ply][0]) {
                            search_state->killer_move[ply][1] = search_state->killer_move[ply][0];
                            search_state->killer_move[ply][0] = *move;
                        }
                        /* History heuristic */
                        search_state->history_heuristic[state->player][MOVE_GET_POS_FROM(*move)][MOVE_GET_POS_TO(*move)] += depth*depth;
                    }
                    break;
                }
            }
        }

        /* Detect checkmate and stalemate */
        if(num_moves == 0) {
            if(num_checkers) {
                /* Checkmate (worst case) */
            } else {
                /* Stalemate */
                best_score = 0;
            }
        }
    }

    /* Store the result in the transposition table */
    if(!search_state->abort_search) {
        SEARCH_transpositiontable_store(search_state->hashtable, state->hash, depth, ply, best_score, *move, beta);
    }

    /* Return score */
    return best_score;
}

/* Alpha-Beta quiescence search with Nega Max and null-window */
short SEARCH_nullwindow_quiescence(const chess_state_t *state, search_state_t *search_state, unsigned char ply, short beta)
{
    int num_moves;
    int i;
    short score;
    short best_score;
    chess_state_t next_state;
    move_t moves[256];

    /* Is playing side in check? */
    bitboard_t block_check, pinners, pinned;
    int num_checkers = STATE_checkers_and_pinners(state, &block_check, &pinners, &pinned);

    if(num_checkers) best_score = SEARCH_MIN_RESULT(ply);
    else {
        /* Stand-pat */
        best_score = SEARCH_eval(state, search_state);
        search_state->num_nodes_searched++;
        if(best_score >= beta) {
            return best_score;
        }
    }

    /* Generate and rate moves (captures and promotions only) */
    if(num_checkers) {
        num_moves = STATE_generate_moves(state, num_checkers, block_check, pinners, pinned, moves);
    } else {
        num_moves = STATE_generate_moves_quiescence(state, num_checkers, block_check, pinners, pinned, moves);
    }
    MOVEORDER_rate_moves_quiescence(state, moves, num_moves);

    for(i = 0; i < num_moves; i++) {
        /* Pick move with the highest score */
        MOVEORDER_best_move_first(&moves[i], num_moves - i);

        /* Prune all captures with SEE < 0 */
        if(!MOVE_IS_PROMOTION(moves[i]) && !num_checkers) {
            if(SEE_capture_less_valuable(moves[i]) && see(state, moves[i]) < 0) {
                continue;
            }
        }

        next_state = *state;
        STATE_apply_move(&next_state, moves[i]);

        score = -SEARCH_nullwindow_quiescence(&next_state, search_state, ply+1, -beta+1);
        if(score > best_score) {
            best_score = score;
            if(best_score >= beta) {
                /* Beta-cuttoff */
                break;
            }
        }
    }

    return best_score;
}

static inline short SEARCH_transpositiontable_retrieve(const hashtable_t *hashtable, const bitboard_t hash, const unsigned char depth, const unsigned char ply, short beta, move_t *best_move, int *cutoff)
{
    transposition_entry_t *ttentry = HASHTABLE_transition_retrieve(hashtable, hash);
    if(ttentry) {
        *best_move = ttentry->best_move;

        if(ttentry->depth >= depth) {
            short score = ttentry->score;
            if(score <= -SEARCH_MATE_THRESHOLD) score += ply;
            else if(score >= SEARCH_MATE_THRESHOLD) score -= ply;
            if((ttentry->type_and_age & TTABLE_TYPE_MASK) == TTABLE_TYPE_UPPER_BOUND) {
                if(score < beta) {
                    *cutoff = 1;
                    return score;
                }
            } else { /* TTABLE_TYPE_LOWER_BOUND */
                if(score >= beta) {
                    *cutoff = 1;
                    return score;
                }
            }
        }

        *cutoff = 0;
    }

    return 0;
}

static inline void SEARCH_transpositiontable_store(hashtable_t *hashtable, const bitboard_t hash, const unsigned char depth, const unsigned char ply, short best_score, move_t best_move, const short beta)
{
    unsigned char type = best_score < beta ? TTABLE_TYPE_UPPER_BOUND : TTABLE_TYPE_LOWER_BOUND;
    if(best_score <= -SEARCH_MATE_THRESHOLD) best_score -= ply;
    else if(best_score >= SEARCH_MATE_THRESHOLD) best_score += ply;
    HASHTABLE_transition_store(hashtable, hash, depth, type, best_score, best_move);
}

static inline short SEARCH_eval(const chess_state_t *state, search_state_t *search_state)
{
    const bitboard_t index_mask = ((bitboard_t)1 << 16) - 1;
    const bitboard_t key_mask = ~index_mask;
    const bitboard_t index = state->hash & index_mask;
    const bitboard_t key = state->hash & key_mask;
    const bitboard_t key_val = search_state->eval_cache[index];

    if(state->halfmove_clock < 100 && (key_val & key_mask) == key) {
        return key_val & index_mask;
    }

    short score = EVAL_evaluate_board(state);
    if(state->halfmove_clock < 100) {
        bitboard_t new_key_val = key | ((bitboard_t)score & index_mask);
        search_state->eval_cache[index] = new_key_val;
    }
    return score;
}
