#include "eval.h"
#include <stddef.h>
#include "movegen.h"

eval_param_t param =
{
    .psq = {
        .pawn_midgame =
        {
            0,  0,  0,  0,  0,  0,  0,  0,
           -4, -5, -5, -4, -2, -1,  0, -5,
           -6, -6, -5, -4, -2, -4, -1, -3,
           -4, -5, -4, -2, -2, -1, -3, -3,
           -2, -3, -2, -3,  0,  1,  0,  0,
            2,  1,  2,  2,  3,  6,  3,  3,
            1,  1,  1,  2,  1,  1,  0,  0,
            0,  0,  0,  0,  0,  0,  0,  0
        },
        .pawn_endgame =
        {
            0,  0,  0,  0,  0,  0,  0,  0,
           -1, -2, -1, -1,  1,  0, -2, -3,
           -2, -2, -2, -2, -1, -1, -3, -3,
           -1, -1, -2, -2, -2, -2, -2, -2,
            0,  0, -1, -2, -2, -1,  0,  0,
            2,  4,  2,  1,  2,  2,  3,  3,
            1,  0,  4,  3,  3,  2,  1,  2,
            0,  0,  0,  0,  0,  0,  0,  0
        },
        .knight_midgame =
        {
           -1, -4, -2, -1,  0,  0, -3, -1,
           -2, -1, -1,  1,  1,  0,  0,  0,
           -4, -2, -1,  1,  3,  1,  1, -1,
           -1,  0,  2,  4,  4,  3,  2,  0,
            0,  1,  3,  6,  3,  5,  1,  1,
            0,  0,  2,  2,  2,  2,  0,  0,
           -1, -1,  0,  0, -1,  1,  0,  0,
           -4,  0, -1, -1,  0, -1,  0, -2
        },
        .knight_endgame =
        {
           -1, -2, -1, -1, -1, -1,  0,  0,
           -1,  0, -1, -1, -1,  0,  0,  0,
           -1, -1,  0,  1,  1, -1, -1,  0,
            0,  0,  2,  2,  3,  1,  1,  0,
            0,  1,  2,  3,  3,  2,  1,  0,
            0,  0,  1,  1,  1,  0,  0,  0,
            0,  0,  0,  0, -1,  0,  0, -1,
           -2,  0,  0, -1,  0, -1,  0, -1
        },
        .bishop_midgame =
        {
           -1,  2,  0, -1,  0, -1,  0,  0,
            0,  0,  1,  0,  1,  2,  4,  1,
           -2,  0,  1,  1,  1,  1,  1,  0,
           -1, -2, -1,  3,  2, -1, -1,  0,
           -1, -1,  0,  3,  2,  1, -2, -1,
           -1,  0,  0,  1,  0,  1,  0,  0,
           -2, -1, -1, -1, -1, -1, -1, -1,
           -1,  0, -1, -1, -1, -1,  0, -1
        },
        .bishop_endgame =
        {
           -1,  0, -1, -1, -1,  0,  0, -1,
            0, -1, -1,  0,  0,  0, -1, -1,
            0,  0,  1,  1,  2,  1,  0,  0,
            0,  0,  1,  2,  2,  1,  0, -1,
            0,  1,  1,  2,  1,  1,  0,  0,
            0,  0,  0,  0,  0,  1,  0,  0,
           -1,  0,  0,  0, -1,  0,  0, -1,
            0,  0,  0,  0,  0, -1,  0, -1
        },
        .rook_midgame =
        {
           -4, -3, -3, -2, -1, -1,  0, -4,
           -3, -2, -1, -1, -1,  0,  1, -2,
           -3, -2, -2, -2, -1, -1,  1,  0,
           -2, -1, -1, -1, -1, -2,  0, -1,
           -1,  0, -1,  0,  0,  0,  0,  0,
           -1,  0,  0, -1,  0,  0,  1,  1,
           -1,  0,  0,  0, -1,  1,  1,  1,
            0,  0,  0,  0,  0,  0,  0,  0
        },
        .rook_endgame =
        {
            1,  0,  1,  0, -1, -1, -1,  0,
            0,  0,  0,  0, -1, -1, -1, -1,
            0,  0,  0,  0,  0, -1, -1, -1,
            1,  1,  1,  1,  1,  0,  1,  0,
            2,  1,  2,  1,  0,  0,  1,  1,
            2,  2,  2,  1,  1,  1,  1,  0,
            2,  2,  3,  2,  1,  2,  2,  1,
            2,  2,  2,  2,  1,  1,  2,  2
        },
        .queen_midgame =
        {
           -2, -3, -3, -2, -2, -3, -1, -1,
           -1, -1,  0,  1,  1,  1,  1,  0,
           -1,  0,  0,  0,  0,  1,  3,  1,
           -1, -1, -1,  1,  1,  0,  1,  1,
           -1,  0,  0, -1,  0,  0,  0,  0,
           -1,  0,  0,  0,  0,  2,  1,  1,
           -1, -2, -1, -1, -1,  0,  0,  1,
           -3, -1,  0,  0,  0,  0,  0, -1
        },
        .queen_endgame =
        {
           -1, -1, -1, -1, -1, -1,  0,  0,
           -1, -1, -1, -1, -1, -1, -1,  0,
           -1,  0,  0,  0,  1,  0,  0,  0,
            0,  0,  1,  1,  1,  1,  1,  0,
            0,  0,  1,  2,  2,  2,  1,  1,
            0,  0,  1,  2,  2,  2,  0,  1,
            0,  0,  1,  1,  1,  1,  1,  1,
           -1, -1,  0,  0,  0,  0,  0,  0
        },
        .king_midgame =
        {
            1,  5,  2, -6,  2, -7,  1, -1,
            2,  2,  2,  0,  0,  1,  5,  4,
            0,  0, -1, -1, -1, -1,  0, -2,
            0,  0,  0, -1, -1, -1, -1, -1,
            0,  0,  0,  0,  0,  0,  0,  0,
            0,  0,  0,  0,  0,  0,  0,  0,
            0,  0,  0,  0,  0,  0,  0,  0,
            0,  0,  0,  0,  0,  0,  0,  0
        },
        .king_endgame =
        {
           -3, -4, -3, -4, -4, -3, -4, -7,
           -1, -1, -1, -1, -1, -1, -1, -2,
           -2, -1, -1,  0,  1,  0,  0, -2,
           -1,  0,  1,  2,  2,  2,  1, -1,
            0,  1,  2,  3,  3,  3,  3,  0,
            0,  2,  2,  2,  3,  3,  3,  1,
            0,  1,  1,  1,  1,  2,  2,  1,
           -1,  0,  0,  0,  0,  0,  0,  0
        },
    },
    .mobility = {
        .knight  = { -6, -3, -1,  1,  3,  4,  5,  6,  5 },
        .bishop  = { -7, -5, -3, -1,  0,  1,  2,  2,  3,  3,  3,  3,  2,  1 },
        .rook_o  = { -9, -6, -5, -4, -4, -5, -3, -3, -2, -1, -1,  0,  1,  1,  0 },
        .rook_e  = { -2, -1, -1, -1,  0,  2,  3,  4,  4,  5,  6,  6,  6,  6,  6 },
        .queen_o = {  0, -1, -3, -4, -4, -4, -4, -3, -3, -2, -2, -1, -1,  0,  0,  1,  1,  1,  1,  2,  2,  2,  1,  1,  0,  0,  0,  0 },
        .queen_e = {  0,  0,  0,  0, -1, -1, -1, -1, -1, -1, -1,  0,  0,  1,  1,  2,  2,  3,  3,  3,  3,  2,  2,  1,  1,  0,  0,  0 },
    },
    .threat = {
        .pawn    = {  0,  2,  2,  2,  2 },
        .knight  = { -1,  0,  6,  7,  6 },
        .bishop  = {  0,  4,  0,  6,  8 },
        .rook    = {  1,  2,  3,  0,  8 },
    },
    .pressure = {
        .knight  = {  0,  4,  4,  3,  2,  0,  0,  0 },
        .bishop  = {  0,  0,  4,  2,  1,  2,  2,  1 },
        .rook    = {  0,  4,  5,  3,  1,  1,  1,  2 },
        .queen   = {  0,  0, 11,  5,  2,  0, -1,  0 },
    },
    .positional = {
        .pawn_guards_minor             = 2,
        .pawn_guards_pawn              = 2,
        .pawn_shield_1                 = 4,
        .pawn_shield_2                 = 2,
        .pawn_passed_o                 = 7,
        .pawn_passed_e                 = 8,
        .pawn_passed_dist_kings_diff_e = 7,
        .pawn_passed_dist_own_king_e   = 4,
        .pawn_passed_unblocked         = 7,
        .pawn_passed_unreachable_e     = 10,
        .pawn_isolated_o               = -2,
        .pawn_isolated_e               = -3,
        .knight_reduction              = 1,
        .rook_open_file_o              = 4,
        .rook_open_file_e              = 3,
        .rook_halfopen_file_o          = 1,
        .rook_halfopen_file_e          = 2,
        .rook_rearmost_pawn_o          = -1,
        .rook_rearmost_pawn_e          = 2,
        .tempo                         = 5,
    }
};

