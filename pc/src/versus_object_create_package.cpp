// versus_object_create_package.cpp -- finding a package by registered name, or creating it
//
// Versus adds a form of UObject::CreatePackage that takes names instead of text (retail 0x1a9d0).

#include "versus_core_objects.h"

// UPackage::UPackage
UPackage::UPackage() : DllHandle(0) {}

// UObject::CreatePackage, by registered names
UObject *UObject::CreatePackage(UObject *InOuter, FName PackageName, FName GroupName, FName Name)
{
    ResolveName(InOuter, PackageName, GroupName, 1, 0);
    UPackage *Result = FindObject<UPackage>(InOuter, NAME_None, NAME_None, Name);
    if (!Result) {
        Result = new(InOuter, Name, RF_Public) UPackage;
        INT Index = Name.GetIndex();
        if (Index == 0xbf || Index == 0xa4 || Index == 0xb6 || Index == 0xb7 || Index == 0xb8
            || Index == 0xc0 || Index == 0xbe || Index == 0xc1 || Index == 0xc3 || Index == 0xb5)
            Result->PackageFlags |= 0x10000;
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CreatePackage(UObject *O, FName A, FName B)
{
    UObject *(*Create)(UObject *, FName, FName, FName) = &UObject::CreatePackage;
    Escape((void *)Create);
    Escape(new(O, A, 1) UPackage);
}
