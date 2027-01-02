// memory_cache_create.cpp -- FMemCache: how a new block gets its place, and the end of the cache
#include "compiled_out_check.h"
#include "mem_cache.h"

// VIEW: part of FMemCache, to be joined with mem_cache.h, where Exit has no parameter
class FMemCacheEnd : public FMemCache {
public:
    void Exit(UBOOL FreeMemory);        // 0x402700
};

template<class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}

// FMemCache::Unhash, as Create expands it. The function of its own stands in memory_cache.cpp.
inline void FMemCache::Unhash(QWORD Id)
{
    for (FCacheItem **Ptr = &HashItems[GHash((DWORD)Id)]; *Ptr; Ptr = &(*Ptr)->HashNext) {
        if ((*Ptr)->Id == Id) {
            *Ptr = (*Ptr)->HashNext;
            break;
        }
    }
}

// FMemCache::MergeWithNext: gives the item after this one back to the unused list. This one takes over its space.
FMemCache::FCacheItem *FMemCache::MergeWithNext(FCacheItem *First)
{
    FCacheItem *Second = First->LinearNext;
    First->LinearNext = Second->LinearNext;
    First->LinearNext->LinearPrev = First;
    Second->LinearNext = UnusedItems;
    UnusedItems = Second;
    return First;
}

// FMemCache::Create: makes room for a block by giving up the cheapest row of neighbouring items
BYTE *FMemCache::Create(QWORD Id, FCacheItem *&Item, INT CreateSize, INT Alignment, INT SafetyPad)
{
    NumCreates++;

    // Moves both ends of the row through the pool and keeps the cheapest row that is long enough.
    SQWORD BestCost = COST_INFINITE;
    FCacheItem *BestFirst = 0;
    FCacheItem *BestLast = 0;
    SQWORD Cost = 0;
    FCacheItem *First = CacheItems;
    for (FCacheItem *Last = CacheItems; Last != LastItem; Last = Last->LinearNext) {
        Cost += Last->Cost;
        while (First && Last->LinearNext->Data - Align(First->Data, Alignment) >= CreateSize + SafetyPad) {
            if (Cost < BestCost && First->Segment == Last->Segment) {
                BestCost = Cost;
                BestFirst = First;
                BestLast = Last;
            }
            Cost -= First->Cost;
            First = First->LinearNext;
        }
    }
    if (!BestFirst) {
        for (FCacheItem *Locked = CacheItems; Locked != LastItem; Locked = Locked->LinearNext)
            ;
    }

    // Joins the row to one item.
    check(BestLast);
    while (BestLast != BestFirst) {
        if (BestLast->Id != 0)
            Unhash(BestLast->Id);
        BestLast = MergeWithNext(BestLast->LinearPrev);
    }

    check(BestFirst);
    if (BestFirst->Id != 0)
        Unhash(BestFirst->Id);
    BYTE *Result = Align(BestFirst->Data, Alignment);
    BestFirst->Time = Time;
    BestFirst->Id = Id;
    BestFirst->Cost = CreateSize + COST_INFINITE;
    FCacheItem *&Head = HashItems[GHash((DWORD)Id)];
    BestFirst->HashNext = Head;
    Head = BestFirst;

    // What is left behind and before the block becomes free space.
    if (UnusedItems) {
        if (Result + CreateSize < BestFirst->LinearNext->Data)
            CreateNewFreeSpace(Result + CreateSize, BestFirst->LinearNext->Data, BestFirst, BestFirst->LinearNext,
                               BestFirst->Segment);
        if (UnusedItems && Result - BestFirst->Data >= IGNORE_SIZE) {
            CreateNewFreeSpace(BestFirst->Data, Result, BestFirst->LinearPrev, BestFirst, BestFirst->Segment);
            BestFirst->Data = Result;
        }
    }

    Item = BestFirst;
    MruItem = BestFirst;
    MruId = Id;
    return Result;
}

// FMemCache::Exit: frees the items, and the pool when it belongs to the cache
void FMemCacheEnd::Exit(UBOOL FreeMemory)
{
    if (Initialized) {
        CheckState();
        GMalloc->Free(ItemMemory);
        if (FreeMemory)
            GMalloc->Free(CacheMemory);
        Initialized = 0;
    }
}
