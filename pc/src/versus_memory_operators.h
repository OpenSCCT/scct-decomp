// versus_memory_operators.h -- operator delete of the engine's modules, which gives the block back to
// the engine allocator
#ifndef VERSUS_MEMORY_OPERATORS_H
#define VERSUS_MEMORY_OPERATORS_H

#include "versus_malloc.h"

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

#endif
