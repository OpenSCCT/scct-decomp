// memory_allocator.h -- the interface of the engine's allocator
#ifndef CAMPAIGN_CORE_MEMORY_ALLOCATOR_H
#define CAMPAIGN_CORE_MEMORY_ALLOCATOR_H

#include "../../unreal_types.h"

// The allocator. GMalloc starts with one that allocates nothing (table at 0x11130900, seven entries). No code
// of the program calls one of the last four through GMalloc.
class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
};

extern FMalloc *GMalloc;

// Everything that the program makes with new comes from GMalloc under a tag that names it, and goes back there:
// 460 deleting destructors of the binary have this call inside. The form with a tag has no operator delete of its own:
// a constructor behind it leaves no unwind state (0x1ad70), one behind the plain form does (0x19010).
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void *operator new(unsigned int Size)
{
    return GMalloc->Malloc(Size, L"new");
}
inline void operator delete(void *Object)
{
    GMalloc->Free(Object);
}

#endif // CAMPAIGN_CORE_MEMORY_ALLOCATOR_H
