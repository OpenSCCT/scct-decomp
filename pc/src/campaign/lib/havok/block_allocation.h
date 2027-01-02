// block_allocation.h -- the allocation of a plain block for some elements
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_BLOCK_ALLOCATION_H
#define CAMPAIGN_LIB_HAVOK_BLOCK_ALLOCATION_H

#include "havok_base.h"

// Asks for a block for numElements elements. Retail keeps a copy for each type (0x6ee260, 0x6f31f0).
template<class T> inline T* hkAllocate(int numElements, int use)
{
    return static_cast<T*>(hkMemoryInstance->allocate(numElements * sizeof(T), use));
}

#endif // CAMPAIGN_LIB_HAVOK_BLOCK_ALLOCATION_H
