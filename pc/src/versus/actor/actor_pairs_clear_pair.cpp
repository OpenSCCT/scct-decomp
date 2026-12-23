// actor_pairs_clear_pair.cpp -- the four entries that an actor finds by a key
#include "../object/object_records.h"

unsigned int actor_header::FindPairValue(unsigned int key)
{
    if (flags & 1)
        return 0;
    for (int i = 0; i < 4; i++) {
        if (pairs[i].key == key)
            return pairs[i].value;
    }
    return 0;
}

void actor_header::ClearPair(unsigned int key)
{
    if (flags & 1)
        return;
    for (int i = 0; i < 4; i++) {
        if (pairs[i].key == key) {
            pairs[i].key = 0;
            pairs[i].value = 0;
            return;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
unsigned int Driver_92150(actor_header *a, unsigned int k) { return a->FindPairValue(k); }
void Driver_92180(actor_header *a, unsigned int k) { a->ClearPair(k); }
