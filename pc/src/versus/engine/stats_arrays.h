#ifndef VERSUS_ENGINE_STATS_ARRAYS_H
#define VERSUS_ENGINE_STATS_ARRAYS_H

#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/array_empty_all.h"
#include "../core/array_add_item.h"

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
void operator delete(void *Block);

#endif
