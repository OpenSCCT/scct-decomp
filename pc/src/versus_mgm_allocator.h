// versus_mgm_allocator.h -- the Magma library's operator new and delete
#ifndef VERSUS_MGM_ALLOCATOR_H
#define VERSUS_MGM_ALLOCATOR_H

#include "versus_mgm_memory.h"

// The library allocates with the pair's default tag.
inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

inline void *operator new[](unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

inline void operator delete(void *Pointer)
{
    MagmaFree(Pointer);
}

#endif
