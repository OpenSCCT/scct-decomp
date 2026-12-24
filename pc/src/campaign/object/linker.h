// linker.h -- the tables of a package file and the linkers that read and write one
//
// The sizes of the three classes come from their registrations. The offsets come from the retail code at
// 0x4027a0-0x4054d0. The names of the members are taken over from the Versus sources, where the same
// functions use members of the same kind.
#ifndef CAMPAIGN_OBJECT_LINKER_H
#define CAMPAIGN_OBJECT_LINKER_H

#include "../core/app_memory.h"
#include "../core/guid.h"
#include "../core/lazy_array.h"
#include "object.h"

const INT PACKAGE_FILE_TAG = 0x9e2a83c1;

// An object that the package takes from another package: 0x20 bytes. It is found by its own name, its
// class and the import that it lies in.
struct FObjectImport {
    FName        ClassPackage;      // the package of its class
    FName        ClassName;
    INT          unk_8;             // not set for a new entry
    INT          PackageIndex;      // the import it lies in, as -1 - index, or 0
    FName        ObjectName;
    UObject     *XObject;           // the object when it has been found
    ULinkerLoad *SourceLinker;      // the package that exports it
    INT          SourceIndex;       // its export there, or -1

    FObjectImport() {}
    FObjectImport(UObject *InObject);           // 0x402bf0
};

// An object that the package holds: 0x24 bytes.
struct FObjectExport {
    INT      ClassIndex;            // above 0 an export, below 0 an import, 0 for a class
    INT      SuperIndex;
    INT      PackageIndex;          // the export it lies in, or 0
    FName    ObjectName;
    DWORD    ObjectFlags;
    INT      SerialSize;
    INT      SerialOffset;
    UObject *Object;                // the object when it has been created
    INT      HashNext;              // the next export of the same hash bucket

    FObjectExport() {}
    FObjectExport(UObject *InObject);           // 0x402b80
};

// The sizes of the tables when a generation of the package was saved.
struct FGenerationInfo {
    INT ExportCount;
    INT NameCount;

    FGenerationInfo(INT InExportCount, INT InNameCount)     // 0x402740
        : ExportCount(InExportCount), NameCount(InNameCount) {}
};

// The head of a package file: 0x44 bytes.
struct FPackageFileSummary {
    INT Tag;
    _WORD FileVersion;              // four numbers; an engine without unk_2c sets the first two as one INT
    _WORD FileVersion2;             // the names of this one and the next two are invented
    _WORD FileVersion3;
    _WORD FileVersion4;
    DWORD PackageFlags;
    INT NameCount;
    INT NameOffset;
    INT ExportCount;
    INT ExportOffset;
    INT ImportCount;
    INT ImportOffset;
    FGuid Guid;
    TArray<FGenerationInfo> Generations;

    FPackageFileSummary() { appMemzero(this, sizeof(*this)); }

    void GetVersions(INT &Second, INT &Third, INT &Fourth) const;       // 0x402ad0, name invented
    void SetVersions(INT First, INT Second, INT Third, INT Fourth);     // 0x402b00, name invented
};

// Core.Linker: 0xa8 bytes, 24 virtual functions (table at 0x11132c88)
class ULinker : public UObject {
public:
    ULinker(UObject *InRoot, const TCHAR *InFilename);      // 0x404bc0

    void Serialize(FArchive &Ar);                           // 0x403300

    FName GetExportClassPackage(INT Index);                 // 0x402c30
    FName GetExportClassName(INT Index);                    // 0x402c80

    UObject              *LinkerRoot;       // 0x28: the package
    FPackageFileSummary   Summary;          // 0x2c
    TArray<FName>         NameMap;          // 0x70
    TArray<FObjectImport> ImportMap;        // 0x7c
    TArray<FObjectExport> ExportMap;        // 0x88
    INT                   Success;          // 0x94: 123456 until the constructor of a linker has finished
    FString               Filename;         // 0x98
    DWORD                 ContextFlags;     // 0xa4: RF_LoadForClient, RF_LoadForServer, RF_LoadForEdit

    DECLARE_LAZY_CLASS_IN(ULinker, L"Core")
};

// Core.LinkerLoad: 0x4fc bytes. Reads a package file.
class ULinkerLoad : public ULinker, public FArchive {
public:
    ULinkerLoad(UObject *InParent, const TCHAR *InFilename, DWORD InLoadFlags);     // 0x404c80

    void Destroy();                                         // 0x404ad0
    void Serialize(FArchive &Ar);                           // 0x404540

    // The archive half reads from the file.
    void Serialize(void *Data, INT Num);                    // 0x402790
    void Preload(UObject *Object);                          // 0x402cd0
    FArchive &operator<<(FName &Name);                      // 0x3def30
    FArchive &operator<<(UObject *&Object);                 // 0x3deef0
    INT Tell();                                             // 0x402770
    INT TotalSize();                                        // 0x402780
    void Seek(INT Position);                                // 0x402760
    void AttachLazyLoader(FLazyLoader *LazyLoader);         // 0x404b60
    void DetachLazyLoader(FLazyLoader *LazyLoader);         // 0x404ba0

    void Verify();                                          // 0x404720
    void VerifyImport(INT Index);                           // 0x403ee0
    INT FindExportIndex(FName ClassName, FName ClassPackage, FName ObjectName, INT PackageIndex);   // 0x4047c0
    UObject *CreateExport(INT Index);                       // 0x404380
    UObject *CreateImport(INT Index);                       // 0x4044b0
    UObject *IndexToObject(INT Index);                      // 0x404510
    UObject *Create(UClass *ObjectClass, FName ObjectName, DWORD LoadFlags, UBOOL Checked);         // 0x404a50
    void DetachExport(INT Index);                           // 0x402de0
    void DetachAllLazyLoaders(UBOOL Load);                  // 0x404570

    DWORD                 LoadFlags;        // 0xe4
    UBOOL                 Verified;         // 0xe8
    INT                   ExportHash[256];  // 0xec: the first export of each hash bucket
    TArray<FLazyLoader *> LazyLoaders;      // 0x4ec
    FArchive             *Loader;           // 0x4f8: the file

    DECLARE_LAZY_CLASS_IN(ULinkerLoad, L"Core")
};

// Core.LinkerSave: 0x100 bytes. Writes a package file.
class ULinkerSave : public ULinker, public FArchive {
public:
    ULinkerSave(UObject *InParent, const TCHAR *InFilename);        // 0x405360

    void Destroy();                                         // 0x4027a0

    // The archive half writes to the file.
    void Serialize(void *Data, INT Num);                    // 0x4027f0
    FArchive &operator<<(FName &Name);                      // 0x3df090
    FArchive &operator<<(UObject *&Object);                 // 0x3df0c0
    INT MapName(FName *Name);                               // 0x402e20
    INT MapObject(UObject *Object);                         // 0x402e30
    INT Tell();                                             // 0x4027e0
    void Seek(INT Position);                                // 0x4027d0

    FArchive   *Saver;                      // 0xe4: the file
    TArray<INT> ObjectIndices;              // 0xe8: by the index of an object, its place in the tables
    TArray<INT> NameIndices;                // 0xf4: by the index of a name, its place in the name table

    DECLARE_LAZY_CLASS_IN(ULinkerSave, L"Core")
};

#endif // CAMPAIGN_OBJECT_LINKER_H
