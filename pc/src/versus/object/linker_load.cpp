// linker_load.cpp -- the package loader: finding, importing and creating objects

#include "linker_tables.h"
#include "../classes/object_globals.h"
#include "object_flags.h"

// Whether two class names mean the same class or one derives from the other by name.
UBOOL IsSameOrDerivedClassName(FName ChildName, FName ParentName)
{
    if (ChildName == ParentName)
        return 1;
    if (!MaterialClass) {
        CorePackage = FindObject<UPackage>(0, NAME_None, NAME_None, NAME_Engine);
        MaterialClass = FindObject<UClass>(CorePackage, NAME_None, NAME_None, NAME_Material);
    }
    UClass *Child = FindObject<UClass>(CorePackage, NAME_None, NAME_None, ChildName);
    UClass *Parent = FindObject<UClass>(CorePackage, NAME_None, NAME_None, ParentName);
    if (Child->IsChildOf(MaterialClass) && Parent->IsChildOf(MaterialClass))
        return 1;
    return 0;
}

inline UObject *ULinkerLoad::CreateImportInline(INT Index)
{
    FObjectImport &Import = ImportMap(Index);
    if (!Import.XObject) {
        if (!Import.SourceLinker) {
            ++GObjBeginLoadCount;
            VerifyImport(Index);
            UObject::EndLoad();
        }
        if (Import.SourceIndex != -1) {
            Import.XObject = Import.SourceLinker->CreateExport(Import.SourceIndex);
            ++GImportCount;
        }
    }
    return Import.XObject;
}

// FAKEMATCH: a plain IndexToObject, which the original link expanded here and called elsewhere.
inline UObject *ULinkerLoad::IndexToObjectInline(INT Index)
{
    if (Index > 0)
        return CreateExport(Index - 1);
    else if (Index < 0)
        return CreateImportInline(-Index - 1);
    else
        return 0;
}

// ULinkerLoad::FindExportIndex
INT ULinkerLoad::FindExportIndex(FName ClassName, FName ClassPackage, FName ObjectName,
                                 INT PackageIndex)
{
Rehash:
    INT i;
    for (i = ExportHash[(ClassName.GetIndex() * 7 + ClassPackage.GetIndex() * 31
                         + ObjectName.GetIndex()) & 255];
         i != -1;) {
        FObjectExport &Export = ExportMap(i);
        if (Export.ObjectName == ObjectName
            && (Export.PackageIndex == PackageIndex || PackageIndex == -1)
            && ExportClassPackage(i) == ClassPackage
            && IsSameOrDerivedClassName(ExportClassName(i), ClassName))
            return i;
        i = Export.HashNext;
    }
    for (i = 0; i < ExportMap.Num(); i++) {
        FObjectExport &Export = ExportMap(i);
        if (Export.ObjectName == ObjectName
            && (PackageIndex == -1 || Export.PackageIndex == PackageIndex)) {
            UClass *ExportClass = Cast<UClass>(IndexToObjectInline(Export.ClassIndex));
            for (UStruct *Super = ExportClass; Super; Super = (UStruct *)Super->SuperField)
                if (Super->GetFName() == ClassName)
                    return i;
        }
    }
    if (appStricmp(*ClassName, L"Mesh") == 0) {
        ClassName = NAME_LodMesh;
        goto Rehash;
    }
    return -1;
}

