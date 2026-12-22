// versus_linker_find_export_link.cpp -- the linker's export search, linked in as context
//
// Not a unit of this lane: it stands for the function at 0x59010, whose link-time convention
// takes `this` in ebx, so that its callers are compiled to pass it there.

#include "versus_object_loading.h"

// Whether two class names mean the same class, renamed classes included (0x57880).
UBOOL SameClassName(FName ExportClass, FName ClassName);

// The object as a class, or 0.
inline UClass *AsClass(UObject *Object)
{
    if (Object)
        for (UClass *Class = Object->GetClass(); Class; Class = Class->GetSuperClass())
            if (Class == UClass::StaticClass())
                return (UClass *)Object;
    return 0;
}

// ULinkerLoad::FindExportIndex
__declspec(noinline) INT ULinkerLoad::FindExportIndex(FName ClassName, FName ClassPackage,
                                                      FName ObjectName, INT PackageIndex)
{
Rehash:
    INT iHash = (ClassName.GetIndex() * 7 + ClassPackage.GetIndex() * 31 + ObjectName.GetIndex())
                & 255;
    INT i;
    for (i = ExportHash[iHash]; i != -1; i = ExportMap(i).HashNext) {
        FObjectExport &Export = ExportMap(i);
        if (Export.ObjectName == ObjectName
            && (Export.PackageIndex == PackageIndex || PackageIndex == -1)
            && ExportClassPackage(Export) == ClassPackage
            && SameClassName(ExportClassName(Export), ClassName))
            return i;
    }
    for (i = 0; i < ExportMap.Num(); i++) {
        FObjectExport &Export = ExportMap(i);
        if (Export.ObjectName == ObjectName
            && (PackageIndex == -1 || Export.PackageIndex == PackageIndex)) {
            for (UClass *Class = AsClass(IndexToObject(Export.ClassIndex)); Class;
                 Class = Class->GetSuperClass())
                if (Class->GetFName() == ClassName)
                    return i;
        }
    }
    if (_wcsicmp(*ClassName, L"Mesh") == 0) {
        ClassName = NAME_MeshAlias;
        goto Rehash;
    }
    return -1;
}
