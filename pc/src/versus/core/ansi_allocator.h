// ansi_allocator.h -- the allocator that uses the C runtime's heap
#ifndef VERSUS_CORE_ANSI_ALLOCATOR_H
#define VERSUS_CORE_ANSI_ALLOCATOR_H

#include "../build.h"
#include "memory_allocator.h"

// The class is not named in the program; the name is invented from what it calls. Its table is at 0x10c0ea04.
class FMallocAnsi : public FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};

#endif
