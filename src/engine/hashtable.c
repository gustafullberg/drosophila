#include <stdlib.h>
#include "hashtable.h"
#include "search.h"

static int log2i(int n)
{
    int l = 0;
    while(n >>= 1) l++;
    return l;
}

hashtable_t *HASHTABLE_create(const int size_mb)
{
    int num_entries = 1 << log2i(size_mb * 1024 * 1024 / sizeof(transposition_entry_t));

    hashtable_t *h = (hashtable_t*)malloc(sizeof(hashtable_t));
    
    h->entries = calloc(num_entries, sizeof(transposition_entry_t));
    h->key_mask = num_entries - 1;
    h->key_mask ^= 1;

    return h;
}

void HASHTABLE_destroy(hashtable_t *h)
{
    free(h->entries);
    free(h);
}

void HASHTABLE_transition_store(hashtable_t *h, const bitboard_t hash, const unsigned char depth, const unsigned char type, const short score, const move_t best_move)
{
    int index = (int)(hash & h->key_mask);
    transposition_entry_t *entry_a = &h->entries[index];
    transposition_entry_t *entry_b = &h->entries[index+1];

    transposition_entry_t *entry;

    if(entry_a->hash == hash) {
        entry = entry_a;
    } else if(entry_b->hash == hash) {
        entry = entry_b;
    } else if(entry_a->depth < entry_b->depth) {
        entry = entry_a;
    } else {
        entry = entry_b;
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
    entry->type = type;
}

transposition_entry_t *HASHTABLE_transition_retrieve(const hashtable_t *h, const bitboard_t hash)
{
    int index = (int)(hash & h->key_mask);
    if(h->entries[index].hash == hash) {
        return &h->entries[index];
    } else if(h->entries[index+1].hash == hash) {
        return &h->entries[index+1];
    }

    return NULL;
}
