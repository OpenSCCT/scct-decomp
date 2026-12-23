// versus_mem_cache_create.cpp -- FMemCache: finding and claiming room for a block
#include "versus_mem_cache.h"
#include "versus_core_output_device.h"

// FMemCache::CreateNewFreeSpace: noinline because retail calls it from Create
__declspec(noinline) inline void FMemCache::CreateNewFreeSpace(BYTE *Start, BYTE *End, FCacheItem *Prev, FCacheItem *Next, INT Segment)
{
    // The free space before the block grows by itself.
    if (Prev && Prev->Id == 0 && Prev->Segment == Segment)
        return;
    if (Next && Next->Id == 0 && Next->Segment == Segment)
        Next->Data = Start;
    else {
        FCacheItem *Item = UnusedItems;
        UnusedItems = UnusedItems->LinearNext;
        Item->Data = Start;
        Item->Segment = Segment;
        Item->Time = 0;
        Item->Id = 0;
        Item->Cost = 0;
        Item->LinearNext = Next;
        Item->LinearPrev = Prev;
        Item->HashNext = 0;
        if (Prev)
            Prev->LinearNext = Item;
        else
            CacheItems = Item;
        if (Next)
            Next->LinearPrev = Item;
    }
}

// FMemCache::Create
BYTE *FMemCache::Create(QWORD Id, FCacheItem *&Item, INT CreateSize, INT Alignment, INT SafetyPad)
{
    // Slide a window over the items. Keep the cheapest one with enough room.
    FCacheItem *BestStart = 0;
    SQWORD BestCost = COST_INFINITE;
    FCacheItem *BestEnd = 0;
    SQWORD Cost = 0;
    FCacheItem *Start = CacheItems;
    for (FCacheItem *End = CacheItems; End != LastItem; End = End->LinearNext) {
        Cost += End->Cost;
        while (Start && End->LinearNext->Data - Align(Start->Data, Alignment) >= CreateSize + SafetyPad) {
            if (Cost < BestCost && Start->Segment == End->Segment) {
                BestCost = Cost;
                BestStart = Start;
                BestEnd = End;
            }
            Cost -= Start->Cost;
            Start = Start->LinearNext;
        }
    }
    if (!BestStart) {
        for (FCacheItem *Check = CacheItems; Check != LastItem; Check = Check->LinearNext)
            ;
        Exec(L"DUMPCACHE", *GLog);
    }

    // Merge every item of the window into the first.
    while (BestEnd != BestStart) {
        if (BestEnd->Id != 0)
            Unhash(BestEnd->Id);
        BestEnd = MergeWithNext(BestEnd->LinearPrev);
    }
    if (BestStart->Id != 0)
        Unhash(BestStart->Id);

    BYTE *Result = Align(BestStart->Data, Alignment);
    BestStart->Time = Time;
    BestStart->Id = Id;
    BestStart->Cost = CreateSize + COST_INFINITE;
    FCacheItem **HashPtr = &HashItems[GHash((DWORD)Id)];
    BestStart->HashNext = *HashPtr;
    *HashPtr = BestStart;

    // Return the space after and before the block.
    if (UnusedItems && Result + CreateSize < BestStart->LinearNext->Data)
        CreateNewFreeSpace(Result + CreateSize, BestStart->LinearNext->Data, BestStart, BestStart->LinearNext,
                           BestStart->Segment);
    if (UnusedItems && Result - BestStart->Data >= IGNORE_SIZE) {
        CreateNewFreeSpace(BestStart->Data, Result, BestStart->LinearPrev, BestStart, BestStart->Segment);
        BestStart->Data = Result;
    }
    Item = BestStart;
    MruItem = BestStart;
    MruId = Id;
    return Result;
}

// Scaffolding for the link, not part of the unit.
BYTE *Driver_mem_cache_create(FMemCache *Cache, QWORD Id, FMemCache::FCacheItem *&Item, INT Size)
{
    Cache->Create(Id + 5, Item, Size + 20, 16, 0);
    return Cache->Create(Id, Item, Size, 8, 32);
}