const int pawn_passed_scaling[8] = { 0, 13, 28, 63, 115, 177, 255, 0 };
const int pressure_scaling_midgame[5] = { 0, 10, 26, 39, 55 };

typedef struct {
    float c[NUM_EVAL_PARAM];
    float c_o[NUM_EVAL_PARAM];
    float c_e[NUM_EVAL_PARAM];
    int base_score;
    int game_progress;
} trace_accum_t;

#define PARAM_INDEX(field) ((short)(offsetof(eval_param_t, field) / sizeof(int)))

static const short sign[2] = { 1, -1 };

/* Game progress: 256 = opening, 0 = endgame */
static int EVAL_game_progress(short material[2])
{
    const int m_hi = 2 * (QUEEN_VALUE + 2 * ROOK_VALUE + BISHOP_VALUE);
    const int m_lo = 2 * (2 * KNIGHT_VALUE);
    const int sum_material = material[WHITE] + material[BLACK];
    if(sum_material > m_hi) {
        return 256;
    } else if(sum_material < m_lo) {
        return 0;
    } else {
        return 256 * (sum_material - m_lo) / (m_hi - m_lo);
    }
}

void EVAL_pawn_types(const chess_state_t *s, bitboard_t attack[NUM_COLORS], bitboard_t *passedPawns, bitboard_t *isolatedPawns)
{
    bitboard_t pawns[2];
    bitboard_t frontFill[2];
    bitboard_t attackSpan[2];
    bitboard_t attackFrontFill[2];
    bitboard_t attackFileFill[2];

    /* Location of pawns */
    pawns[WHITE] = s->bitboard[WHITE_PIECES+PAWN];
    pawns[BLACK] = s->bitboard[BLACK_PIECES+PAWN];

    /* Squares attacked by pawns */
    attack[WHITE] = ((pawns[WHITE] & ~(BITBOARD_FILE<<0)) << 7) | ((pawns[WHITE] & ~(BITBOARD_FILE<<7)) << 9);
    attack[BLACK] = ((pawns[BLACK] & ~(BITBOARD_FILE<<0)) >> 9) | ((pawns[BLACK] & ~(BITBOARD_FILE<<7)) >> 7);

    /* Front-fill */
    frontFill[WHITE] = BITBOARD_fill_north(pawns[WHITE]);
    frontFill[BLACK] = BITBOARD_fill_south(pawns[BLACK]);

    /* Attack-span */
    attackSpan[WHITE] = BITBOARD_fill_north(attack[WHITE]);
    attackSpan[BLACK] = BITBOARD_fill_south(attack[BLACK]);

    /* Combined front-fill and attack-span */
    attackFrontFill[WHITE] = frontFill[WHITE] | attackSpan[WHITE];
    attackFrontFill[BLACK] = frontFill[BLACK] | attackSpan[BLACK];

    /* Fill in both directions */
    attackFileFill[WHITE] = BITBOARD_fill_south(attackSpan[WHITE]);
    attackFileFill[BLACK] = BITBOARD_fill_north(attackSpan[BLACK]);

    /* Passed pawns */
    *passedPawns = (pawns[WHITE] & ~attackFrontFill[BLACK]) |
                   (pawns[BLACK] & ~attackFrontFill[WHITE]);

    /* Isolated pawns */
    *isolatedPawns = (pawns[WHITE] & ~attackFileFill[WHITE]) |
                     (pawns[BLACK] & ~attackFileFill[BLACK]);
}

