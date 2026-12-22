// versus_sound_package_paths.cpp -- choosing the sound package files to read
#include "versus_sound_package_files.h"

// FSoundPackageFiles::ReadPackages: forgets the packages known so far and reads them again.
UBOOL FSoundPackageFiles::ReadPackages()
{
    Sounds.Empty();
    Packages.Empty();
    INT i;
    for (i = 0; i < NUM_READERS; i++)
        Readers[i].bFree = 1;
    OpenFile(&HeaderFile, 1);
    return OpenFile(&SoundFile, 0);
}

// FSoundPackageFiles::SetPath: closes the files and reads those at the new path.
UBOOL FSoundPackageFiles::SetPath(FString InPath)
{
    Path = InPath;
    if (HeaderFile != INVALID_HANDLE_VALUE)
        CloseHandle(HeaderFile);
    HeaderFile = INVALID_HANDLE_VALUE;
    if (SoundFile != INVALID_HANDLE_VALUE)
        CloseHandle(SoundFile);
    SoundFile = INVALID_HANDLE_VALUE;
    return ReadPackages();
}

// FSoundPackageFiles::AddFolder: adds a folder where the files are looked for.
void FSoundPackageFiles::AddFolder(FString Folder)
{
    new(&Folders) FString(Folder);
}

// Scaffolding for the link, not part of the unit.
void Escape(FMalloc **Allocator);
void Driver_Paths(FSoundPackageFiles *Files, FString *A, FString *B)
{
    Escape(&GMalloc);
    Files->SetPath(*A);
    Files->SetPath(*B);
    Files->AddFolder(*A);
    Files->AddFolder(*B);
    Files->ReadPackages();
    Files->ReadPackages();
}
