// name_entry_archive.cpp -- storing the entries of the name table
#include "name.h"
#include "../core/app_text.h"
#include "../core/archive.h"
#include "../core/containers.h"

#define VER_ShortNames 85               // the first package version that stores a name without its closing zero

// operator<< (0x3d4520): an entry of the name table in a package, its text and then its flags
FArchive &operator<<(FArchive &Ar, FNameEntry &Entry)
{
    if (Ar.GetPackageVer() < VER_ShortNames) {
        if (Ar.IsLoading()) {
            FString Text;
            Ar << Text;
            CopyUnicodeToAnsi(Entry.Name, *Text);
        }
    } else {
        BYTE Length = appStrlen(Entry.Name);
        Ar.Serialize(&Length, 1);
        Ar.Serialize(Entry.Name, Length + 1);
    }
    Ar.Serialize(&Entry.Flags, 4);
    return Ar;
}

// SumNameLengths (0x3d4290): goes over the texts of all entries. What the sum was for is not known, the program
// throws it away. The name is invented.
void SumNameLengths()
{
    INT Sum = 0;
    for (DWORD i = 0; i < ARRAY_COUNT(FName::NameHash); i++)
        for (FNameEntry *Entry = FName::NameHash[i]; Entry; Entry = Entry->HashNext)
            Sum += appStrlen(Entry->Name);
}
