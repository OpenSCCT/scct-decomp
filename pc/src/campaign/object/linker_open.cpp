// linker_open.cpp -- ULinkerLoad: opening a package file and reading its tables
#include "class.h"
#include "linker_views.h"
#include "package.h"
#include "system_object.h"
#include "../core/app_strings.h"
#include "../core/compiled_out_check.h"
#include "../core/app_text.h"
#include "../core/feedback_context.h"
#include "../core/file_manager.h"
#include "../engine/editor_globals.h"

extern FFileManager *GFileManager;                      // 0x111c88a4
extern FFileManager *GSecondFileManager;                // 0x111c88a8, name invented
extern UBOOL GUsesSecondFileManager;                    // 0x1123281c, name invented

// VIEW: part of FNameEntry, to be joined with name.h. An entry that is read from a file has room for the longest name.
struct FNameEntryBuffer {
    INT         Index;
    DWORD       Flags;
    FNameEntry *HashNext;
    ANSICHAR    Name[100];
};

// VIEW: part of FPackageFileSummary, to be joined with linker.h
struct FPackageFileHead : public FPackageFileSummary {
    FArchive &Serialize(FArchive &Ar);                  // 0x3dd290, name invented
};

// VIEW: part of FObjectExport, to be joined with linker.h
struct FNewObjectExport : public FObjectExport {
    FNewObjectExport();                                 // 0x402b60
};

FArchive &operator<<(FArchive &Ar, FNameEntry &Entry);  // 0x3d4520

// VIEW: part of UObject, to be joined with object.h. The name is invented.
ULinkerLoad *GetLoader(INT Index);                      // 0x3d7fc0

// UObject::GetName and ULinkerLoad::Seek, which the constructor expands. The functions of their own stand in class.cpp
// and linker.cpp.
inline const TCHAR *UObject::GetName() const
{
    return *Name;
}
inline void ULinkerLoad::Seek(INT Position)
{
    Loader->Seek(Position);
}

// ULinker::GetExportClassName and GetExportClassPackage, which the constructor expands as well
inline FName ULinker::GetExportClassName(INT Index)
{
    FObjectExport &Export = ExportMap(Index);
    if (Export.ClassIndex < 0)
        return ImportMap(-Export.ClassIndex - 1).ObjectName;
    else if (Export.ClassIndex > 0)
        return ExportMap(Export.ClassIndex - 1).ObjectName;
    else
        return NAME_Class;
}
inline FName ULinker::GetExportClassPackage(INT Index)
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

// FPackageFileSummary::GetVersions: the second to fourth number
void FPackageFileSummary::GetVersions(INT &Second, INT &Third, INT &Fourth) const
{
    Second = (*(INT *)&FileVersion >> 16) & 0xffff;
    Third = *(INT *)&FileVersion3 & 0xffff;
    Fourth = (*(INT *)&FileVersion3 >> 16) & 0xffff;
}

// FPackageFileSummary::SetVersions: an engine without unk_2c has only the first number, in all 32 bits
void FPackageFileSummary::SetVersions(INT First, INT Second, INT Third, INT Fourth)
{
    if (!GSys->unk_2c) {
        *(INT *)&FileVersion = First;
    } else {
        *(INT *)&FileVersion = First | (Second << 16);
        *(INT *)&FileVersion3 = Third | (Fourth << 16);
    }
}

// HashExport: the sum that the tables of exports are searched by. The name is invented.
INT HashExport(FName ObjectName, FName ClassName, FName ClassPackage)
{
    return ObjectName.GetIndex() + ClassName.GetIndex() * 7 + ClassPackage.GetIndex() * 31;
}

// FObjectExport::FObjectExport: an export that is about to be read
FNewObjectExport::FNewObjectExport()
{
    Object = 0;
    HashNext = -1;
}

// operator<<: an import in a package
inline FArchive &operator<<(FArchive &Ar, FObjectImport &Import)
{
    Ar << Import.ClassPackage << Import.ClassName;
    Ar << Import.PackageIndex;
    Ar << Import.ObjectName;
    if (Ar.IsLoading()) {
        Import.SourceIndex = -1;
        Import.XObject = 0;
    }
    return Ar;
}

