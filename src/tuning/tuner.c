#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "bitboard.h"
#include "engine.h"
#include "state.h"
#include "search.h"
#include "eval.h"
#include "fen.h"

typedef struct {
    float target;
    float base_score;
    int term_offset;
    int num_terms;
} trace_pos_t;

typedef struct {
    trace_pos_t *pos;
    int num_pos;
    int pos_size;

    eval_trace_term_t *terms;
    int num_terms;
    int terms_size;
} dataset_t;

extern eval_param_t param;

void dataset_add(dataset_t *d, const eval_trace_t *trace, float target) {
    if(d->num_pos == d->pos_size) {
        // Allocate more memory for positions.
        d->pos_size = d->pos_size ? d->pos_size * 2 : 1024;
        d->pos = realloc(d->pos, d->pos_size * sizeof(trace_pos_t));
    }

    if(d->num_terms + trace->num_terms > d->terms_size) {
        // Allocate more memory for terms.
        d->terms_size = d->terms_size ? d->terms_size * 2 : 1024;
        d->terms = realloc(d->terms, d->terms_size * sizeof(eval_trace_term_t));
    }

    trace_pos_t *p = &d->pos[d->num_pos++];
    p->target = target;
    p->base_score = trace->base_score;
    p->term_offset = d->num_terms;
    p->num_terms = trace->num_terms;
    for(int i = 0; i < trace->num_terms; i++) {
        d->terms[d->num_terms++] = trace->terms[i];
    }
}

double eval_position(const dataset_t *d, int index, const double *w) {
    const trace_pos_t *p = &d->pos[index];
    double score = p->base_score;
    for(int i = 0; i < p->num_terms; i++) {
        eval_trace_term_t t = d->terms[p->term_offset + i];
        score += t.coeff * w[t.idx];
    }
    return score;
}

double eval_loss(const dataset_t *d, const double *w, double K) {
    double loss = 0.0;
    for(int i = 0; i < d->num_pos; i++) {
        double score = eval_position(d, i, w);
        double pred = 1.0 / (1.0 + exp(-K * score));
        const double epsilon = 1e-12;
        if(pred < epsilon) pred = epsilon;
        if(pred > 1 - epsilon) pred = 1 - epsilon;
        double target = d->pos[i].target;
        loss -= target * log(pred) + (1.0 - target) * log(1.0 - pred);
    }

    return loss / d->num_pos;
}

double find_k(const dataset_t *d, const double *w) {
    double lo = 0.005;
    double hi = 0.2;
    const double phi = 0.6180339887498949;
    double x1 = hi - phi * (hi - lo);
    double x2 = lo + phi * (hi - lo);
    double f1 = eval_loss(d, w, x1);
    double f2 = eval_loss(d, w, x2);

    for(int i = 0; i < 30; i++) {
        if(f1 < f2) {
            hi = x2;
            x2 = x1;
            f2 = f1;
            x1 = hi - phi * (hi - lo);
            f1 = eval_loss(d, w, x1);
        } else {
            lo = x1;
            x1 = x2;
            f1 = f2;
            x2 = lo + phi * (hi - lo);
            f2 = eval_loss(d, w, x2);
        }
    }

    return 0.5 * (lo + hi);
}

