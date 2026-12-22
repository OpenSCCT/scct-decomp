// versus_exec_hook_alloc.cpp -- operator new as an ordinary object, for the link only
//
// Not a recorded source: the unit is in versus_stock_allocation.c. Retail's copy keeps the
// ordinary C convention, so its object took no part in link-time code generation.
#include "versus_build.h"

typedef unsigned short TCHAR;
typedef unsigned long DWORD;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
};
extern FMalloc *GMalloc;

// operator new
__declspec(noinline) inline void *operator new(unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}

// Scaffolding for the link, not part of the unit.
void *Driver_Allocate(int Count)
{
    return new int[Count * 2];
}
void *Driver_AllocateOne()
{
    return operator new(4);
}