// operator<<: an export in a package
inline FArchive &operator<<(FArchive &Ar, FObjectExport &Export)
{
    Ar << *(FCompactIndex *)&Export.ClassIndex;
    Ar << *(FCompactIndex *)&Export.SuperIndex;
    Ar << Export.PackageIndex;
    Ar << Export.ObjectName;
    Ar << Export.ObjectFlags;
    Ar << *(FCompactIndex *)&Export.SerialSize;
    if (Export.SerialSize)
        Ar << *(FCompactIndex *)&Export.SerialOffset;
    return Ar;
}

// ULinkerLoad::ULinkerLoad: opens the file of a package and reads its tables
ULinkerLoad::ULinkerLoad(UObject *InParent, const TCHAR *InFilename, DWORD InLoadFlags)
    : ULinker(InParent, InFilename), LoadFlags(InLoadFlags)
{
    Loader = (GUsesSecondFileManager ? GSecondFileManager : GFileManager)->CreateFileReader(InFilename, 0, GError);
    if (!Loader)
        appThrowf(LocalizeError(L"OpenFailed", L"Core", 0));
    for (INT i = 0; i < GObjLoaders.Num(); i++)
        if (GetLoader(i)->LinkerRoot == LinkerRoot)
            appThrowf(LocalizeError(L"LinkerExists", L"Core", 0), LinkerRoot->GetName());
    GWarn->StatusUpdatef(0, 0, LocalizeProgress(L"Loading", L"Core", 0), *Filename);

    ArVer = 100;
    PackageVer = GetPackageVersion();
    PackageVer2 = GetPackageVersion2();
    PackageVer3 = GetPackageVersion3();
    ArIsLoading = ArIsPersistent = 1;
    ArForEdit = GIsEditor;
    ArForClient = 1;
    ArForServer = 1;

    ((FPackageFileHead &)Summary).Serialize(*this);
    ArVer = *(INT *)&Summary.FileVersion & 0xffff;
    Summary.GetVersions(PackageVer, PackageVer2, PackageVer3);
    check(LinkerRoot);
    if (Cast<UPackage>(LinkerRoot))
        Cast<UPackage>(LinkerRoot)->PackageFlags = Summary.PackageFlags;
    if (Summary.Tag != PACKAGE_FILE_TAG)
        GWarn->Logf(LocalizeError(L"BinaryFormat", L"Core", 0), *Filename);

    ImportMap.Empty(Summary.ImportCount);
    ExportMap.Empty(Summary.ExportCount);
    NameMap.Empty(Summary.NameCount);
    if (Summary.NameCount > 0) {
        Seek(Summary.NameOffset);
        for (INT i = 0; i < Summary.NameCount; i++) {
            FNameEntryBuffer Entry;
            *this << (FNameEntry &)Entry;
            TCHAR Text[64];
            NameMap.AddItem((Entry.Flags & ContextFlags) ? FName(CopyAnsiToUnicode(Text, Entry.Name), FNAME_Add)
                                                         : FName(NAME_None));
        }
    }
    if (Summary.ImportCount > 0) {
        Seek(Summary.ImportOffset);
        for (INT i = 0; i < Summary.ImportCount; i++) {
            FObjectImport *Import = new(ImportMap) FObjectImport;
            *this << *Import;
        }
    }
    if (Summary.ExportCount > 0) {
        Seek(Summary.ExportOffset);
        for (INT i = 0; i < Summary.ExportCount; i++) {
            FObjectExport *Export = new(ExportMap) FNewObjectExport;
            *this << *Export;
        }
    }

    for (INT Hash = 0; Hash < ARRAY_COUNT(ExportHash); Hash++)
        ExportHash[Hash] = -1;
    for (INT Index = 0; Index < ExportMap.Num(); Index++) {
        INT Hash = HashExport(ExportMap(Index).ObjectName, GetExportClassName(Index), GetExportClassPackage(Index)) & 255;
        ExportMap(Index).HashNext = ExportHash[Hash];
        ExportHash[Hash] = Index;
    }

    ((TArray<UObject *> &)GObjLoaders).AddItem(this);   // object.h gives the array another element type
    if (!(LoadFlags & LOAD_NoImports))
        Verify();
    Success = 1;
}

