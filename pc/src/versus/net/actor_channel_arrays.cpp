// Work item 0184: TArray<BYTE> copy constructor (0xe1a90), LTCG build:
// `this` on the stack (ret 4), source array in EDI.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_construct.h"

void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

#include "../core/array_copy_plain.h"

template class TArray<BYTE>;

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_e1a90(TArray<BYTE> *Dest, const TArray<BYTE> &Src)
{
    Escape(&GMalloc);
    new (Dest) TArray<BYTE>(Src);
}
