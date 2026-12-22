// versus_object_load_class_name.cpp -- loading a class by its package, group and object names

#include "versus_core_objects.h"

// UObject::StaticLoadClass
UClass *UObject::StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName,
                                 FName GroupName, FName ObjectName, const TCHAR *Filename,
                                 DWORD LoadFlags, UPackageMap *Sandbox)
{
    try {
        UClass *Class = (UClass *)StaticLoadObject(UClass::StaticClass(), InOuter, PackageName,
                                                   GroupName, ObjectName, Filename,
                                                   LoadFlags | LOAD_Throw, Sandbox);
        // The format has a third conversion that no argument supplies.
        if (Class && !Class->IsChildOf(BaseClass))
            appThrowf(L"%s is not a child class of %s.%s", Class->GetFullName(),
                      BaseClass->GetFullName());
        return Class;
    } catch (const TCHAR *Error) {
        SafeLoadError(LoadFlags, Error, Error);
        return 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LoadClass(UClass *C, UObject *O, FName A, FName B, FName N, const TCHAR *F, UPackageMap *S)
{
    Escape(UObject::StaticLoadClass(C, O, A, B, N, F, 0, S));
    Escape(UObject::StaticLoadClass(UClass::StaticClass(), 0, A, B, N, 0, 2, 0));
}