/* Full-batch Adam. */
void train(const dataset_t *data_train, const dataset_t *data_validation) {
    double w[NUM_EVAL_PARAM];
    double best_w[NUM_EVAL_PARAM];
    double m[NUM_EVAL_PARAM] = {0};
    double v[NUM_EVAL_PARAM] = {0};
    double grad[NUM_EVAL_PARAM];

#if 0
    /* Initialize from integer parameters */
    {
        const int *p = (const int*)&param;
        for(int i = 0; i < NUM_EVAL_PARAM; i++) w[i] = p[i];
    }
    double K = find_k(data_validation, w);
#else
    /* Initialize with fixed K and zeroed parameters */
    double K = 0.031416;
    memset(w, 0, sizeof(w));
#endif

    double best_val = eval_loss(data_validation, w, K);
    memcpy(best_w, w, sizeof(w));
    fprintf(stderr, "K = %f, initial train = %f, initial validation = %f\n", K, eval_loss(data_train, w, K), best_val);

    double lr = 0.2;
    const double beta1 = 0.9;
    const double beta2 = 0.999;
    const double eps = 1e-8;
    const double l2 = 1e-7;
    const int max_epochs = 500;
    double prev_train_loss = 1e9;

    for(int epoch = 1; epoch <= max_epochs; epoch++) {
        memset(grad, 0, sizeof(grad));
        double train_loss = 0.0;

        #pragma omp parallel for reduction(+:train_loss, grad[:NUM_EVAL_PARAM]) schedule(guided)
        for(int i = 0; i < data_train->num_pos; i++) {
            const trace_pos_t *pos = &data_train->pos[i];
            const eval_trace_term_t *terms = &data_train->terms[pos->term_offset];

            double score = pos->base_score;
            for(int j = 0; j < pos->num_terms; j++) {
                score += terms[j].coeff * w[terms[j].idx];
            }
            double pred = 1.0 / (1.0 + exp(-K * score));
            double dLds = K * (pred - pos->target);

            for(int j = 0; j < pos->num_terms; j++) {
                grad[terms[j].idx] += dLds * terms[j].coeff;
            }

            const double epsilon = 1e-12;
            if(pred < epsilon) pred = epsilon;
            if(pred > 1 - epsilon) pred = 1 - epsilon;
            train_loss -= pos->target * log(pred) + (1.0 - pos->target) * log(1.0 - pred);
        }

        train_loss /= data_train->num_pos;

        double bc1 = 1.0 - pow(beta1, epoch);
        double bc2 = 1.0 - pow(beta2, epoch);
        for(int i = 0; i < NUM_EVAL_PARAM; i++) {
            double g = grad[i] / data_train->num_pos + l2 * w[i];
            m[i] = beta1 * m[i] + (1.0 - beta1) * g;
            v[i] = beta2 * v[i] + (1.0 - beta2) * g * g;
            double m_hat = m[i] / bc1;
            double v_hat = v[i] / bc2;
            w[i] -= lr * m_hat / (sqrt(v_hat) + eps);
        }

        lr *= 0.9995;

        double val_loss = eval_loss(data_validation, w, K);
        if(val_loss < best_val) {
            best_val = val_loss;
            memcpy(best_w, w, sizeof(w));
        }
        fprintf(stderr, "Epoch %d, train = %f, validation = %f, best validation = %f, learning rate = %f\r", epoch, train_loss, val_loss, best_val, lr);
    }

    /* Round weights back to integers. */
    {
       int *p = (int*)&param;
       double w_rounded[NUM_EVAL_PARAM];
       for(int i = 0; i < NUM_EVAL_PARAM; i++) {
           p[i] = llround(best_w[i]);
           w_rounded[i] = p[i];
       }

       fprintf(stderr, "\nQuantized weight validation loss %f\n", eval_loss(data_validation, w_rounded, K));
    }
}

void parse_pgn(FILE *f, dataset_t *data_train, dataset_t *data_validation) {
    /* File size */
    fseek(f, 0, SEEK_END);
    long file_size = ftell(f);
    fseek(f, 0, SEEK_SET);

    /* Read and close file */
    char *buf = malloc(file_size + 1);
    fread(buf, 1, file_size, f);
    fclose(f);
    buf[file_size] = '\0';

    engine_state_t *engine;
    ENGINE_create(&engine);

    char game[1024*100];
    const char *game_end = buf;
    const char *game_start;
    int game_number = 0;
    do {
        /* Find start of game */
        game_start = strstr(game_end, "\n\n");
        if(!game_start) break;
        game_start += 2;

        /* Find end of game */
        game_end = strstr(game_start, "\n\n") + 2;

        ENGINE_reset(engine);

        /* Game result */
        float result;
        if(game_end[-3] == '0') result = 1.0f;
        else if(game_end[-3] == '1') result = 0.0f;
        else if(game_end[-3] == '2') result = 0.5f;
        else {
            fprintf(stderr, "Error: Could not parse file\n");
            exit(1);
        }

        int game_len = game_end - game_start;
        strncpy(game, game_start, game_len);
        game[game_len] = '\0';
        if(game_end - game_start - 2 > sizeof(game) ) {
            fprintf(stderr, "\ntoo small game buffer\n");
            exit(1);
        }

        ++game_number;
        //printf("Game: %d\n", game_number);

        /* Parse game */
        char *s = game;
        char *t;
        int comment = 0;
        int half_moves = 0;
        char *save_ptr;
        while((t = strtok_r(s, " \n", &save_ptr))) {
            s = NULL;
            int len = strlen(t);
            if(len == 0) continue;
            if(t[0] == '{') {
                comment = 1;
            }
            if(t[len-1] == '}') {
                comment = 0;
                continue;
            }
            if(comment) continue;

            if(t[0] >= '0' && t[0] <= '9') continue;

            int r = ENGINE_apply_move_san(engine, t);
            if(r == ENGINE_RESULT_ILLEGAL_MOVE) {
                fprintf(stderr, "\nInvalid move \"%s\"\n", t);
                exit(1);
            }

            half_moves++;
            if(half_moves < 20) continue;

            /* Evaluate position */
            const chess_state_t *state = ENGINE_get_internal_state(engine);
            if(SEARCH_is_check(state, state->player) || EVAL_draw(state)) continue;
            int pos_from, pos_to, promotion_type;
            short quiescence_score = ENGINE_search(engine, 1, 3600*1000, 0, 0, &pos_from, &pos_to, &promotion_type);
            short score = EVAL_evaluate_board(state);
            if(score != quiescence_score) continue;

            eval_trace_t trace;
            short trace_score = EVAL_evaluate_board_trace(state, &trace);

            double dot = trace.base_score;
            const int *p = (const int *)&param;
            for(int i = 0; i < trace.num_terms; i++) {
                dot += trace.terms[i].coeff * (double)p[trace.terms[i].idx];
            }

            if(fabs(dot - trace_score) > 5.0) {
                fprintf(stderr, "Trace mismatch! eval=%d dot=%f\n", trace_score, dot);
                exit(1);
            }

            float target = half_moves % 2 == 0 ? result : 1.0f - result;

            dataset_t *d = game_number % 10 == 0 ? data_validation : data_train;
            dataset_add(d, &trace, target);
        }
    } while(1);

    ENGINE_destroy(engine);
    free(buf);
}

