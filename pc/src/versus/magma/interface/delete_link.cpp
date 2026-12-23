// delete_link.cpp -- how the Magma classes free their objects, as context
//
// Every Magma class takes its memory from the game's allocator. FMagmaAllocBase is the name that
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
