#ifndef VERSUS_MEM_STACK_H
#define VERSUS_MEM_STACK_H

#include "versus_core_memory.h"
#include "versus_clipping_planes.h"

inline void *operator new(unsigned int Size, FMemStack &Mem)
{
    return Mem.PushBytes(Size, 8);
}

#endif