void parse_fen(FILE *f, dataset_t *data_train, dataset_t *data_validation) {
    BITBOARD_init();
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    int counter = 0;
    chess_state_t state;
    while((read = getline(&line, &len, f)) != -1) {
        int ok = FEN_read(&state, line);
        if(!ok) {
            fprintf(stderr, "Failed to parse FEN!\n");
            exit(1);
        }

        float result;
        sscanf(strchr(line, '[') + 1, "%f", &result);
        float target = state.player == 0 ? result : 1.0f - result;

        float eval;
        if(sscanf(strchr(line, ']') + 1, "%f", &eval) == 1) {
            eval = state.player == 0 ? eval : -eval;
            float eval_prob = 1.0 / (1.0 + exp(-eval / 290.0));
            target = 0.8 * target + 0.2 * eval_prob;
        }

        eval_trace_t trace;
        short trace_score = EVAL_evaluate_board_trace(&state, &trace);

        double dot = trace.base_score;
        const int *p = (const int *)&param;
        for(int i = 0; i < trace.num_terms; i++) {
            dot += trace.terms[i].coeff * (double)p[trace.terms[i].idx];
        }

        if(fabs(dot - trace_score) > 10.0) {
            fprintf(stderr, "Trace mismatch! eval=%d dot=%f\n", trace_score, dot);
            exit(1);
        }

        dataset_t *d = counter % 10 == 0 ? data_validation : data_train;
        dataset_add(d, &trace, target);

        counter++;
    }
}

void print_value(int val)
{
    if(val >= 0) printf(" ");
    if(val < 10 && val > -10) printf(" ");
    printf("%d", val);
}

void print_psq(char *name, int psq[64])
{
    printf("        .%s =\n", name);
    printf("        {\n");
    for(int i = 0; i < 8; i++) {
        printf("          ");
        for(int j = 0; j < 8; j++) {
            print_value(psq[8*i+j]);
            if(i != 7 || j != 7) printf(",");
        }
        printf("\n");
    }
    printf("        },\n");
}

void print_mob(char *name, int *mob, int size)
{
    int len = size / sizeof(int);
    printf("        .%s", name);
    for(int i = 0; i < 8 - (int)strlen(name); i++) printf(" ");
    printf("= {");
    for(int i = 0; i < len; i++) {
        print_value(mob[i]);
        if(i < len - 1) printf(",");
    }
    printf(" },\n");
}

