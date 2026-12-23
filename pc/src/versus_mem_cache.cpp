// versus_mem_cache.cpp -- FMemCache, the engine's cache of variable-size blocks
#include "versus_mem_cache.h"
#include "versus_core_output_device.h"

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);

// FMemCache::Init
void FMemCache::Init(INT BytesToAllocate, INT MaxItems, void *Start, INT SegmentSize)
{
    NumBytes = BytesToAllocate;
    NumItems = MaxItems;
    MruId = 0;
    MruItem = 0;
    if (Start)
        CacheMemory = Start;
    else
        CacheMemory = GMalloc->Malloc(BytesToAllocate, L"CacheMemory");
    ItemMemory = (FCacheItem *)GMalloc->Malloc(MaxItems * sizeof(FCacheItem), L"CacheItems");

    FCacheItem **Link = &UnusedItems;
    for (INT i = 0; i < MaxItems; i++) {
        *Link = &ItemMemory[i];
        Link = &ItemMemory[i].LinearNext;
    }
    *Link = 0;

    FCacheItem *Prev = 0;
    INT Segment;
    if (!SegmentSize) {
        CreateNewFreeSpace((BYTE *)CacheMemory, (BYTE *)CacheMemory + BytesToAllocate, 0, 0, 0);
        Prev = CacheItems;
        Segment = 1;
    } else {
        for (Segment = 0; Segment * SegmentSize < BytesToAllocate; Segment++) {
            FCacheItem *Item = UnusedItems;
            CreateNewFreeSpace((BYTE *)CacheMemory + Segment * SegmentSize,
                               (BYTE *)CacheMemory + (Segment + 1) * SegmentSize, Prev, 0, Segment);
            Prev = Item;
        }
    }
    LastItem = UnusedItems;
    CreateNewFreeSpace((BYTE *)CacheMemory + BytesToAllocate, (BYTE *)CacheMemory + BytesToAllocate,
                       Prev, 0, Segment);

    for (INT Slot = 0; Slot < HASH_COUNT; Slot++)
        HashItems[Slot] = 0;
    Initialized = 1;
    CheckState();
}

// FMemCache::FlushItem
FMemCache::FCacheItem *FMemCache::FlushItem(FCacheItem *Item, UBOOL IgnoreLocked)
{
    if (Item->Cost < COST_INFINITE) {
        Item->Id = 0;
        Item->Cost = 0;
        FCacheItem *Prev = Item->LinearPrev;
        if (Prev && Prev->Id == 0 && Item->Segment == Prev->Segment)
            Item = MergeWithNext(Prev);
        FCacheItem *Next = Item->LinearNext;
        if (Next && Next->Id == 0 && Item->Segment == Next->Segment)
            MergeWithNext(Item);
    }
    return Item->LinearNext;
}

// FMemCache::CheckState: the walks of a consistency check whose assertions are compiled out
void FMemCache::CheckState()
{
    FCacheItem *Item;
    for (Item = CacheItems; Item != LastItem; Item = Item->LinearNext) {
        if (Item->Id != 0) {
            FCacheItem *HashItem;
            for (HashItem = HashItems[GHash((DWORD)Item->Id)]; HashItem; HashItem = HashItem->HashNext)
                ;
        }
    }
    for (Item = UnusedItems; Item; Item = Item->LinearNext)
        ;
    for (INT i = 0; i < HASH_COUNT; i++) {
        for (Item = HashItems[i]; Item; Item = Item->HashNext) {
            for (FCacheItem *Other = Item->HashNext; Other; Other = Other->HashNext)
                ;
        }
    }
}

// FMemCache::CreateNewFreeSpace: retail's own copy comes from versus_mem_cache_create.cpp
inline void FMemCache::CreateNewFreeSpace(BYTE *Start, BYTE *End, FCacheItem *Prev, FCacheItem *Next, INT Segment)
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

// FMemCache::Flush
void FMemCache::Flush(QWORD Id, DWORD Mask, UBOOL IgnoreLocked)
{
    MruId = 0;
    MruItem = 0;
    if (!Initialized)
        return;

    if (Id == 0)
        Mask = 0;
    if (Id != 0 && Mask == ~(DWORD)0) {
        for (FCacheItem **Ptr = &HashItems[GHash((DWORD)Id)]; *Ptr; Ptr = &(*Ptr)->HashNext) {
            FCacheItem *Item = *Ptr;
            if (Item->Id == Id) {
                *Ptr = Item->HashNext;
                FlushItem(Item, IgnoreLocked);
                break;
            }
        }
    } else {
        FCacheItem *Item = CacheItems;
        while (Item) {
            if (Item->Id != 0 && (Item->Id & Mask) == (Id & Mask)) {
                if (Item->Cost < COST_INFINITE)
                    Unhash(Item->Id);
                Item = FlushItem(Item, IgnoreLocked);
            } else
                Item = Item->LinearNext;
        }
        if (Mask == 0 && !IgnoreLocked) {
            for (Item = CacheItems; Item != LastItem; Item = Item->LinearNext)
                ;
        }
    }
}

// FMemCache::Tick
void FMemCache::Tick()
{
    if (!Initialized)
        Init(10240, 100, 0, 0);
    MruId = 0;
    MruItem = 0;
    unk_10050 = 0;
    unk_1004c = 0;
    unk_10048 = 0;
    unk_10040 = 0;
    unk_1003c = 0;
    for (FCacheItem *Item = CacheItems; Item != LastItem; Item = Item->LinearNext) {
        if (Item->Id != 0) {
            if (Time > Item->Time)
                Item->Cost -= Item->Cost >> 5;
        }
    }
    Time++;
}

// FMemCache::Exec
UBOOL FMemCache::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (ParseCommand(&Cmd, L"DUMPCACHE")) {
        for (FCacheItem *Item = CacheItems; Item != LastItem; Item = Item->LinearNext) {
            const TCHAR *State;
            if (Item->Cost >= COST_INFINITE)
                State = L"Locked";
            else if (Item->Id == 0)
                State = L"Empty";
            else
                State = Time - Item->Time >= 1 ? L"Stale" : L"Fresh";
            Ar.Logf(L"%02X [%i]: %s", (BYTE)Item->Id, Item->LinearNext->Data - Item->Data, State);
        }
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_mem_cache(FMemCache *Cache, FMemCache *Other, QWORD Id, INT Size, void *Start, FOutputDevice &Ar,
                      const TCHAR *Cmd)
{
    Cache->Init(Size, 200, Start, Size);
    Cache->Init(Size, 300, 0, 0);
    Cache->Flush(Id, ~0ul, 0);
    Other->Flush(0, ~0ul, Size);
    Cache->Tick();
    Other->Tick();
    Cache->CheckState();
    Other->CheckState();
    if (Cache->Exec(Cmd, Ar))
        Other->Exec(Cmd, *GLog);
}
