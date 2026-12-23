// delete.cpp -- operator delete

#include "../build.h"
#include "memory_allocator.h"

void operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}
