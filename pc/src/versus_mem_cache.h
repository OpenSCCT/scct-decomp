#ifndef VERSUS_MEM_CACHE_H
#define VERSUS_MEM_CACHE_H

#include "versus_core_misc.h"

typedef unsigned __int64 QWORD;
typedef __int64 SQWORD;

template <class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}

// FMemCache: the engine's cache of variable-size blocks in one memory pool. The blocks tile the pool
// and are kept in address order. An item with a zero Id is free space.
class FMemCache {
public:
    enum { COST_INFINITE = 0x1000000 };
    enum { HASH_COUNT = 16384 };
    enum { IGNORE_SIZE = 256 };

    struct FCacheItem {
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

    void Init(INT BytesToAllocate, INT MaxItems, void *Start, INT SegmentSize);
    void Flush(QWORD Id, DWORD Mask, UBOOL IgnoreLocked);
    BYTE *Create(QWORD Id, FCacheItem *&Item, INT CreateSize, INT Alignment, INT SafetyPad);
    void Tick();
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    void CheckState();

    FCacheItem *FlushItem(FCacheItem *Item, UBOOL IgnoreLocked);
    void CreateNewFreeSpace(BYTE *Start, BYTE *End, FCacheItem *Prev, FCacheItem *Next, INT Segment);

    // Hash of the low half of a cache id
    static DWORD GHash(DWORD Val) { return (((Val >> 12) ^ Val) >> 12 ^ Val) & (HASH_COUNT - 1); }

    // Take the item with this id out of its hash chain
    void Unhash(QWORD Id)
    {
        for (FCacheItem **Ptr = &HashItems[GHash((DWORD)Id)]; *Ptr; Ptr = &(*Ptr)->HashNext) {
            if ((*Ptr)->Id == Id) {
                *Ptr = (*Ptr)->HashNext;
                break;
            }
        }
    }

    // Give the item after this one back to the unused list. This one takes over its space.
    FCacheItem *MergeWithNext(FCacheItem *First)
    {
        FCacheItem *Second = First->LinearNext;
        First->LinearNext = Second->LinearNext;
        First->LinearNext->LinearPrev = First;
        Second->LinearNext = UnusedItems;
        UnusedItems = Second;
        return First;
    }

    UBOOL Initialized;
    INT Time;
    QWORD MruId;
    FCacheItem *MruItem;
    FCacheItem *ItemMemory;
    FCacheItem *CacheItems;
    FCacheItem *LastItem;
    FCacheItem *UnusedItems;
    FCacheItem *HashItems[HASH_COUNT];
    void *CacheMemory;
    BYTE unk_10028[0x1003c - 0x10028];
    INT unk_1003c;
    INT unk_10040;
    INT NumItems;
    INT unk_10048;
    INT unk_1004c;
    INT unk_10050;
    INT NumBytes;
};

#endif
