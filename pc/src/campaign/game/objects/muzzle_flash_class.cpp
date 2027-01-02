// muzzle_flash_class.cpp -- makes the class object of AEMuzzleFlash
// The name of the class comes from its registration. Those of its members are the project's.

#include "../../core/memory_allocator.h"
#include "../../core/guid.h"
#include "../../object/class.h"
#include "muzzle_flash.h"

// VIEW: part of AEMuzzleFlash, to be joined with muzzle_flash.h: the two functions that the class object calls.
struct FMuzzleFlashClass : AEMuzzleFlash {
    static void InternalConstructor(void *Place);
    void StaticConstructor();
};

// AEMuzzleFlash::GetPrivateStaticClass (0x307850) -- makes the class object in the package that is given.
UClass *AEMuzzleFlash::GetPrivateStaticClassAEMuzzleFlash(const TCHAR *InPackage)
{
    return ::new(L"AEMuzzleFlash") UClass(EC_NativeConstructor, sizeof(AEMuzzleFlash), 0, FGuid(0, 0, 0, 0),
        &L"AEMuzzleFlash"[1], InPackage, L"System", 0x4084004, FMuzzleFlashClass::InternalConstructor,
        (UClass::StaticConstructorType)&FMuzzleFlashClass::StaticConstructor);
}
