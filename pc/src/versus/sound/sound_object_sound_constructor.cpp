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

typedef unsigned int size_t;

enum EInternal { EC_Internal };
inline void* operator new(size_t Size, EInternal* Mem) { return (void*)Mem; }
inline void operator delete(void* Object, EInternal* Mem) {}

class FArchive;

class USound;
class FSoundData : public TLazyArray<BYTE>
{
public:
    USound* Owner;
    FSoundData(USound* InOwner) : Owner(InOwner) {}
    void Load();
};

class USound : public UObject
{
public:
    FSoundData Data;            // 0x28
    FName FileType;             // 0x44
    TArray<BYTE> Field48;       // 0x48
    INT Field54;                // 0x54
    FLOAT Field58;              // 0x58
    INT Field5C;                // 0x5c
    INT Field60;                // 0x60
    FLOAT Field64;              // 0x64
    INT Field68;                // 0x68
    TArray<BYTE> Field6C;       // 0x6c
    TArray<BYTE> Field78;       // 0x78
    __declspec(noinline) USound();
    virtual ~USound();
    static void InternalConstructor(void* X) { new((EInternal*)X) USound; }
};

// UObject.h: the base constructor is defined out of line in Core.
// RVA 0xac0f0
USound::USound()
    : Data(this)
{
    Field5C = 0;
    Field58 = -1.f;
    Field64 = 1.f;
}

// Scaffolding for the link, not part of the unit.
void Escape(void*);
void Driver_ac0b0(void* X) { Escape((void*)&USound::InternalConstructor); USound::InternalConstructor(X); }
