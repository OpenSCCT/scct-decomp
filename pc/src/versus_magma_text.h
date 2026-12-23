// versus_magma_text.h -- standard strings and string streams over the Magma allocator
#ifndef VERSUS_MAGMA_TEXT_H
#define VERSUS_MAGMA_TEXT_H

#include "versus_malloc.h"
#include <sstream>
#include "versus_magma_allocator.h"

extern const TCHAR GMagmaAllocTag[];

// The engine's Magma sources reach the engine's heap directly.
inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, GMagmaAllocTag); }
inline void __cdecl operator delete(void *Ptr) { GMalloc->Free(Ptr); }

typedef std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >
    MagmaStringStream;

#endif
