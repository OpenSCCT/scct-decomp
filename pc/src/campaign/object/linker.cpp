// linker.cpp -- ULinker, ULinkerLoad and ULinkerSave: the tables of a package file, and the archive halves
// of the linkers that hand their calls on to the file
#include "class.h"
#include "linker.h"
#include "package.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/array_archive.h"
#include "../engine/editor_globals.h"

// ULinkerLoad::Seek: moves the position in the file that is read. Vtable slot 15 of the archive half.
void ULinkerLoad::Seek(INT Position)
{
    Loader->Seek(Position);
}

// ULinkerLoad::Tell: the position in the file that is read. Vtable slot 10 of the archive half.
INT ULinkerLoad::Tell()
{
    return Loader->Tell();
}

// ULinkerLoad::TotalSize: the size of the file that is read. Vtable slot 11 of the archive half.
INT ULinkerLoad::TotalSize()
{
    return Loader->TotalSize();
}

// ULinkerLoad::Serialize: reads plain memory from the file.
void ULinkerLoad::Serialize(void *Data, INT Num)
{
    Loader->Serialize(Data, Num);
}

// ULinkerSave::Destroy: closes the file.
void ULinkerSave::Destroy()
{
    if (Saver)
        delete Saver;
    Saver = 0;
    UObject::Destroy();
}

// ULinkerSave::Seek: moves the position in the file that is written. Vtable slot 15 of the archive half.
void ULinkerSave::Seek(INT Position)
{
    Saver->Seek(Position);
}

// ULinkerSave::Tell: the position in the file that is written. Vtable slot 10 of the archive half.
INT ULinkerSave::Tell()
{
    return Saver->Tell();
}

// ULinkerSave::Serialize: writes plain memory to the file.
void ULinkerSave::Serialize(void *Data, INT Num)
{
    Saver->Serialize(Data, Num);
}

// FObjectExport::FObjectExport: the entry of an object that is about to be saved. The indices are filled
// in later.
FObjectExport::FObjectExport(UObject *InObject)
    : ClassIndex(0), SuperIndex(0), PackageIndex(0), ObjectName(InObject ? InObject->GetFName() : FName(NAME_None)),
      ObjectFlags(InObject ? InObject->GetFlags() & RF_Load : 0), SerialSize(0), SerialOffset(0), Object(InObject)
{
}

// FObjectImport::FObjectImport: the entry of an object of another package that is about to be saved.
FObjectImport::FObjectImport(UObject *InObject)
    : ClassPackage(InObject->GetClass()->GetOuter()->GetFName()), ClassName(InObject->GetClass()->GetFName()),
      PackageIndex(0), ObjectName(InObject->GetFName()), XObject(InObject), SourceLinker(0), SourceIndex(-1)
{
    UObject::GImportCount++;
}

// ULinker::GetExportClassPackage: the package of the class of an export.
FName ULinker::GetExportClassPackage(INT Index)
{
    FObjectExport &Export = ExportMap(Index);
    if (Export.ClassIndex < 0) {
        FObjectImport &Import = ImportMap(-Export.ClassIndex - 1);
        return ImportMap(-Import.PackageIndex - 1).ObjectName;
    } else if (Export.ClassIndex > 0) {
        return LinkerRoot->GetFName();
    } else {
        return NAME_Core;
    }
}

// ULinker::GetExportClassName: the name of the class of an export.
FName ULinker::GetExportClassName(INT Index)
{
    FObjectExport &Export = ExportMap(Index);
    if (Export.ClassIndex < 0)
        return ImportMap(-Export.ClassIndex - 1).ObjectName;
    else if (Export.ClassIndex > 0)
        return ExportMap(Export.ClassIndex - 1).ObjectName;
    else
        return NAME_Class;
}

