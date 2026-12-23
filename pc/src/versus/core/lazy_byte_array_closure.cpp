// lazy_byte_array_closure.cpp -- the default constructor of a lazy byte array
//
// TLazyArray's constructor has a default argument, so an array of them needs a function without
// arguments that supplies it. The compiler writes one, and 0x10a6b0 is it.
#include "memory_allocator.h"
#include "archive_bytes.h"
#include "containers.h"
#include "array_construct.h"
#include "lazy_array.h"

// The two mips of a stored page of light maps, whose constructor is 0x10a5c0.
struct FLightMapMips {
    TLazyArray<BYTE> Mips[2];
};

// Scaffolding for the link, not part of the units.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_Mips(void *Mem)
{
    Escape(&GMalloc);
    Escape(new (Mem) FLightMapMips);
}
