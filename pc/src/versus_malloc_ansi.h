// versus_malloc_ansi.h -- the allocator that uses the C runtime's heap
#ifndef VERSUS_MALLOC_ANSI_H
#define VERSUS_MALLOC_ANSI_H

#include "versus_build.h"
#include "versus_malloc.h"

// The class is not named in the program; the name is invented from what it calls. Its table is at 0x10c0ea04.
class FMallocAnsi : public FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};

#endif
