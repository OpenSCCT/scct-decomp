// versus_core_field_hash.h -- FFieldHash, a state's table of fields by name
#ifndef VERSUS_CORE_FIELD_HASH_H
#define VERSUS_CORE_FIELD_HASH_H

#include "unreal_types.h"

struct FFieldHashEntry;

// The field map of a state or class (UState +0x80). FindFieldInHash (0x158d0) reads it.
struct FFieldHash {
    INT              HashCount;     // a power of two, or 0 while there is no table
    FFieldHashEntry *Entries;
};

#endif // VERSUS_CORE_FIELD_HASH_H
