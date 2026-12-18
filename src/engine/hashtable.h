#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "bitboard.h"
#include "state.h"

typedef struct {
    bitboard_t      hash;
    move_t          best_move;
    short           score;
    unsigned char   depth;
    unsigned char   type_and_age;
} transposition_entry_t;

typedef struct {
    transposition_entry_t   *entries;
    bitboard_t              key_mask;
    unsigned char           age;
    int                     num_entries;
} hashtable_t;

#define TTABLE_TYPE_LOWER_BOUND     0
#define TTABLE_TYPE_UPPER_BOUND     1
#define TTABLE_TYPE_MASK            0x01
#define TTABLE_AGE_MASK             0xFE

hashtable_t *HASHTABLE_create(const int size_mb);
void HASHTABLE_destroy(hashtable_t *h);
void HASHTABLE_reset(hashtable_t *h);
void HASHTABLE_transition_store(hashtable_t *h, const bitboard_t hash, const unsigned char depth, const unsigned char type, const short score, const move_t best_move);
transposition_entry_t *HASHTABLE_transition_retrieve(const hashtable_t *h, const bitboard_t hash);
void HASH_TABLE_new_search(hashtable_t *h);

static inline void HASHTABLE_transition_prefetch(const hashtable_t *h, const bitboard_t hash)
{
    int index = (int)(hash & h->key_mask);
#if __GNUC__
    __builtin_prefetch(&h->entries[index]);
#elif _MSC_VER
	_mm_prefetch((const char*)&h->entries[index], _MM_HINT_T0);
#endif
}

#endif