static short EVAL_pawn_shield(const chess_state_t *s, trace_accum_t *acc)
{
    const bitboard_t white_queenside = 0x000000000000000E;
    const bitboard_t white_kingside  = 0x00000000000000E0;
    const bitboard_t black_queenside = 0x0E00000000000000;
    const bitboard_t black_kingside  = 0xE000000000000000;
    short score = 0;

    if(s->bitboard[WHITE_PIECES+KING] & white_queenside) {
        score += BITBOARD_count_bits((white_queenside <<  8) & s->bitboard[WHITE_PIECES+PAWN]) * param.positional.pawn_shield_1;
        score += BITBOARD_count_bits((white_queenside << 16) & s->bitboard[WHITE_PIECES+PAWN]) * param.positional.pawn_shield_2;
        if(acc) acc->c_o[PARAM_INDEX(positional.pawn_shield_1)] += BITBOARD_count_bits((white_queenside <<  8) & s->bitboard[WHITE_PIECES+PAWN]);
        if(acc) acc->c_o[PARAM_INDEX(positional.pawn_shield_2)] += BITBOARD_count_bits((white_queenside << 16) & s->bitboard[WHITE_PIECES+PAWN]);
    } else if(s->bitboard[WHITE_PIECES+KING] & white_kingside) {
        score += BITBOARD_count_bits((white_kingside <<  8) & s->bitboard[WHITE_PIECES+PAWN]) * param.positional.pawn_shield_1;
        score += BITBOARD_count_bits((white_kingside << 16) & s->bitboard[WHITE_PIECES+PAWN]) * param.positional.pawn_shield_2;
        if(acc) acc->c_o[PARAM_INDEX(positional.pawn_shield_1)] += BITBOARD_count_bits((white_kingside <<  8) & s->bitboard[WHITE_PIECES+PAWN]);
        if(acc) acc->c_o[PARAM_INDEX(positional.pawn_shield_2)] += BITBOARD_count_bits((white_kingside << 16) & s->bitboard[WHITE_PIECES+PAWN]);
    }

    if(s->bitboard[BLACK_PIECES+KING] & black_queenside) {
        score -= BITBOARD_count_bits((black_queenside >>  8) & s->bitboard[BLACK_PIECES+PAWN]) * param.positional.pawn_shield_1;
        score -= BITBOARD_count_bits((black_queenside >> 16) & s->bitboard[BLACK_PIECES+PAWN]) * param.positional.pawn_shield_2;
        if(acc) acc->c_o[PARAM_INDEX(positional.pawn_shield_1)] -= BITBOARD_count_bits((black_queenside >>  8) & s->bitboard[BLACK_PIECES+PAWN]);
        if(acc) acc->c_o[PARAM_INDEX(positional.pawn_shield_2)] -= BITBOARD_count_bits((black_queenside >> 16) & s->bitboard[BLACK_PIECES+PAWN]);
    } else if(s->bitboard[BLACK_PIECES+KING] & black_kingside) {
        score -= BITBOARD_count_bits((black_kingside >>  8) & s->bitboard[BLACK_PIECES+PAWN]) * param.positional.pawn_shield_1;
        score -= BITBOARD_count_bits((black_kingside >> 16) & s->bitboard[BLACK_PIECES+PAWN]) * param.positional.pawn_shield_2;
        if(acc) acc->c_o[PARAM_INDEX(positional.pawn_shield_1)] -= BITBOARD_count_bits((black_kingside >>  8) & s->bitboard[BLACK_PIECES+PAWN]);
        if(acc) acc->c_o[PARAM_INDEX(positional.pawn_shield_2)] -= BITBOARD_count_bits((black_kingside >> 16) & s->bitboard[BLACK_PIECES+PAWN]);
    }

    return score;
}

