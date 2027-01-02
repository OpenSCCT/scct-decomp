// linker_save_open.cpp -- ULinkerSave: opening a package file to write it, and the number of the build it names
#include "class.h"
#include "linker_views.h"
#include "package.h"
#include "system_object.h"
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/file_manager.h"
#include "../engine/editor_globals.h"

extern FFileManager *GFileManager;                      // 0x111c88a4
extern FOutputDevice *GThrow;                           // 0x111c889c, name invented: errors become exceptions

unsigned int Unk_10cd2390(const TCHAR *AppName, const TCHAR *KeyName, INT Default, const TCHAR *FileName);

extern INT GBuildNumber;                                // 0x111c9ba0, name invented, -1 at first

// VIEW: part of ULinkerLoad, to be joined with linker.h
class ULinkerLoadOpen : public ULinkerLoad {
public:
    void CreateAllExports();                            // 0x404790
};

// FPackageFileSummary::SetVersions, which the constructor expands. The function of its own stands in linker_open.cpp.
inline void FPackageFileSummary::SetVersions(INT First, INT Second, INT Third, INT Fourth)
{
    if (!GSys->unk_2c) {
        *(INT *)&FileVersion = First;
    } else {
        *(INT *)&FileVersion = First | (Second << 16);
        *(INT *)&FileVersion3 = Third | (Fourth << 16);
    }
}

// GetBuildNumber: the version that Version.txt in the folder of the game names
INT GetBuildNumber()
{
    if (GBuildNumber < 0) {
        TCHAR Filename[128];
        appStrcpy(Filename, *GFileManager->GetDefaultDirectory());
        appStrcat(Filename, L"\\Version.txt");
        GBuildNumber = Unk_10cd2390(L"SUMMARY", L"VERSION", 100, Filename);
    }
    return GBuildNumber;
}

// ULinkerLoad::CreateAllExports: makes every object of the package. The name is invented.
void ULinkerLoadOpen::CreateAllExports()
{
    for (INT i = 0; i < Summary.ExportCount; i++)
        CreateExport(i);
}

// ULinkerSave::ULinkerSave: opens the file of a package that is about to be written
ULinkerSave::ULinkerSave(UObject *InParent, const TCHAR *InFilename) : ULinker(InParent, InFilename), Saver(0)
{
    Saver = GFileManager->CreateFileWriter(InFilename, 0, GThrow);
    if (!Saver)
        appThrowf(LocalizeError(L"OpenFailed", L"Core", 0));

    Summary.Tag = PACKAGE_FILE_TAG;
    Summary.SetVersions(GetBuildNumber(), GetPackageVersion(), GetPackageVersion2(), GetPackageVersion3());
    Summary.PackageFlags = Cast<UPackage>(LinkerRoot) ? Cast<UPackage>(LinkerRoot)->PackageFlags : 0;
    ArIsSaving = 1;
    ArIsPersistent = 1;
    ArForEdit = GIsEditor;
    ArForClient = 1;
    ArForServer = 1;

    ObjectIndices.AddZeroed(UObject::GObjObjects.Num());
    NameIndices.AddZeroed(FName::Names.Num());
    Success = 1;
}
