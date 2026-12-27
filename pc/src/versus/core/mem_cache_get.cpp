// mem_cache_get.cpp -- UInput::`scalar deleting destructor',
// UInput::~UInput, FMemCache::Get

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_operators.h"
#include "mem_cache.h"
#include "../object/object.h"
#include "../object/object_destroy.h"
#include "qword.h"
#include "../input/input.h"

enum { INDEX_NONE = -1 };

UInput::~UInput()
{
    ConditionalDestroy();
}

// FMemCache::Get.
enum { COST_INFINITE = 0x1000000, HASH_COUNT = 16384 };

template <class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}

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

// Scaffolding for the link, not part of the units.
BYTE *Driver_ff220(FMemCache *Cache, QWORD Id, FMemCache::FCacheItem *&Item, INT Alignment)
{
    return Cache->Get(Id, Item, Alignment);
}
