// memory_allocator.h -- the interface of the engine's allocator
#ifndef VERSUS_CORE_MEMORY_ALLOCATOR_H
#define VERSUS_CORE_MEMORY_ALLOCATOR_H

#include "../../unreal_types.h"

// The allocator. The table of the one that uses the C runtime's heap (0x10c0ea04) has five entries. The last
// two do nothing there. The fourth is what the console command MEM calls; its name is invented from that.
class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
    virtual void DumpAllocs();
    virtual void VirtualSlot4();
};

extern FMalloc *GMalloc;

// The allocator that GMalloc starts with.
extern FMalloc GDefaultAllocator;

#endif
