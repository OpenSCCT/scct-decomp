// memory_cache_get.cpp -- FMemCache: finds a block of the cache
#include "mem_cache.h"

inline BYTE *Align(BYTE *Pointer, INT Alignment)
{
    return (BYTE *)(((DWORD)Pointer + Alignment - 1) & ~(Alignment - 1));
}

// FMemCache::Get: the data of the item with this id, which is locked until Unlock, or 0 when the cache lacks it. The
// name is that of Versus.
BYTE *FMemCache::Get(QWORD Id, FCacheItem *&Item, INT Alignment)
{
    if (Id == MruId) {
        Item = MruItem;
        MruItem->Cost += COST_INFINITE;
        return Align(MruItem->Data, Alignment);
    }
    for (FCacheItem *HashItem = HashItems[GHash((DWORD)Id)]; HashItem; HashItem = HashItem->HashNext) {
        if (HashItem->Id == Id) {
            MruId = Id;
            MruItem = HashItem;
            Item = HashItem;
            HashItem->Time = Time;
            HashItem->Cost += COST_INFINITE;
            return Align(HashItem->Data, Alignment);
        }
    }
    return 0;
}
