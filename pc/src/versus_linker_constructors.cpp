// versus_linker_constructors.cpp -- constructing the package linkers
#include "versus_linker_tables.h"

// ULinker::ULinker: Success holds a marker until the linker is ready, and the context flags say
// which objects this program loads.
ULinker::ULinker(UObject *InRoot, const TCHAR *InFilename)
    : LinkerRoot(InRoot), Success(123456), Filename(InFilename), ContextFlags(0)
{
    if (GIsClient)
        ContextFlags |= RF_LoadForClient;
    if (GIsServer)
        ContextFlags |= RF_LoadForServer;
}

// ULinkerSave::ULinkerSave: opens the file and starts the summary.
ULinkerSave::ULinkerSave(UObject *InParent, const TCHAR *InFilename, DWORD unk_3)
    : ULinker(InParent, InFilename), Saver(0)
{
    Saver = GFileManager->CreateFileWriter(InFilename, 0, GNull, unk_3);
    if (!Saver)
        appThrowf(L"Error opening file");

    FPackageFileSummary &Header = Summary;
    Header.Tag = PACKAGE_FILE_TAG;
    Header.FileVersion = PACKAGE_FILE_VERSION;
    UPackage *Package = Cast<UPackage>(LinkerRoot);
    Header.PackageFlags = Package ? Package->PackageFlags : 0;

    ArIsSaving = 1;
    ArIsPersistent = 1;
    ArForEdit = 0;
    ArForClient = 1;
    ArForServer = 1;

    ObjectIndices.AddZeroed(GObjObjects.Num());
    NameIndices.AddZeroed(FName_Names.Num());
    Success = 1;
}

// Scaffolding for the link, not part of the unit.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }

void Driver_LinkerConstructors(void *Memory, UObject *Root, const TCHAR *Filename, DWORD Flags)
{
    new((EInternal *)Memory) ULinkerSave(Root, Filename, Flags);
}
