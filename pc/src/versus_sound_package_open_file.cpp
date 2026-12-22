// versus_sound_package_open_file.cpp -- opening a sound package file and reading its packages
#include "versus_sound_package_files.h"

extern const TCHAR DefaultPath[];

// FSoundPackageFiles::OpenFile: opens the file of one kind in the first folder that has it and
// reads its list of packages.
UBOOL FSoundPackageFiles::OpenFile(HANDLE *File, UBOOL bHeader)
{
    if (*File != INVALID_HANDLE_VALUE)
        CloseHandle(*File);
    *File = INVALID_HANDLE_VALUE;
    INT i = 0;
    while (*File == INVALID_HANDLE_VALUE && i < Folders.Num()) {
        FString Filename(Folders(i));
        if (Path.Num())
            Filename.Append(&Path(0));
        if (bHeader)
            Filename.Append(L".hds");
        else
            Filename.Append(L".uas");
        *File = TCHAR_CALL_OS(CreateFileW(*Filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL, 0), CreateFileA(TCHAR_TO_ANSI(*Filename), GENERIC_READ,
            FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0));
        i++;
    }
    if (*File == INVALID_HANDLE_VALUE) {
        if (_wcsicmp(*Path, DefaultPath) != 0) {
            FString Missing(Path);
            if (bHeader)
                Missing += L".hds";
            else
                Missing += L".uas";
        }
        return 1;
    }
    SetFilePointer(*File, 0, 0, FILE_BEGIN);
    INT PackageCount;
    DWORD BytesRead;
    if (!ReadFile(*File, &PackageCount, sizeof(PackageCount), &BytesRead, 0)
        || BytesRead != sizeof(PackageCount))
        return 1;
    for (INT j = 0; j < PackageCount; j++) {
        ANSICHAR Name[0x40];
        DWORD Offset = 0;
        if (!ReadFile(*File, Name, sizeof(Name), &BytesRead, 0) || BytesRead != sizeof(Name))
            break;
        if (!ReadFile(*File, &Offset, sizeof(Offset), &BytesRead, 0)
            || BytesRead != sizeof(Offset))
            break;
        INT Index = Packages.Add();
        strcpy(Packages(Index).Name, Name);
        Packages(Index).Offset = Offset;
        Packages(Index).bLoaded = 0;
        Packages(Index).bHeaderFile = bHeader;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_OpenFile(FSoundPackageFiles *Files, HANDLE *A, HANDLE *B)
{
    Files->OpenFile(A, 1);
    Files->OpenFile(B, 0);
}
