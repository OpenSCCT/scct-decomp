#ifndef VERSUS_CORE_MEM_STACK_INCLUDES_H
#define VERSUS_CORE_MEM_STACK_INCLUDES_H

#include "mem_stack.h"
#include "../math/clipping_planes.h"

inline void *operator new(unsigned int Size, FMemStack &Mem)
{
    return Mem.PushBytes(Size, 8);
}

#endif
