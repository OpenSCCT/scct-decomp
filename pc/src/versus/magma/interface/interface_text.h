// interface_text.h -- standard strings and string streams over the Magma allocator
#ifndef VERSUS_MAGMA_INTERFACE_INTERFACE_TEXT_H
#define VERSUS_MAGMA_INTERFACE_INTERFACE_TEXT_H

#include "../../core/memory_allocator.h"
#include <sstream>
#include "allocator.h"

extern const TCHAR GMagmaAllocTag[];

// The engine's Magma sources reach the engine's heap directly.
inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, GMagmaAllocTag); }
inline void __cdecl operator delete(void *Ptr) { GMalloc->Free(Ptr); }

typedef std::basic_ostringstream<char, std::char_traits<char>, MagmaAllocator<char> >
    MagmaStringStream;

#endif