static inline short EVAL_evaluate_board_impl(const chess_state_t *s, trace_accum_t *acc)
{
    short pawn_material_score[NUM_COLORS] = { 0, 0 };
    short material_score[NUM_COLORS]      = { 0, 0 };
    short positional_score[NUM_COLORS]    = { 0, 0 };
    short positional_score_o[NUM_COLORS]  = { 0, 0 };
    short positional_score_e[NUM_COLORS]  = { 0, 0 };
    bitboard_t pieces;
    bitboard_t pos_bitboard;

    if(EVAL_draw(s)) return 0;

    int rearmost_pawn[NUM_COLORS];
    rearmost_pawn[WHITE] = s->bitboard[WHITE_PIECES+PAWN] ? BITBOARD_GET_RANK(BITBOARD_find_bit(s->bitboard[WHITE_PIECES+PAWN])) : -1;
    rearmost_pawn[BLACK] = s->bitboard[BLACK_PIECES+PAWN] ? BITBOARD_GET_RANK(BITBOARD_find_bit_reversed(s->bitboard[BLACK_PIECES+PAWN])) : -1;

    bitboard_t pawnAttacks[2], passedPawns, isolatedPawns;
    EVAL_pawn_types(s, pawnAttacks, &passedPawns, &isolatedPawns);

    /* Kings */
    int king_pos[NUM_COLORS];
    bitboard_t king_zone[NUM_COLORS];
    king_pos[WHITE] = BITBOARD_find_bit(s->bitboard[WHITE_PIECES + KING]);
    king_pos[BLACK] = BITBOARD_find_bit(s->bitboard[BLACK_PIECES + KING]);
    king_zone[WHITE] = bitboard_king[king_pos[WHITE]];
    king_zone[WHITE] |= king_zone[WHITE] << 8;
    king_zone[BLACK] = bitboard_king[king_pos[BLACK]];
    king_zone[BLACK] |= king_zone[BLACK] >> 8;

    for(int color = WHITE; color <= BLACK; color++) {
        int pos_mask = color * 0x38;
        const bitboard_t *own = &s->bitboard[NUM_TYPES*color];
        const bitboard_t *opp = &s->bitboard[NUM_TYPES*(color^1)];
        bitboard_t own_pieces = own[ALL];
        bitboard_t opp_pieces = opp[ALL];
        bitboard_t diagonal_sliders = own[BISHOP] | own[QUEEN];
        bitboard_t straight_sliders = own[ROOK] | own[QUEEN];
        int num_king_attackers = 0;
        int king_pressure = 0;
        short kp_idx[16];

        /* Pawns */
        pieces = own[PAWN];
        while(pieces) {
            int rank;
            int pos = BITBOARD_find_bit(pieces);
            pos_bitboard = BITBOARD_POSITION(pos);
            rank = BITBOARD_GET_RANK(pos^pos_mask);
            pawn_material_score[color] += PAWN_VALUE;
            positional_score_o[color] += param.psq.pawn_midgame[pos^pos_mask];
            if(acc) acc->c_o[PARAM_INDEX(psq.pawn_midgame) + (pos^pos_mask)] += sign[color];
            positional_score_e[color] += param.psq.pawn_endgame[pos^pos_mask];
            if(acc) acc->c_e[PARAM_INDEX(psq.pawn_endgame) + (pos^pos_mask)] += sign[color];
            positional_score_o[color] += (pos_bitboard & pawnAttacks[color]) ? param.positional.pawn_guards_pawn : 0; /* Guarded by other pawn */
            if(acc) acc->c_o[PARAM_INDEX(positional.pawn_guards_pawn)] += (pos_bitboard & pawnAttacks[color]) ? sign[color] : 0;
            for(int type = PAWN; type <= QUEEN; type++) {
                positional_score[color] += param.threat.pawn[type] * BITBOARD_count_bits(pawnAttacks[color] & opp[type]);
                if(acc) acc->c[PARAM_INDEX(threat.pawn) + type] += BITBOARD_count_bits(pawnAttacks[color] & opp[type]) * sign[color];
            }

            /* Passed pawn */
            if(pos_bitboard & passedPawns) {
                int scale_factor = pawn_passed_scaling[rank];
                float scale = scale_factor / 256.0f * sign[color];

                /* Initial bonus for passed pawn */
                short bonus_o = (short)param.positional.pawn_passed_o;
                if(acc) acc->c_o[PARAM_INDEX(positional.pawn_passed_o)] += scale;
                short bonus_e = (short)param.positional.pawn_passed_e;
                if(acc) acc->c_e[PARAM_INDEX(positional.pawn_passed_e)] += scale;

                /* Distance to kings */
                int dist_own_king = distance[king_pos[color]][pos];
                int dist_opp_king = distance[king_pos[color^1]][pos];
                bonus_e += (dist_opp_king - dist_own_king) * param.positional.pawn_passed_dist_kings_diff_e;
                if(acc) acc->c_e[PARAM_INDEX(positional.pawn_passed_dist_kings_diff_e)] += (dist_opp_king - dist_own_king) * scale;
                bonus_e += dist_own_king * param.positional.pawn_passed_dist_own_king_e;
                if(acc) acc->c_e[PARAM_INDEX(positional.pawn_passed_dist_own_king_e)] += dist_own_king * scale;

                /* Unblocked? */
                if((bitboard_pawn_move[color][pos] & s->bitboard[OCCUPIED]) == 0) {
                    bonus_e += param.positional.pawn_passed_unblocked;
                    if(acc) acc->c_e[PARAM_INDEX(positional.pawn_passed_unblocked)] += scale;

                    /* Unreachable by opponent king? */
                    int dist_prom = 7 - rank;
                    int prom_pos = (pos^pos_mask) + dist_prom * 8;
                    int dist_prom_opp_king = distance[king_pos[color^1]^pos_mask][prom_pos] - (color != s->player);
                    bonus_e += param.positional.pawn_passed_unreachable_e * (dist_prom < dist_prom_opp_king);
                    if(acc) acc->c_e[PARAM_INDEX(positional.pawn_passed_unreachable_e)] += (dist_prom < dist_prom_opp_king) * scale;
                }

                positional_score_o[color] += (short)((bonus_o * scale_factor) >> 8);
                positional_score_e[color] += (short)((bonus_e * scale_factor) >> 8);
            }

            /* Isolated pawn */
            if(pos_bitboard & isolatedPawns) {
                positional_score_o[color] += param.positional.pawn_isolated_o;
                if(acc) acc->c_o[PARAM_INDEX(positional.pawn_isolated_o)] += sign[color];
                positional_score_e[color] += param.positional.pawn_isolated_e;
                if(acc) acc->c_e[PARAM_INDEX(positional.pawn_isolated_e)] += sign[color];
            }

            pieces ^= pos_bitboard;
        }

        /* Knights */
        pieces = own[KNIGHT];
        int num_opp_pawns = BITBOARD_count_bits(opp[PAWN]);
        while(pieces) {
            int pos = BITBOARD_find_bit(pieces);
            pos_bitboard = BITBOARD_POSITION(pos);
            material_score[color] += KNIGHT_VALUE;
            positional_score[color] += -(8 - num_opp_pawns) * param.positional.knight_reduction;
            if(acc) acc->c[PARAM_INDEX(positional.knight_reduction)] += -(8 - num_opp_pawns) * sign[color];
            positional_score_o[color] += param.psq.knight_midgame[pos^pos_mask];
            if(acc) acc->c_o[PARAM_INDEX(psq.knight_midgame) + (pos^pos_mask)] += sign[color];
            positional_score_e[color] += param.psq.knight_endgame[pos^pos_mask];
            if(acc) acc->c_e[PARAM_INDEX(psq.knight_endgame) + (pos^pos_mask)] += sign[color];
            bitboard_t mobility_moves = bitboard_knight[pos] & ~(own_pieces | pawnAttacks[color^1]);
            int piece_mobility = BITBOARD_count_bits(mobility_moves);
            positional_score[color] += param.mobility.knight[piece_mobility];
            if(acc) acc->c[PARAM_INDEX(mobility.knight) + piece_mobility] += sign[color];
            positional_score_o[color] += (pos_bitboard & pawnAttacks[color]) ? param.positional.pawn_guards_minor : 0; /* Guarded by pawn */
            if(acc) acc->c_o[PARAM_INDEX(positional.pawn_guards_minor)] += (pos_bitboard & pawnAttacks[color]) ? sign[color] : 0;
            for(int type = PAWN; type <= QUEEN; type++) {
                positional_score[color] += param.threat.knight[type] * BITBOARD_count_bits(bitboard_knight[pos] & opp[type]);
                if(acc) acc->c[PARAM_INDEX(threat.knight) + type] += BITBOARD_count_bits(bitboard_knight[pos] & opp[type]) * sign[color];
            }
            if(mobility_moves & king_zone[color^1]) {
                int d = (int)distance[king_pos[color^1]][pos];
                king_pressure += param.pressure.knight[d];
                if(acc) kp_idx[num_king_attackers] = PARAM_INDEX(pressure.knight) + d;
                ++num_king_attackers;
            }
            pieces ^= pos_bitboard;
        }

        /* Bishops */
        pieces = own[BISHOP];
        if((pieces & BITBOARD_BLACK_SQ) && (pieces & BITBOARD_WHITE_SQ)) {
            /* Bishops on white/black squares => pair bonus */
            material_score[color] += BISHOP_PAIR;
        }
        while(pieces) {
            int pos = BITBOARD_find_bit(pieces);
            pos_bitboard = BITBOARD_POSITION(pos);
            material_score[color] += BISHOP_VALUE;
            positional_score_o[color] += param.psq.bishop_midgame[pos^pos_mask];
            if(acc) acc->c_o[PARAM_INDEX(psq.bishop_midgame) + (pos^pos_mask)] += sign[color];
            positional_score_e[color] += param.psq.bishop_endgame[pos^pos_mask];
            if(acc) acc->c_e[PARAM_INDEX(psq.bishop_endgame) + (pos^pos_mask)] += sign[color];
            bitboard_t moves, captures;
            MOVEGEN_bishop(pos, own_pieces & ~diagonal_sliders, opp_pieces, &moves, &captures);
            bitboard_t mobility_moves = (moves | captures) & ~pawnAttacks[color^1];
            int piece_mobility = BITBOARD_count_bits(mobility_moves);
            positional_score[color] += param.mobility.bishop[piece_mobility];
            if(acc) acc->c[PARAM_INDEX(mobility.bishop) + piece_mobility] += sign[color];
            positional_score_o[color] += (pos_bitboard & pawnAttacks[color]) ? param.positional.pawn_guards_minor : 0; /* Guarded by pawn */
            if(acc) acc->c_o[PARAM_INDEX(positional.pawn_guards_minor)] += (pos_bitboard & pawnAttacks[color]) ? sign[color] : 0;
            for(int type = PAWN; type <= QUEEN; type++) {
                positional_score[color] += param.threat.bishop[type] * BITBOARD_count_bits(captures & opp[type]);
                if(acc) acc->c[PARAM_INDEX(threat.bishop) + type] += BITBOARD_count_bits(captures & opp[type]) * sign[color];
            }
            if(mobility_moves & king_zone[color^1]) {
                int d = (int)distance[king_pos[color^1]][pos];
                king_pressure += param.pressure.bishop[d];
                if(acc) kp_idx[num_king_attackers] = PARAM_INDEX(pressure.bishop) + d;
                ++num_king_attackers;
            }
            pieces ^= pos_bitboard;
        }

        /* Rooks */
        pieces = own[ROOK];
        while(pieces) {
            bitboard_t file;
            int pos = BITBOARD_find_bit(pieces);
            material_score[color] += ROOK_VALUE;
            positional_score_o[color] += param.psq.rook_midgame[pos^pos_mask];
            if(acc) acc->c_o[PARAM_INDEX(psq.rook_midgame) + (pos^pos_mask)] += sign[color];
            positional_score_e[color] += param.psq.rook_endgame[pos^pos_mask];
            if(acc) acc->c_e[PARAM_INDEX(psq.rook_endgame) + (pos^pos_mask)] += sign[color];
            bitboard_t moves, captures;
            MOVEGEN_rook(pos, own_pieces & ~straight_sliders, opp_pieces, &moves, &captures);
            bitboard_t mobility_moves = (moves | captures) & ~pawnAttacks[color^1];
            int piece_mobility = BITBOARD_count_bits(mobility_moves);
            positional_score_o[color] += param.mobility.rook_o[piece_mobility];
            if(acc) acc->c_o[PARAM_INDEX(mobility.rook_o) + piece_mobility] += sign[color];
            positional_score_e[color] += param.mobility.rook_e[piece_mobility];
            if(acc) acc->c_e[PARAM_INDEX(mobility.rook_e) + piece_mobility] += sign[color];
            for(int type = PAWN; type <= QUEEN; type++) {
                positional_score[color] += param.threat.rook[type] * BITBOARD_count_bits(captures & opp[type]);
                if(acc) acc->c[PARAM_INDEX(threat.rook) + type] += BITBOARD_count_bits(captures & opp[type]) * sign[color];
            }
            if(mobility_moves & king_zone[color^1]) {
                int d = (int)distance[king_pos[color^1]][pos];
                king_pressure += param.pressure.rook[d];
                if(acc) kp_idx[num_king_attackers] = PARAM_INDEX(pressure.rook) + d;
                ++num_king_attackers;
            }

            /* Check for (half-)open files */
            file = (BITBOARD_FILE << BITBOARD_GET_FILE(pos));
            if((file & own[PAWN]) == 0) {
                if((file & opp[PAWN]) == 0) {
                    /* Open file */
                    positional_score_o[color] += param.positional.rook_open_file_o;
                    positional_score_e[color] += param.positional.rook_open_file_e;
                    if(acc) acc->c_o[PARAM_INDEX(positional.rook_open_file_o)] += sign[color];
                    if(acc) acc->c_e[PARAM_INDEX(positional.rook_open_file_e)] += sign[color];
                } else {
                    /* Half-open file */
                    positional_score_o[color] += param.positional.rook_halfopen_file_o;
                    positional_score_e[color] += param.positional.rook_halfopen_file_e;
                    if(acc) acc->c_o[PARAM_INDEX(positional.rook_halfopen_file_o)] += sign[color];
                    if(acc) acc->c_e[PARAM_INDEX(positional.rook_halfopen_file_e)] += sign[color];
                }
            }

            /* Rooks on the rank of the opponents rearmost pawns */
            if(BITBOARD_GET_RANK(pos) == rearmost_pawn[color^1]) {
                positional_score_o[color] += param.positional.rook_rearmost_pawn_o;
                positional_score_e[color] += param.positional.rook_rearmost_pawn_e;
                if(acc) acc->c_o[PARAM_INDEX(positional.rook_rearmost_pawn_o)] += sign[color];
                if(acc) acc->c_e[PARAM_INDEX(positional.rook_rearmost_pawn_e)] += sign[color];
            }

            pieces ^= BITBOARD_POSITION(pos);
        }

        /* Queens */
        pieces = own[QUEEN];
        while(pieces) {
            bitboard_t moves_b, captures_b, moves_r, captures_r;
            int pos = BITBOARD_find_bit(pieces);
            material_score[color] += QUEEN_VALUE;
            positional_score_o[color] += param.psq.queen_midgame[pos^pos_mask];
            if(acc) acc->c_o[PARAM_INDEX(psq.queen_midgame) + (pos^pos_mask)] += sign[color];
            positional_score_e[color] += param.psq.queen_endgame[pos^pos_mask];
            if(acc) acc->c_e[PARAM_INDEX(psq.queen_endgame) + (pos^pos_mask)] += sign[color];
            MOVEGEN_bishop(pos, own_pieces & ~diagonal_sliders, opp_pieces, &moves_b, &captures_b);
            MOVEGEN_rook(pos, own_pieces & ~straight_sliders, opp_pieces, &moves_r, &captures_r);
            bitboard_t mobility_moves = (moves_b | captures_b | moves_r | captures_r) & ~pawnAttacks[color^1];
            int piece_mobility = BITBOARD_count_bits(mobility_moves);
            positional_score_o[color] += param.mobility.queen_o[piece_mobility];
            if(acc) acc->c_o[PARAM_INDEX(mobility.queen_o) + piece_mobility] += sign[color];
            positional_score_e[color] += param.mobility.queen_e[piece_mobility];
            if(acc) acc->c_e[PARAM_INDEX(mobility.queen_e) + piece_mobility] += sign[color];
            if(mobility_moves & king_zone[color^1]) {
                int d = (int)distance[king_pos[color^1]][pos];
                king_pressure += param.pressure.queen[d];
                if(acc) kp_idx[num_king_attackers] = PARAM_INDEX(pressure.queen) + d;
                ++num_king_attackers;
            }
            pieces ^= BITBOARD_POSITION(pos);
        }

        /* King */
        positional_score_o[color] += param.psq.king_midgame[king_pos[color]^pos_mask];
        if(acc) acc->c_o[PARAM_INDEX(psq.king_midgame) + (king_pos[color]^pos_mask)] += sign[color];
        positional_score_e[color] += param.psq.king_endgame[king_pos[color]^pos_mask];
        if(acc) acc->c_e[PARAM_INDEX(psq.king_endgame) + (king_pos[color]^pos_mask)] += sign[color];

        int num_king_attackers_clamped = num_king_attackers > 4 ? 4 : num_king_attackers;
        positional_score_o[color] += (king_pressure * pressure_scaling_midgame[num_king_attackers_clamped]) >> 4;
        if(acc && num_king_attackers > 0) {
            float scale = (pressure_scaling_midgame[num_king_attackers_clamped] / 16.0f) * sign[color];
            for(int i = 0; i < num_king_attackers; i++) {
                acc->c_o[kp_idx[i]] += scale;
            }
        }
    }

    short score = 0;
    score += pawn_material_score[WHITE] - pawn_material_score[BLACK];
    score += material_score[WHITE] - material_score[BLACK];
    if(acc) acc->base_score = score;
    score += positional_score[WHITE] - positional_score[BLACK];

    /* Pawn shield */
    positional_score_o[WHITE] += EVAL_pawn_shield(s, acc);

    /* Add positional scores weighted by the progress of the game */
    int game_progress = EVAL_game_progress(material_score);
    if(acc) acc->game_progress = game_progress;
    score += (game_progress * (positional_score_o[WHITE] - positional_score_o[BLACK]) +
             (256 - game_progress) * (positional_score_e[WHITE] - positional_score_e[BLACK])) / 256;

    /* Invert score for black player */
    score *= sign[(int)(s->player)];

    /* Add a bonus for the side with the right to move next */
    score += param.positional.tempo;
    if(acc) acc->c[PARAM_INDEX(positional.tempo)] += sign[s->player];

    return score;
}

