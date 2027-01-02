// package_construction.cpp -- a new package
#include "conditional_destroy.h"
#include "package.h"

void BindPackage(UPackage *Package);        // 0x3dba30

// VIEW: part of UPackage, to be joined with package.h
class UBoundPackage : public UPackage {
public:
    UBoundPackage();
    static void InternalConstructor(void *Place);
};

// UPackage::UPackage (0x3dc960): looks for the library of the package
UBoundPackage::UBoundPackage()
{
    BindPackage(this);
    bDirty = 0;
}

// UPackage::InternalConstructor (0x3dcd20): over memory that holds the defaults of the class
void UBoundPackage::InternalConstructor(void *Place)
{
    new(Place) UBoundPackage;
}
