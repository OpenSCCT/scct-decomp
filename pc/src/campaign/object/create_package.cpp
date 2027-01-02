// create_package.cpp -- packages by their names
#include "class.h"
#include "conditional_destroy.h"
#include "package.h"

void BindPackage(UPackage *Package);        // 0x3dba30

// VIEW: part of UObject, to be joined with object.h
UBOOL ResolveName(UObject *&Outer, const TCHAR *&Name, UBOOL Create, UBOOL Throw);      // 0x3dfa10

// FAKEMATCH: the original is UPackage::StaticClass(), which the compiler left as a call (0x1760) inside operator new
// here. Our build expands it.
UClass *GetPackageClass();

// UPackage::UPackage, in line here as well as a function of its own (0x3dc960)
// VIEW: part of UPackage, to be joined with package.h
class UBoundPackage : public UPackage {
public:
    UBoundPackage()
    {
        BindPackage(this);
        bDirty = 0;
    }
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD SetFlags)
    {
        return StaticAllocateObject(GetPackageClass(), InOuter, InName, SetFlags);
    }
};

// UObject::CreatePackage (0x3df950): the package of that name inside Outer, a new one if there is none yet
UObject *UObject::CreatePackage(UObject *InOuter, const TCHAR *InName)
{
    ResolveName(InOuter, InName, 1, 0);
    UPackage *Package = FindObject<UPackage>(InOuter, InName);
    if (!Package)
        Package = new(InOuter, InName, RF_Public) UBoundPackage;
    return Package;
}