int EVAL_position_is_attacked(const chess_state_t *s, const int color, const int pos)
{
    const int player = color;
    const int own_index = player * NUM_TYPES;
    const int opponent_index = NUM_TYPES - own_index;

    bitboard_t attackers;

    /* Is attacked by pawns */
    attackers = bitboard_pawn_capture[player][pos] & s->bitboard[opponent_index + PAWN];
    if(attackers) {
        return 1;
    }

    /* Is attacked by knights */
    attackers = bitboard_knight[pos] & s->bitboard[opponent_index + KNIGHT];
    if(attackers) {
        return 1;
    }

    /* Is attacked by sliders (bishop, rook, queen)? */
    bitboard_t occupied = s->bitboard[OCCUPIED] ^ s->bitboard[own_index + KING];
    attackers = (bitboard_bishop[pos] & (s->bitboard[opponent_index + BISHOP] | s->bitboard[opponent_index + QUEEN])) |
                (bitboard_rook[pos]   & (s->bitboard[opponent_index + ROOK]   | s->bitboard[opponent_index + QUEEN]));
    while(attackers) {
        int attack_pos = BITBOARD_find_bit(attackers);
        if((bitboard_between[attack_pos][pos] & occupied) == 0) {
            return 1;
        }
        attackers ^= BITBOARD_POSITION(attack_pos);
    }

    /* Is attacked by king */
    attackers = bitboard_king[pos] & s->bitboard[opponent_index + KING];
    if(attackers) {
        return 1;
    }

    return 0;
}

