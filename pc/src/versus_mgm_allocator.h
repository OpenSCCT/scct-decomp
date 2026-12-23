// versus_mgm_allocator.h -- the Magma library's operator new and delete
#ifndef VERSUS_MGM_ALLOCATOR_H
#define VERSUS_MGM_ALLOCATOR_H

#include "versus_build.h"
#include "unreal_types.h"

// The engine allocation pair at 0x150860 and 0x150880; the second shares its code with the
// engine's operator delete. Neither promises not to throw.
void *MagmaMalloc(unsigned int Bytes, const TCHAR *Tag);
void MagmaFree(void *Pointer);

// The library allocates with the pair's default tag.
inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

inline void operator delete(void *Pointer)
{
    MagmaFree(Pointer);
}

#endif