// ULinkerLoad::Preload: reads an object of the file if that is still to be done. The object above a structure
// comes first. Afterwards the file stands where it stood before.
void ULinkerLoad::Preload(UObject *Object)
{
    if (Object->GetLinker() == this) {
        if (Object->GetFlags() & RF_NeedLoad) {
            if (Object->IsA(UStruct::StaticClass()) && ((UStruct *)Object)->SuperField)
                Preload(((UStruct *)Object)->SuperField);
            FObjectExport &Export = ExportMap(Object->LinkerIndex);
            INT SavedPos = Loader->Tell();
            Loader->Seek(Export.SerialOffset);
            Loader->Precache(Export.SerialSize);
            Object->ClearFlags(RF_NeedLoad);
            Object->SetFlags(RF_Preloading);
            Object->Serialize(*this);
            Object->ClearFlags(RF_Preloading);
            if (!Object->VirtualSlot23())
                Tell();
            Loader->Seek(SavedPos);
        }
    } else if (Object->GetLinker()) {
        Object->GetLinker()->Preload(Object);
    }
}

// ULinkerLoad::DetachExport: an export that has been created forgets its place in this file.
void ULinkerLoad::DetachExport(INT Index)
{
    ExportMap(Index).Object->IsValid();
    ExportMap(Index).Object->SetLinker(0, -1);
}

// ULinkerSave::MapName: the place of a name in the name table of the file.
INT ULinkerSave::MapName(FName *Name)
{
    return NameIndices(Name->GetIndex());
}

// ULinkerSave::MapObject: the place of an object in the tables of the file, 0 for no object.
INT ULinkerSave::MapObject(UObject *Object)
{
    return Object ? ObjectIndices(Object->GetIndex()) : 0;
}

// ULinker::Serialize: counts the tables and shows the archive every object and name in them.
void ULinker::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar.CountBytes(ImportMap.ArrayNum * sizeof(FObjectImport), ImportMap.ArrayMax * sizeof(FObjectImport));
    Ar.CountBytes(ExportMap.ArrayNum * sizeof(FObjectExport), ExportMap.ArrayMax * sizeof(FObjectExport));
    Ar << NameMap << LinkerRoot;
    for (INT i = 0; i < ExportMap.Num(); i++)
        Ar << ExportMap(i).ObjectName;
    for (INT j = 0; j < ImportMap.Num(); j++) {
        FObjectImport &Import = ImportMap(j);
        Ar << (UObject *&)Import.SourceLinker;
        Ar << Import.ClassPackage << Import.ClassName;
    }
}

// ULinkerLoad::IndexToObject: the object that an index of the file stands for: above 0 an export, below 0
// an import, 0 none.
UObject *ULinkerLoad::IndexToObject(INT Index)
{
    if (Index > 0)
        return CreateExport(Index - 1);
    else if (Index < 0)
        return CreateImport(-Index - 1);
    else
        return 0;
}

// ULinkerLoad::CreateImport: the object of an import. Its package is searched for on the first call.
UObject *ULinkerLoad::CreateImport(INT Index)
{
    FObjectImport &Import = ImportMap(Index);
    if (!Import.XObject) {
        if (!Import.SourceLinker) {
            BeginLoad();
            VerifyImport(Index);
            EndLoad();
        }
        if (Import.SourceIndex != -1) {
            Import.XObject = Import.SourceLinker->CreateExport(Import.SourceIndex);
            GImportCount++;
        }
    }
    return Import.XObject;
}

// ULinkerLoad::Serialize: counts the list of lazy loaders as well.
void ULinkerLoad::Serialize(FArchive &Ar)
{
    ULinker::Serialize(Ar);
    LazyLoaders.CountBytes(Ar);
}

// ULinkerLoad::DetachAllLazyLoaders: every lazy loader forgets the file, after it has read its data if
// Load is set.
void ULinkerLoad::DetachAllLazyLoaders(UBOOL Load)
{
    for (INT i = 0; i < LazyLoaders.Num(); i++) {
        FLazyLoader *LazyLoader = LazyLoaders(i);
        if (Load)
            LazyLoader->Load();
        LazyLoader->SavedAr = 0;
        LazyLoader->SavedPos = 0;
    }
    LazyLoaders.Empty();
}

