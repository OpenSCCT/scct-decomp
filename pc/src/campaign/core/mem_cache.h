// mem_cache.h -- the engine's cache of variable-size blocks
#ifndef CAMPAIGN_CORE_MEM_CACHE_H
#define CAMPAIGN_CORE_MEM_CACHE_H

#include "memory_allocator.h"

typedef unsigned __int64 QWORD;
typedef __int64 SQWORD;

class FOutputDevice;

#pragma pack(push, 4)
// The layout of the first 0x10024 bytes is proved by Flush (0x402160), the rest is taken over from
// Versus and unproved where no function of memory_cache.cpp reads it.
//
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

        void Unlock() { Cost -= COST_INFINITE; }
    };

    BYTE *Get(QWORD Id, FCacheItem *&Item, INT Alignment);
    void Init(INT BytesToAllocate, INT MaxItems, void *Start, INT SegmentSize);
    void Flush(QWORD Id = 0, DWORD Mask = ~0, UBOOL IgnoreLocked = 0);
    BYTE *Create(QWORD Id, FCacheItem *&Item, INT CreateSize, INT Alignment, INT SafetyPad);
    void Tick();
    UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    void CheckState();
    void Status(TCHAR *Msg);    // writes the numbers of the last frame

    // Frees both blocks of memory.
    void Exit()
    {
        if (Initialized) {
            CheckState();
            GMalloc->Free(ItemMemory);
            GMalloc->Free(CacheMemory);
            Initialized = 0;
        }
    }

    FCacheItem *FlushItem(FCacheItem *Item, UBOOL IgnoreLocked);
    void CreateNewFreeSpace(BYTE *Start, BYTE *End, FCacheItem *Prev, FCacheItem *Next, INT Segment);

    // Hash of the low half of a cache id
    static DWORD GHash(DWORD Val) { return (((Val >> 12) ^ Val) >> 12 ^ Val) & (HASH_COUNT - 1); }

    // Take the item with this id out of its hash chain
    void Unhash(QWORD Id);

    // Give the item after this one back to the unused list. This one takes over its space.
    FCacheItem *MergeWithNext(FCacheItem *First);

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
    // The next five are what Status prints. Their names are invented after its text.
    INT NumGets;
    INT NumCreates;
    INT CreateCycles;
    INT GetCycles;
    INT TickCycles;
    INT unk_1003c;
    INT unk_10040;
    INT NumItems;
    INT unk_10048;
    INT FreshBytes;             // name invented after the text of Status
    INT StaleBytes;             // the same
    INT NumBytes;
};
#pragma pack(pop)

extern FMemCache GCache;    // 0x111fa848

#endif