// ULinkerLoad::CreateExport
UObject *ULinkerLoad::CreateExport(INT Index)
{
    FObjectExport &Export = ExportMap(Index);
    if (!Export.Object && (Export.ObjectFlags & ContextFlags)) {
        UClass *LoadClass = (UClass *)IndexToObject(Export.ClassIndex);
        if (!LoadClass) {
            INT Import = -Export.ClassIndex - 1;
            if (Import >= 0 && Import < ImportMap.Num()) {
                FObjectImport &ClassImport = ImportMap(-Export.ClassIndex - 1);
                if (ClassImport.ObjectName == NAME_KMeshProps
                    || ClassImport.ObjectName == NAME_KarmaParamsSkel)
                    return 0;
            }
            LoadClass = UClass::StaticClass();
        }
        if (LoadClass->GetFName() == NAME_Camera
            || LoadClass->GetFName() == NAME_PlayerInput)
            return 0;
        Preload(LoadClass);
        UObject *ThisParent = Export.PackageIndex ? IndexToObject(Export.PackageIndex) : LinkerRoot;
        if (Export.Object)
            return Export.Object;
        Export.Object = StaticConstructObject(LoadClass, ThisParent, Export.ObjectName,
                                              (Export.ObjectFlags & RF_Load) | (RF_NeedLoad | RF_NeedPostLoad), 0,
                                              GError, 0);
        Export.Object->SetLinker(this, Index);
        GObjLoaded.AddItem(Export.Object);
        if (Export.Object->IsA(UStruct::StaticClass()) && Export.SuperIndex)
            ((UStruct *)Export.Object)->SuperField = (UStruct *)IndexToObject(Export.SuperIndex);
        UClass *NewClass = (UClass *)Export.Object;
        if (NewClass->IsA(UClass::StaticClass()))
            NewClass->Bind();
    }
    return Export.Object;
}

// ULinkerLoad::CreateImport
UObject *ULinkerLoad::CreateImport(INT Index)
{
    FObjectImport &Import = ImportMap(Index);
    if (!Import.XObject) {
        if (!Import.SourceLinker) {
            ++GObjBeginLoadCount;
            VerifyImport(Index);
            UObject::EndLoad();
        }
        if (Import.SourceIndex != -1) {
            Import.XObject = Import.SourceLinker->CreateExport(Import.SourceIndex);
            ++GImportCount;
        }
    }
    return Import.XObject;
}

// ULinkerLoad::IndexToObject
__declspec(noinline) UObject *ULinkerLoad::IndexToObject(INT Index)
{
    if (Index > 0)
        return CreateExport(Index - 1);
    else if (Index < 0)
        return CreateImport(-Index - 1);
    else
        return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LinkerLoad(ULinkerLoad *Linker, FName *Names, INT Index)
{
    Escape(&GMalloc);
    Escape(Linker->CreateExport(Index));
    Escape(Linker[1].CreateExport(Index + 1));
    Escape((void *)Linker->FindExportIndex(Names[0], Names[1], Names[2], Index));
    Escape((void *)Linker[1].FindExportIndex(Names[1], Names[2], Names[3], -1));
    Escape((void *)IsSameOrDerivedClassName(Names[0], Names[1]));
    Escape((void *)IsSameOrDerivedClassName(Names[2], Names[1]));
}
void Driver_IndexToObject(ULinkerLoad *Linker, INT Index)
{
    Escape(Linker->IndexToObject(Index));
}

// Not a unit. The bodies are those of the units recorded at 0x15d60 and 0x1d6f0. noinline stands
// for the callers this link does not have.

// The link reads the functions below as context. Other sources record them.

// UObject::SetLinker
__declspec(noinline) void UObject::SetLinker(ULinkerLoad *InLinker, INT InLinkerIndex)
{
    if (Linker)
        Linker->ExportMap(LinkerIndex).Object = 0;
    Linker = InLinker;
    LinkerIndex = InLinkerIndex;
}

// UObject::StaticConstructObject
__declspec(noinline) UObject *UObject::StaticConstructObject(UClass *InClass, UObject *InOuter,
                                                             FName InName, DWORD SetFlags,
                                                             UObject *Template,
                                                             FOutputDevice *Error,
                                                             UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(InClass, InOuter, InName, SetFlags, Template, Error, 0,
                                           SubobjectRoot);
    if (Result)
        (*InClass->ClassConstructor)(Result);
    return Result;
}