/* Returns non-zero if draw may be claimed due to insufficient material or fifty move rule */
int EVAL_draw(const chess_state_t *s)
{
    int num_pieces = BITBOARD_count_bits(s->bitboard[OCCUPIED]);

    switch(num_pieces){
    case 2:
        /* Only kings left */
        return 1;

    case 3:
        /* KN-K or KB-K */
        if(s->bitboard[WHITE_PIECES+KNIGHT] | s->bitboard[WHITE_PIECES+BISHOP] | s->bitboard[BLACK_PIECES+KNIGHT] | s->bitboard[BLACK_PIECES+BISHOP]) {
            return 1;
        }
        break;

    case 4:
        /* KB-KB (same color) */
        if(s->bitboard[WHITE_PIECES+BISHOP] && s->bitboard[BLACK_PIECES+BISHOP]) {
            bitboard_t bishops = s->bitboard[WHITE_PIECES+BISHOP] | s->bitboard[BLACK_PIECES+BISHOP];
            if(((bishops & BITBOARD_WHITE_SQ) == 0) || ((bishops & BITBOARD_BLACK_SQ) == 0)) {
                return 1;
            }
        }
        break;
    }

    return (s->halfmove_clock >= 100);
}

short EVAL_evaluate_board(const chess_state_t *s) {
    return EVAL_evaluate_board_impl(s, NULL);
}

short EVAL_evaluate_board_trace(const chess_state_t *s, eval_trace_t *trace) {
    trace_accum_t acc = {0};
    double score = EVAL_evaluate_board_impl(s, &acc);

    float phase = acc.game_progress / 256.0f;
    float player = (float)sign[s->player];

    trace->base_score = player * (double)acc.base_score;
    trace->num_terms = 0;

    for(int i = 0; i < NUM_EVAL_PARAM; ++i) {
        if(acc.c[i] == 0 && acc.c_o[i] == 0 && acc.c_e[i] == 0) continue;
        double coeff = player * (acc.c[i] + phase * acc.c_o[i] + (1.0 - phase) * acc.c_e[i]);
        if(coeff != 0.0) {
            trace->terms[trace->num_terms].idx = i;
            trace->terms[trace->num_terms].coeff = coeff;
            trace->num_terms++;
        }
    }

    return score;
}
