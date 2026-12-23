// memory_operators.h -- operator delete of the engine's modules, which gives the block back to
// the engine allocator
#ifndef VERSUS_CORE_MEMORY_OPERATORS_H
#define VERSUS_CORE_MEMORY_OPERATORS_H

#include "memory_allocator.h"

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

#endif
