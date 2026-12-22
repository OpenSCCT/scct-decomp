// versus_malloc_ansi_free.cpp -- giving memory back to the C runtime's heap
#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) void __cdecl free(void *Block);

// The class is not named in the program; see versus_malloc_ansi.cpp.
class FMallocAnsi {
public:
    virtual void VirtualSlot0() = 0;
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};

// FMallocAnsi::Free
void FMallocAnsi::Free(void *Original)
{
    free(Original);
}
