// field_hash.h -- FFieldHash, a state's table of fields by name
#ifndef VERSUS_OBJECT_FIELD_HASH_H
#define VERSUS_OBJECT_FIELD_HASH_H

#include "../../unreal_types.h"
#include "field.h"

// One place of the table.
struct FFieldHashEntry {
    UField *Field;
    INT     Next;       // the place of the next field with the same hash, or -1
};

// The field map of a state or class (UState +0x80). FindFieldInHash (0x158d0) reads it.
struct FFieldHash {
    INT              HashCount;     // a power of two, or 0 while there is no table
    FFieldHashEntry *Entries;

    FFieldHash() : HashCount(0), Entries(0) {}
};

#endif // VERSUS_OBJECT_FIELD_HASH_H
