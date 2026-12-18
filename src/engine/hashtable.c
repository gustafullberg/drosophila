#include <stdlib.h>
#include <string.h>
#include "hashtable.h"

static int log2i(int n)
{
    int l = 0;
    while(n >>= 1) l++;
    return l;
}

hashtable_t *HASHTABLE_create(const int size_mb)
{
    size_t num_entries = 1 << log2i(size_mb * 1024 * 1024 / sizeof(transposition_entry_t));

    hashtable_t *h = (hashtable_t*)malloc(sizeof(hashtable_t));
    
    size_t bytes = num_entries * sizeof(transposition_entry_t);
    h->entries = aligned_alloc(64, bytes);
    h->key_mask = num_entries - 1;
    h->key_mask ^= 3;
    h->age = 0;
    h->num_entries = num_entries;

    memset(h->entries, 0, bytes);
    return h;
}

void HASHTABLE_destroy(hashtable_t *h)
{
    free(h->entries);
    free(h);
}

void HASHTABLE_reset(hashtable_t *h)
{
    memset(h->entries, 0, h->num_entries * sizeof(transposition_entry_t));
}

void HASHTABLE_transition_store(hashtable_t *h, const bitboard_t hash, const unsigned char depth, const unsigned char type, const short score, const move_t best_move)
{
    int index = (int)(hash & h->key_mask);
    transposition_entry_t *entry;

    int lo = 0x7FFFFFFF;
    for(int i = 0; i < 4; i++) {
        transposition_entry_t *test_entry = &h->entries[index + i];
        if(test_entry->hash == hash) {
            entry = test_entry;
            break;
        }
        unsigned char age = h->age - (test_entry->type_and_age & TTABLE_AGE_MASK);
        int val = test_entry->depth - 2 * (int)age;
        if(val <= lo) {
            lo = val;
            entry = test_entry;
        }
    }

    if(entry->hash == hash && entry->depth > depth) {
        if(!entry->best_move && best_move) entry->best_move = best_move;
        return;
    }

    if(best_move || entry->hash != hash) {
        entry->best_move = best_move;
    }

    entry->hash = hash;
    entry->score = score;
    entry->depth = depth;
    entry->type_and_age = type | h->age;
}

transposition_entry_t *HASHTABLE_transition_retrieve(const hashtable_t *h, const bitboard_t hash)
{
    int index = (int)(hash & h->key_mask);
    for(int i = 0; i < 4; i++) {
        if(h->entries[index + i].hash == hash) {
            return &h->entries[index + i];
        }
    }

    return NULL;
}

void HASH_TABLE_new_search(hashtable_t *h) {
    h->age += 2;
}
