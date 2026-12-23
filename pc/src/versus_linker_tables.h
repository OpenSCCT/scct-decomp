// versus_linker_tables.h -- the package linker: its tables, its archive half and its members
//
// Offsets come from the retail code at 0x57880-0x5a000. Class names are the engine's own
// registrations; member names follow the role the code gives each of them.
#ifndef VERSUS_LINKER_TABLES_H
#define VERSUS_LINKER_TABLES_H

#include "versus_linker_objects.h"
#include "versus_app_memzero.h"
#include "versus_core_archive.h"

class FLazyLoader;

inline FCompactIndex &CompactIndex(INT &Value) { return *(FCompactIndex *)&Value; }

FArchive &operator<<(FArchive &Ar, TArray<FName> &Array);
FArchive &operator<<(FArchive &Ar, FNameEntry &Entry);

// Bulk data that is read when it is first used.
class FLazyLoader {
public:
    virtual void Load() = 0;
    virtual void Unload() = 0;

    FArchive *SavedAr;
    INT SavedPos;
};

// An imported object: 0x18 bytes.
struct FObjectImport {
    FName ClassPackage;
    FName ClassName;
    SWORD PackageIndex;
    SWORD SourceIndex;
    FName ObjectName;
    UObject *XObject;
    ULinkerLoad *SourceLinker;
};

// An exported object: 0x1c bytes.
struct FObjectExport {
    SWORD ClassIndex;
    SWORD SuperIndex;
    SWORD PackageIndex;
    SWORD HashNext;
    FName ObjectName;
    DWORD ObjectFlags;
    INT SerialOffset;
    UObject *Object;
    INT SerialSize;

    FObjectExport() : HashNext(-1), Object(0) {}
};

// The sizes of the tables when a generation of the package was saved.
struct FGenerationInfo {
    INT ExportCount;
    INT NameCount;

    FGenerationInfo(INT InExportCount, INT InNameCount)
        : ExportCount(InExportCount), NameCount(InNameCount)
    {
    }
};

// The header of a package file: 0x40 bytes.
struct FPackageFileSummary {
    INT Tag;
    INT FileVersion;
    DWORD PackageFlags;
    INT NameCount;
    INT NameOffset;
    INT ExportCount;
    INT ExportOffset;
    INT ImportCount;
    INT ImportOffset;
    FGuid Guid;
    TArray<FGenerationInfo> Generations;

    FPackageFileSummary()
    {
        appMemzero(this, sizeof(*this));
    }
    INT GetFileVersion() const { return FileVersion & 0xffff; }
    INT GetFileVersionLicensee() const { return (FileVersion >> 16) & 0xffff; }
};

FArchive &operator<<(FArchive &Ar, FPackageFileSummary &Summary);
FArchive &operator<<(FArchive &Ar, FObjectImport &Import);
FArchive &operator<<(FArchive &Ar, FObjectExport &Export);

extern INT GObjBeginLoadCount;
extern INT GImportCount;

class FFileManager {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error,
                                       DWORD unk_3) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error,
                                       DWORD unk_3) = 0;
};
extern FFileManager *GFileManager;
extern UBOOL GIsClient;
extern UBOOL GIsServer;
extern UBOOL GIsLoadingGameMap;     // 0 only while the entry map loads; the name is invented
extern FOutputDevice *GThrow;       // throws the text it is given; the name is invented

class ULinker : public UObject {
public:
    ULinker(UObject *InRoot, const TCHAR *InFilename);
    virtual void Serialize(FArchive &Ar);

    UObject *LinkerRoot;
    FPackageFileSummary Summary;
    TArray<FName> NameMap;
    TArray<FObjectImport> ImportMap;
    TArray<FObjectExport> ExportMap;
    INT Success;
    FString Filename;
    DWORD ContextFlags;

    FString GetImportFullName(INT Index);
};

class ULinkerLoad : public ULinker, public FArchive {
public:
    DWORD LoadFlags;
    UBOOL Verified;
    INT ExportHash[256];
    TArray<FLazyLoader *> LazyLoaders;
    FArchive *Loader;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ULinkerLoad(UObject *InParent, const TCHAR *InFilename, DWORD InLoadFlags);
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual INT Tell()
    {
        return Loader->Tell();
    }
    virtual void Seek(INT Position)
    {
        Loader->Seek(Position);
    }
    virtual void Preload(UObject *Object);
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);
    virtual void AttachLazyLoader(FLazyLoader *LazyLoader);
    virtual void DetachLazyLoader(FLazyLoader *LazyLoader);

    FName ExportClassPackage(INT i)
    {
        FObjectExport &Export = ExportMap(i);
        if (Export.ClassIndex < 0) {
            FObjectImport &Import = ImportMap(-Export.ClassIndex - 1);
            return ImportMap(-Import.PackageIndex - 1).ObjectName;
        } else if (Export.ClassIndex > 0) {
            return LinkerRoot->GetFName();
        } else {
            return NAME_Core;
        }
    }
    FName ExportClassName(INT i)
    {
        FObjectExport &Export = ExportMap(i);
        if (Export.ClassIndex < 0)
            return ImportMap(-Export.ClassIndex - 1).ObjectName;
        else if (Export.ClassIndex > 0)
            return ExportMap(Export.ClassIndex - 1).ObjectName;
        else
            return NAME_Class;
    }
    void Verify();
    void VerifyImport(INT Index);
    UObject *CreateImport(INT Index);
    UObject *IndexToObject(INT Index);
    UObject *CreateImportInline(INT Index);
    UObject *IndexToObjectInline(INT Index);
    INT FindExportIndex(FName ClassName, FName ClassPackage, FName ObjectName, INT PackageIndex);
    UObject *CreateExport(INT Index);
    void DetachAllLazyLoaders(UBOOL Load);
};

class ULinkerSave : public ULinker, public FArchive {
public:
    FArchive *Saver;
    TArray<INT> ObjectIndices;
    TArray<INT> NameIndices;

    ULinkerSave(UObject *InParent, const TCHAR *InFilename, DWORD unk_3);
    virtual void Destroy();
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);
    virtual INT MapName(FName *Name);
    virtual INT MapObject(UObject *Object);
};

#endif // VERSUS_LINKER_TABLES_H
