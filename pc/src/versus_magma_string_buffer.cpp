// versus_magma_string_buffer.cpp -- the standard string buffer over the Magma allocator
//
// The library's own class template, instantiated for the allocator that works through the engine's
// memory interface.
#include "versus_build.h"
#include "versus_malloc.h"
#include <sstream>
#include "versus_magma_allocator.h"

extern const TCHAR GMagmaAllocTag[];

// The new storage is kept in a variable before it is returned: the frame that the constructor's
// exception clean-up reads has a place for it.
inline void *__cdecl operator new(unsigned int Size)
{
    void *Ptr = GMalloc->Malloc(Size, GMagmaAllocTag);
    return Ptr;
}

template class std::basic_stringbuf<char, std::char_traits<char>, MagmaAllocator<char> >;