// ULinkerLoad::Verify: finds the package of every import once.
void ULinkerLoad::Verify()
{
    if (!Verified) {
        if (Cast<UPackage>(LinkerRoot))
            Cast<UPackage>(LinkerRoot)->PackageFlags &= ~PKG_BrokenLinks;
        for (INT i = 0; i < Summary.ImportCount; i++)
            VerifyImport(i);
    }
    Verified = 1;
}

// ULinkerLoad::FindExportIndex: the export of this name and class that lies in the export PackageIndex, or
// anywhere if that is -1. Without an exact one it takes an export whose class descends from the class. The
// class Mesh is looked for once more under its later name.
INT ULinkerLoad::FindExportIndex(FName ClassName, FName ClassPackage, FName ObjectName, INT PackageIndex)
{
Rehash:
    INT i;
    for (i = ExportHash[(ClassName.GetIndex() * 7 + ClassPackage.GetIndex() * 31 + ObjectName.GetIndex()) & 255];
         i != -1;) {
        FObjectExport &Export = ExportMap(i);
        if (Export.ObjectName == ObjectName && (Export.PackageIndex == PackageIndex || PackageIndex == -1)
            && GetExportClassPackage(i) == ClassPackage && GetExportClassName(i) == ClassName)
            return i;
        i = Export.HashNext;
    }
    for (i = 0; i < ExportMap.Num(); i++) {
        FObjectExport &Export = ExportMap(i);
        if (Export.ObjectName == ObjectName && (PackageIndex == -1 || Export.PackageIndex == PackageIndex)) {
            UClass *ExportClass = Cast<UClass>(IndexToObject(Export.ClassIndex));
            for (UField *Super = ExportClass; Super; Super = Super->SuperField)
                if (Super->GetFName() == ClassName)
                    return i;
        }
    }
    if (appStricmp(*ClassName, L"Mesh") == 0) {
        ClassName = FName(L"LodMesh");
        goto Rehash;
    }
    return -1;
}

// ULinkerLoad::Create: the export of this class and name. -1 stands for one that exists if only that is asked.
UObject *ULinkerLoad::Create(UClass *ObjectClass, FName ObjectName, DWORD LoadFlags, UBOOL Checked)
{
    INT Index = FindExportIndex(ObjectClass->GetFName(), ObjectClass->GetOuter()->GetFName(), ObjectName, -1);
    if (Index != -1)
        return (LoadFlags & LOAD_Verify) ? (UObject *)-1 : CreateExport(Index);
    if (Checked)
        appThrowf(LocalizeError(L"FailedCreate", L"Core", 0), ObjectClass->GetName(), *ObjectName);
    return 0;
}

// ULinkerLoad::Destroy: every object that came from the file forgets it, then the file is closed.
void ULinkerLoad::Destroy()
{
    DetachAllLazyLoaders(0);
    for (INT i = 0; i < ExportMap.Num(); i++)
        if (ExportMap(i).Object)
            DetachExport(i);
    GObjLoaders.RemoveItem(this);
    if (Loader)
        delete Loader;
    Loader = 0;
    UObject::Destroy();
}

// ULinker::ULinker: an empty package. Its objects are loaded for whatever runs here.
ULinker::ULinker(UObject *InRoot, const TCHAR *InFilename)
    : LinkerRoot(InRoot), Success(123456), Filename(InFilename), ContextFlags(0)
{
    if (GIsEditor)
        ContextFlags |= RF_LoadForEdit;
    if (GIsClient)
        ContextFlags |= RF_LoadForClient;
    if (GIsServer)
        ContextFlags |= RF_LoadForServer;
}

// ULinkerLoad::AttachLazyLoader: notes where a lazy array finds its data in the file.
void ULinkerLoad::AttachLazyLoader(FLazyLoader *LazyLoader)
{
    LazyLoaders.AddItem(LazyLoader);
    LazyLoader->SavedAr = this;
    LazyLoader->SavedPos = Tell();
}

// ULinkerLoad::DetachLazyLoader: a lazy array forgets the file.
void ULinkerLoad::DetachLazyLoader(FLazyLoader *LazyLoader)
{
    LazyLoaders.RemoveItem(LazyLoader);
    LazyLoader->SavedAr = 0;
    LazyLoader->SavedPos = 0;
}
