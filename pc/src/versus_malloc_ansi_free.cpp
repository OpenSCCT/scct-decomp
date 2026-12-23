// versus_malloc_ansi_free.cpp -- giving memory back to the C runtime's heap
#include "versus_malloc_ansi.h"

extern "C" __declspec(dllimport) void __cdecl free(void *Block);

// FMallocAnsi::Free
void FMallocAnsi::Free(void *Original)
{
    free(Original);
}
