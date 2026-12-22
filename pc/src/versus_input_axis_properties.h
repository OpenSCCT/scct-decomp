// versus_input_axis_properties.h -- the cached list of a class's input properties
//
// The cache's layout follows versus_mem_cache.h, whose core types this header's cannot sit beside.
#ifndef VERSUS_INPUT_AXIS_PROPERTIES_H
#define VERSUS_INPUT_AXIS_PROPERTIES_H

#include "versus_input_bindings.h"

typedef unsigned __int64 QWORD;

class FMemCache {
public:
    enum { COST_INFINITE = 0x1000000, HASH_COUNT = 16384 };

    struct FCacheItem {
        void Unlock() { Cost -= COST_INFINITE; }

        QWORD Id;
        BYTE *Data;
        _WORD Time;
        BYTE Segment;
        BYTE Extra;
        INT Cost;
        FCacheItem *LinearNext;
        FCacheItem *LinearPrev;
        FCacheItem *HashNext;
    };

    BYTE *Get(QWORD Id, FCacheItem *&Item, INT Alignment);
    BYTE *Create(QWORD Id, FCacheItem *&Item, INT CreateSize, INT Alignment, INT SafetyPad);

    static DWORD GHash(DWORD Val) { return (Val ^ (Val >> 12) ^ (Val >> 24)) & (HASH_COUNT - 1); }

    INT Initialized;
    _WORD Time;
    QWORD MruId;
    FCacheItem *MruItem;
    INT unk_14[4];
    FCacheItem *HashItems[HASH_COUNT];
};
extern FMemCache GCache;

enum { CID_InputProperties = 0x1f };    // name invented; the kind in the low byte of a cache id

// The cached block: how many properties, then the properties.
struct FInputPropertyList {
    INT Count;
    UProperty *Properties[1];
};

FInputPropertyList *GetInputProperties(UClass *Class, FMemCache::FCacheItem *&Item);

#endif
