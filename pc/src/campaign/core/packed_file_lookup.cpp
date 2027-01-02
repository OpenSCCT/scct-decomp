// packed_file_lookup.cpp -- finding a file among those that are packed behind another one. All names here are invented.
#include "app_text.h"
#include "module_package.h"

FString NormalizePackedName(const TCHAR *Name);             // 0x3d0120
UBOOL MatchPackedName(const TCHAR *Pattern, const TCHAR *Name);     // 0x3d0080

// FAKEMATCH: the original hands the name on through something that makes a temporary inside of a conditional expression,
// probably a macro for the two character sets. Retail keeps the zero of the temporary's flag and nothing else of it.
struct FPassedName {
    FPassedName(const TCHAR *InName) : Name(InName) {}
    ~FPassedName() {}
    const TCHAR *Get() const { return Name; }

    const TCHAR *Name;
};
#define PASS_NAME(Name) (1 ? FPassedName(Name).Get() : 0)

// FFileManagerPacked::CreateFileReader (0x3cfde0): opens a packed file, or one of the next manager
FArchive *FFileManagerPacked::CreateFileReader(const TCHAR *Name, DWORD Flags, FOutputDevice *Error)
{
    FPackedFile *File = FindPackedFile(PASS_NAME(Name));
    if (File)
        return new(L"new") FArchivePackedReader(this, File->Offset, File->Size);
    return Next->CreateFileReader(Name, Flags, Error);
}

// FFileManagerPacked::FindPackedFile (0x3cff60): the entry of a packed file, or 0
FPackedFile *FFileManagerPacked::FindPackedFile(const TCHAR *Name)
{
    FString PackedName = NormalizePackedName(PASS_NAME(Name));
    for (INT i = 0; i < Table.Files.Num(); i++)
        if (MatchPackedName(*PackedName, *Table.Files(i).Filename))
            return &Table.Files(i);
    return 0;
}
