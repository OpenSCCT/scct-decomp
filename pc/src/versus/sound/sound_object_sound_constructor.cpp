// Work item 0088 (wave 3): USound default construction (Versus RVA 0xac0b0, 0xac0f0).
// The neighbours are USound's deleting destructor (0xac170) and destructor
// (0xac1a0, members at 0x28, 0x48, 0x6c and 0x78). 0xac0b0 is DECLARE_CLASS's
//     static void InternalConstructor(void* X) { new((EInternal*)X) USound; }
// and 0xac0f0 is USound's default constructor. The member at 0x28 is the
// engine's FSoundData (a TLazyArray<BYTE> plus the owning sound).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/lazy_array.h"
#include "sound.h"

typedef unsigned int size_t;

enum EInternal { EC_Internal };
inline void* operator new(size_t Size, EInternal* Mem) { return (void*)Mem; }
inline void operator delete(void* Object, EInternal* Mem) {}

class FArchive;

// UObject.h: the base constructor is defined out of line in Core.
// RVA 0xac0f0
__declspec(noinline) USound::USound()
    : RawData(this)
{
    Handle = 0;
    Duration = -1.f;
    Volume = 1.f;
}

// InternalConstructor constructs the registered class in storage supplied by the object system.
void USound::InternalConstructor(void *Mem)
{
    new((EInternal *)Mem) USound;
}

// Scaffolding for the link, not part of the unit.
void Escape(void*);
void Driver_ac0b0(void* X) { Escape((void*)&USound::InternalConstructor); USound::InternalConstructor(X); }
