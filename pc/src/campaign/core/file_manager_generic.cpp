// file_manager_generic.cpp -- the functions of a file manager that need nothing but its other functions
#include "app_text.h"
#include "file_manager.h"

// FFileManagerGeneric::FileSize: the size of a file, or -1 without one.
// The name is that of the same function in Versus.
INT FFileManagerGeneric::FileSize(const TCHAR *Filename)
{
    FArchive *File = CreateFileReader(Filename, 0, GNull);
    if (!File)
        return -1;
    INT Result = File->TotalSize();
    delete File;
    return Result;
}

// FFileManagerGeneric::Move: copies a file and deletes the old one.
// The name is that of the same function in Versus.
UBOOL FFileManagerGeneric::Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly,
                                UBOOL Attributes)
{
    if (!Copy(Dest, Src, Replace, EvenIfReadOnly, Attributes, 0, 0))
        return 0;
    Delete(Src, 1, 1);
    return 1;
}

// FFileManagerGeneric::MakeDirectory: makes each directory of a path that does not exist.
// The name is that of the same function in Versus.
UBOOL FFileManagerGeneric::MakeDirectory(const TCHAR *Path, UBOOL Tree)
{
    INT CreateCount = 0;
    INT SlashCount = 0;
    TCHAR Full[256] = L"";
    TCHAR *Ptr = Full;
    for (;; *Ptr++ = *Path++) {
        if (*Path == '\\' || *Path == 0) {
            if (SlashCount++ > 0 && !IsDrive(Full)) {
                *Ptr = 0;
                if (!MakeDirectory(Full, 0))
                    return 0;
                CreateCount++;
            }
            if (*Path == 0)
                break;
        }
    }
    return CreateCount != 0;
}

// FFileManagerGeneric::IsDrive: whether a path names a drive, a network share or a root.
// The name is that of the same function in Versus.
UBOOL FFileManagerGeneric::IsDrive(const TCHAR *Path)
{
    if (appStricmp(Path, L"") == 0)
        return 1;
    else if (appToUpper(Path[0]) != appToLower(Path[0]) && Path[1] == ':' && Path[2] == 0)
        return 1;
    else if (appStricmp(Path, L"\\") == 0)
        return 1;
    else if (appStricmp(Path, L"\\\\") == 0)
        return 1;
    else if (Path[0] == '\\' && Path[1] == '\\' && !appStrchr(Path + 2, '\\'))
        return 1;
    else if (Path[0] == '\\' && Path[1] == '\\' && appStrchr(Path + 2, '\\')
             && !appStrchr(appStrchr(Path + 2, '\\') + 1, '\\'))
        return 1;
    else
        return 0;
}
