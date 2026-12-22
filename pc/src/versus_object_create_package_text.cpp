// versus_object_create_package_text.cpp -- finding a package by its path text, or creating it

#include "versus_core_objects.h"

// UObject::CreatePackage
UObject *UObject::CreatePackage(UObject *InOuter, const TCHAR *PackageName)
{
    TCHAR Name[256];
    ResolveName(InOuter, PackageName, Name, 1, 0);
    UPackage *Result = FindObject<UPackage>(InOuter, Name);
    if (!Result) {
        FName NewName(Name, FNAME_Add);
        Result = new(InOuter, NewName, RF_Public) UPackage;
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
UObject *KeepFindObject(UObject *O, const TCHAR *N, const TCHAR *M, UBOOL E);
void Driver_CreatePackage(UObject *O, const TCHAR *A, const TCHAR *B, UBOOL E)
{
    Escape(UObject::CreatePackage(O, A));
    Escape(UObject::CreatePackage(0, B));
    FName Name(A, FNAME_Find);
    Escape(new(O, Name, 1) UPackage);
    Escape(KeepFindObject(O, A, B, E));
}
