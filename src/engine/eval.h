#ifndef EVAL_H
#define EVAL_H

#include "state.h"

/* Material value */
#define PAWN_VALUE      20
#define KNIGHT_VALUE    65
#define BISHOP_VALUE    65
#define ROOK_VALUE     100
#define QUEEN_VALUE    195
#define BISHOP_PAIR     10

extern const short piecesquare[7][64];

typedef struct {
    struct {
        int pawn_midgame[64];
        int pawn_endgame[64];
        int knight_midgame[64];
        int knight_endgame[64];
        int bishop_midgame[64];
        int bishop_endgame[64];
        int rook_midgame[64];
        int rook_endgame[64];
        int queen_midgame[64];
        int queen_endgame[64];
        int king_midgame[64];
        int king_endgame[64];
    } psq;
    struct {
        int knight[9];
        int bishop[14];
        int rook_o[15];
        int rook_e[15];
        int queen_o[28];
        int queen_e[28];
    } mobility;
    struct {
        int pawn[5];
        int knight[5];
        int bishop[5];
        int rook[5];
    } threat;
    struct {
        int knight[32];
        int bishop[32];
        int rook[32];
        int queen[32];
    } pressure;
    struct {
        int pawn_guards_minor;
        int pawn_guards_pawn;
        int pawn_shield_1;
        int pawn_shield_2;
        int pawn_passed_o;
        int pawn_passed_e;
        int pawn_passed_dist_kings_diff_e;
        int pawn_passed_dist_own_king_e;
        int pawn_passed_unblocked;
        int pawn_passed_unreachable_e;
        int pawn_isolated_o;
        int pawn_isolated_e;
        int knight_reduction;
        int knight_outpost_o;
        int knight_outpost_e;
        int bishop_outpost_o;
        int bishop_outpost_e;
        int rook_open_file_o;
        int rook_open_file_e;
        int rook_halfopen_file_o;
        int rook_halfopen_file_e;
        int rook_rearmost_pawn_o;
        int rook_rearmost_pawn_e;
        int tempo;
    } positional;
} eval_param_t;

extern eval_param_t param;

#define NUM_EVAL_PARAM (sizeof(eval_param_t) / sizeof(int))
#define EVAL_MAX_TRACE_TERMS 256

typedef struct {
    short idx;
    double coeff;
} eval_trace_term_t;

typedef struct {
    double base_score;
    int num_terms;
    eval_trace_term_t terms[EVAL_MAX_TRACE_TERMS];
} eval_trace_t;

short EVAL_evaluate_board(const chess_state_t *s);
int   EVAL_position_is_attacked(const chess_state_t *s, const int color, const int pos);
int   EVAL_draw(const chess_state_t *s);

short EVAL_evaluate_board_trace(const chess_state_t *s, eval_trace_t *trace);

#endif
