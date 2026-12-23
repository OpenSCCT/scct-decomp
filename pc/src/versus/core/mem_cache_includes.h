// mem_cache_includes.h -- what the sources of the memory cache share
#ifndef VERSUS_CORE_MEM_CACHE_INCLUDES_H
#define VERSUS_CORE_MEM_CACHE_INCLUDES_H

#include "misc.h"
#include "mem_cache.h"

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
