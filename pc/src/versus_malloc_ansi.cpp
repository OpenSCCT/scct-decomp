// versus_malloc_ansi.cpp -- the allocator that uses the C runtime's heap
#include "versus_build.h"
#include "unreal_types.h"

extern "C" {
__declspec(dllimport) void *__cdecl malloc(unsigned int Size);
__declspec(dllimport) void *__cdecl realloc(void *Block, unsigned int Size);
}

// The class is not named in the program; the name is invented from what it calls.
class FMallocAnsi {
public:
    virtual void VirtualSlot0() = 0;
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
};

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
