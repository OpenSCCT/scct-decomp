// aligned_memory.cpp -- functions that get and free memory on a boundary of one's own choice
//
// The names are invented.
#include "havok_base.h"

// Gets memory on a boundary from the memory manager.
void* hkAllocateAligned(int alignment, int numBytes, int use)
{
    return hkMemoryInstance->allocateAligned(alignment, numBytes, use);
}

// Frees memory that hkAllocateAligned gave out.
void hkDeallocateAligned(void* p)
{
    hkMemoryInstance->deallocateAligned(p);
}
