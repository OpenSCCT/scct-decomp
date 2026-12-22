// versus_object_saving.h -- the package linker as UObject::SavePackage uses it
#ifndef VERSUS_OBJECT_SAVING_H
#define VERSUS_OBJECT_SAVING_H

#include "versus_object_archive.h"
#include "versus_object_loading.h"

// What one earlier save of the package held.
struct FGenerationInfo {
    INT ExportCount;
    INT NameCount;

    FGenerationInfo(INT InExportCount, INT InNameCount)
        : ExportCount(InExportCount), NameCount(InNameCount)
    {
    }
};

// The header of a package file.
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

    // The link passes the archive in esi and the summary in ecx.
    friend FArchive &operator<<(FArchive &Ar, FPackageFileSummary &Summary);
};

// The part of the package linker that every direction shares, as saving sees it.
class ULinkerTables : public UObject {
public:
    UObject *LinkerRoot;
    FPackageFileSummary Summary;
    TArray<INT> NameMap;
    TArray<FObjectImport> ImportMap;
    TArray<FObjectExport> ExportMap;
    INT Success;
    FString Filename;
    DWORD ContextFlags;

    // An export's path, below the package's own name.
    FString GetExportPathName(INT Index, const TCHAR *FakeRoot = 0);
};

class ULinkerSave : public ULinkerTables, public FArchive {
public:
    FArchive *Saver;
    TArray<INT> ObjectIndices;
    TArray<INT> NameIndices;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ULinkerSave(UObject *InOuter, const TCHAR *InFilename, UBOOL bCompressed);
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(StaticClass(), InOuter, InName, Flags, 0, GError, 0, 0);
    }
};
extern ULinkerSave *GTempSave;          // the linker whose tables are being sorted

#endif // VERSUS_OBJECT_SAVING_H
