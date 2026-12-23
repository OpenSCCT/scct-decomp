// versus_object_loading.h -- the package linker as UObject's loading functions use it
#ifndef VERSUS_OBJECT_LOADING_H
#define VERSUS_OBJECT_LOADING_H

#include "versus_core_objects.h"
#include "versus_engine_globals.h"

// An imported object: 0x18 bytes.
struct FObjectImport {
    FName ClassPackage;
    FName ClassName;
    short PackageIndex;
    short SourceIndex;
    FName ObjectName;
    UObject *XObject;
    ULinkerLoad *SourceLinker;
};

// An exported object: 0x1c bytes.
struct FObjectExport {
    short ClassIndex;
    short SuperIndex;
    short PackageIndex;
    short HashNext;
    FName ObjectName;
    DWORD ObjectFlags;
    INT SerialSize;
    UObject *Object;
    INT SerialOffset;
};

extern INT GImportCount;

class ULinker : public UObject {
public:
    UObject *LinkerRoot;
    BYTE unk_2c[0x50 - 0x2c];
    FGuid Guid;
    BYTE unk_60[0x78 - 0x60];
    TArray<FObjectImport> ImportMap;
    TArray<FObjectExport> ExportMap;
    BYTE unk_90[0xec - 0x90];
};

class ULinkerLoad : public ULinker {
public:
    INT ExportHash[256];

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ULinkerLoad(UObject *InOuter, const TCHAR *InFilename, DWORD InLoadFlags);
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(StaticClass(), InOuter, InName, Flags, 0, GError, 0, 0);
    }

    FName ExportClassPackage(const FObjectExport &Export)
    {
        if (Export.ClassIndex < 0)
            return ImportMap(-ImportMap(-Export.ClassIndex - 1).PackageIndex - 1).ObjectName;
        else if (Export.ClassIndex > 0)
            return LinkerRoot->GetFName();
        else
            return NAME_Core;
    }
    FName ExportClassName(const FObjectExport &Export)
    {
        if (Export.ClassIndex < 0)
            return ImportMap(-Export.ClassIndex - 1).ObjectName;
        else if (Export.ClassIndex > 0)
            return ExportMap(Export.ClassIndex - 1).ObjectName;
        else
            return NAME_Class;
    }
    void VerifyImport(INT Index);
    UObject *CreateImport(INT Index)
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
    UObject *IndexToObject(INT Index)
    {
        if (Index > 0)
            return CreateExport(Index - 1);
        else if (Index < 0)
            return CreateImport(-Index - 1);
        else
            return 0;
    }

    // The export's index by name, or -1. The link passes `this` in ebx.
    INT FindExportIndex(FName ClassName, FName ClassPackage, FName ObjectName, INT PackageIndex);
    // The export as an object, created on first use. The link passes `this` on the stack.
    // FAKEMATCH: the original is an ordinary member function; the link passes its
    // object on the stack, which __stdcall imitates here.
    UObject *__stdcall CreateExport(INT Index);
};

// The network's package map. Slot 31 tells whether a package may be used.
class UPackageMap : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual UBOOL SupportsPackage(UObject *Package);
};

#endif // VERSUS_OBJECT_LOADING_H
