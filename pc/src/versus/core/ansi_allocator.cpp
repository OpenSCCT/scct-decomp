// ansi_allocator.cpp -- the allocator that uses the C runtime's heap

#include "../build.h"
#include "ansi_allocator.h"
#include "memory_allocator.h"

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

extern "C" __declspec(dllimport) void __cdecl free(void *Block);

// FMallocAnsi::Free
void FMallocAnsi::Free(void *Original)
{
    free(Original);
}

typedef unsigned int UINT;

// Class name invented: only its virtual destructor and its counter are known.
class FCountedObject
{
public:
    virtual ~FCountedObject();

    UINT RefCount; // 0x4

    void Release();
};

// FCountedObject::Release -- deletes the object with its last reference. Name invented.
void FCountedObject::Release()
{
    if (RefCount <= 1)
        delete this;
    else
        RefCount--;
}

void operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}