void print_params()
{
    printf("#include \"eval.h\"\n\n");
    printf("eval_param_t param =\n{\n");
    printf("    .psq = {\n");
    print_psq("pawn_midgame", param.psq.pawn_midgame);
    print_psq("pawn_endgame", param.psq.pawn_endgame);
    print_psq("knight_midgame", param.psq.knight_midgame);
    print_psq("knight_endgame", param.psq.knight_endgame);
    print_psq("bishop_midgame", param.psq.bishop_midgame);
    print_psq("bishop_endgame", param.psq.bishop_endgame);
    print_psq("rook_midgame", param.psq.rook_midgame);
    print_psq("rook_endgame", param.psq.rook_endgame);
    print_psq("queen_midgame", param.psq.queen_midgame);
    print_psq("queen_endgame", param.psq.queen_endgame);
    print_psq("king_midgame", param.psq.king_midgame);
    print_psq("king_endgame", param.psq.king_endgame);
    printf("    },\n");
    printf("    .mobility = {\n");
    print_mob("knight", param.mobility.knight, sizeof(param.mobility.knight));
    print_mob("bishop", param.mobility.bishop, sizeof(param.mobility.bishop));
    print_mob("rook_o", param.mobility.rook_o, sizeof(param.mobility.rook_o));
    print_mob("rook_e", param.mobility.rook_e, sizeof(param.mobility.rook_e));
    print_mob("queen_o", param.mobility.queen_o, sizeof(param.mobility.queen_o));
    print_mob("queen_e", param.mobility.queen_e, sizeof(param.mobility.queen_e));
    printf("    },\n");
    printf("    .threat = {\n");
    print_mob("pawn", param.threat.pawn, sizeof(param.threat.pawn));
    print_mob("knight", param.threat.knight, sizeof(param.threat.knight));
    print_mob("bishop", param.threat.bishop, sizeof(param.threat.bishop));
    print_mob("rook", param.threat.rook, sizeof(param.threat.rook));
    printf("    },\n");
    printf("    .pressure = {\n");
    print_mob("knight", param.pressure.knight, sizeof(param.pressure.knight));
    print_mob("bishop", param.pressure.bishop, sizeof(param.pressure.bishop));
    print_mob("rook", param.pressure.rook, sizeof(param.pressure.rook));
    print_mob("queen", param.pressure.queen, sizeof(param.pressure.queen));
    printf("    },\n");
    printf("    .positional = {\n");
    printf("        .pawn_guards_minor             = %d,\n", param.positional.pawn_guards_minor);
    printf("        .pawn_guards_pawn              = %d,\n", param.positional.pawn_guards_pawn);
    printf("        .pawn_shield_1                 = %d,\n", param.positional.pawn_shield_1);
    printf("        .pawn_shield_2                 = %d,\n", param.positional.pawn_shield_2);
    printf("        .pawn_passed_o                 = %d,\n", param.positional.pawn_passed_o);
    printf("        .pawn_passed_e                 = %d,\n", param.positional.pawn_passed_e);
    printf("        .pawn_passed_dist_kings_diff_e = %d,\n", param.positional.pawn_passed_dist_kings_diff_e);
    printf("        .pawn_passed_dist_own_king_e   = %d,\n", param.positional.pawn_passed_dist_own_king_e);
    printf("        .pawn_passed_unblocked         = %d,\n", param.positional.pawn_passed_unblocked);
    printf("        .pawn_passed_unreachable_e     = %d,\n", param.positional.pawn_passed_unreachable_e);
    printf("        .pawn_isolated_o               = %d,\n", param.positional.pawn_isolated_o);
    printf("        .pawn_isolated_e               = %d,\n", param.positional.pawn_isolated_e);
    printf("        .knight_reduction              = %d,\n", param.positional.knight_reduction);
    printf("        .knight_outpost_o              = %d,\n", param.positional.knight_outpost_o);
    printf("        .knight_outpost_e              = %d,\n", param.positional.knight_outpost_e);
    printf("        .bishop_outpost_o              = %d,\n", param.positional.bishop_outpost_o);
    printf("        .bishop_outpost_e              = %d,\n", param.positional.bishop_outpost_e);
    printf("        .rook_open_file_o              = %d,\n", param.positional.rook_open_file_o);
    printf("        .rook_open_file_e              = %d,\n", param.positional.rook_open_file_e);
    printf("        .rook_halfopen_file_o          = %d,\n", param.positional.rook_halfopen_file_o);
    printf("        .rook_halfopen_file_e          = %d,\n", param.positional.rook_halfopen_file_e);
    printf("        .rook_rearmost_pawn_o          = %d,\n", param.positional.rook_rearmost_pawn_o);
    printf("        .rook_rearmost_pawn_e          = %d,\n", param.positional.rook_rearmost_pawn_e);
    printf("        .tempo                         = %d,\n", param.positional.tempo);
    printf("    }\n");
    printf("};\n");
    fflush(stdout);
}

int main(int argc, char **argv)
{
    if(argc < 2) {
        fprintf(stderr, "Error: No input file\n");
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if(!f) {
        fprintf(stderr, "Error: Could not open file: %s\n", argv[1]);
        return 2;
    }

    dataset_t data_train = {0};
    dataset_t data_validation = {0};

    fprintf(stderr, "Building datasets.\n");
    //parse_pgn(f, &data_train, &data_validation);
    parse_fen(f, &data_train, &data_validation);

    train(&data_train, &data_validation);

    print_params();

    return 0;
}
