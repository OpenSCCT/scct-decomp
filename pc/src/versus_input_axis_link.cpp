// versus_input_axis_link.cpp -- FMemCache::Get, linked in as context
//
// Its callers pass the item in ebx and the alignment in eax, as link-time code generation chose.
// The function is a unit of versus_vd5_item_0286.cpp; noinline stands for its other callers.
#include "versus_input_axis_properties.h"

template <class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}

// FMemCache::Get
__declspec(noinline) BYTE *FMemCache::Get(QWORD Id, FCacheItem *&Item, INT Alignment)
{
    if (Id == MruId) {
        Item = MruItem;
        MruItem->Cost += COST_INFINITE;
        return Align(MruItem->Data, Alignment);
    }
    for (FCacheItem *HashItem = HashItems[GHash((DWORD)Id)]; HashItem;
         HashItem = HashItem->HashNext) {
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
