// versus_magma_delete_link.cpp -- how the Magma classes free their objects, as context
//
// Link context only, never a unit of its own. Every Magma class takes its memory from the game's
// allocator. Retail keeps one copy of the delete operator, at 0x14c0f0, that only exception
// clean-up calls (versus_magma_object_delete.cpp). FMagmaAllocBase is the name that
// versus_vd8_item_0113.cpp gives the class.
#include "versus_malloc.h"

class FMagmaAllocBase {
public:
    static void operator delete(void *Ptr);
};

// FMagmaAllocBase::operator delete
void FMagmaAllocBase::operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}
