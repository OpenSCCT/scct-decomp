// versus_mem_cache.h -- what the sources of the memory cache share
#ifndef VERSUS_MEM_CACHE_H
#define VERSUS_MEM_CACHE_H

#include "versus_core_misc.h"
#include "versus_core_mem_cache.h"

typedef __int64 SQWORD;

template <class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}

// Take the item with this id out of its hash chain
inline void FMemCache::Unhash(QWORD Id)
{
    for (FCacheItem **Ptr = &HashItems[GHash((DWORD)Id)]; *Ptr; Ptr = &(*Ptr)->HashNext) {
        if ((*Ptr)->Id == Id) {
            *Ptr = (*Ptr)->HashNext;
            break;
        }
    }
}

// Give the item after this one back to the unused list. This one takes over its space.
inline FMemCache::FCacheItem *FMemCache::MergeWithNext(FCacheItem *First)
{
    FCacheItem *Second = First->LinearNext;
    First->LinearNext = Second->LinearNext;
    First->LinearNext->LinearPrev = First;
    Second->LinearNext = UnusedItems;
    UnusedItems = Second;
    return First;
}

#endif
