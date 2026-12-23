// delete_link.cpp -- how the Magma classes free their objects, as context
//
// Link context only, never a unit of its own. Every Magma class takes its memory from the game's
// allocator. Retail keeps one copy of the delete operator, at 0x14c0f0, that only exception
// clean-up calls (magma/interface/object_delete.cpp). FMagmaAllocBase is the name that
// magma/interface/content_factory.cpp gives the class.
#include "../../core/memory_allocator.h"

class FMagmaAllocBase {
public:
    static void operator delete(void *Ptr);
};

// FMagmaAllocBase::operator delete
void FMagmaAllocBase::operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}
