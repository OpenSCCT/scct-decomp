// versus_malloc_ansi.cpp -- the allocator that uses the C runtime's heap
#include "versus_malloc_ansi.h"

extern "C" {
__declspec(dllimport) void *__cdecl malloc(unsigned int Size);
__declspec(dllimport) void *__cdecl realloc(void *Block, unsigned int Size);
}

// FMallocAnsi::Malloc
void *FMallocAnsi::Malloc(DWORD Count, const TCHAR *Tag)
{
    return malloc(Count);
}

// FMallocAnsi::Realloc
void *FMallocAnsi::Realloc(void *Original, DWORD Count, const TCHAR *Tag)
{
    return realloc(Original, Count);
}
