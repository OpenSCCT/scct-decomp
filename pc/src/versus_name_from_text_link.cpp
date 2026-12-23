// versus_name_from_text_link.cpp -- FName's constructor from text, linked in as context
//
// Never a unit of its own: the body follows the unit versus-vd-1ff70, so that the link gives it
// the convention it has in retail (this in EBX, the text in EAX).
#include "versus_player_profile_keyboard.h"
#include "versus_malloc.h"
#include "versus_core_name_table.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

DWORD appStrihash(const TCHAR *Text);

// The flag that FNAME_Intrinsic gives a name. The name is invented.
enum { NAMEFLAG_4000000 = 0x04000000 };

FNameEntry *AllocateNameEntry(const TCHAR *Name, DWORD Index, DWORD Flags,
                              FNameEntry *HashNext)
{
    FNameEntry *Entry = (FNameEntry *)GMalloc->Malloc(
        sizeof(FNameEntry) - (64 - wcslen(Name) - 1) * sizeof(TCHAR), L"FNameEntry");
    Entry->Index = Index;
    Entry->Flags = Flags;
    Entry->HashNext = HashNext;
    wcscpy(Entry->Name, Name);
    return Entry;
}

// FAKEMATCH: the original is FName's own constructor (0x1ff70); the class around it is invented.
FNameFromText::FNameFromText(const TCHAR *Name, EFindName FindType)
{
    if (!Name[0]) {
        Index = 0;
        return;
    }
    INT iHash = appStrihash(Name) & 4095;
    for (FNameEntry *Hash = FName::NameHash[iHash]; Hash; Hash = Hash->HashNext) {
        if (_wcsicmp(Name, Hash->Name) == 0) {
            Index = Hash->Index;
            if (FindType == FNAME_Intrinsic)
                FName::Names(Index)->Flags |= NAMEFLAG_4000000;
            return;
        }
    }
    if (FindType == FNAME_Find) {
        Index = 0;
        return;
    }
    if (FName::Available.Num()) {
        Index = FName::Available(FName::Available.Num() - 1);
        FName::Available.FArray::Remove(FName::Available.Num() - 1, 1, sizeof(INT));
    } else {
        Index = FName::Names.Add(1, sizeof(FNameEntry *));
    }
    FName::NameHash[iHash] = AllocateNameEntry(Name, Index, 0, FName::NameHash[iHash]);
    FName::Names(Index) = FName::NameHash[iHash];
    if (FindType == FNAME_Intrinsic)
        FName::Names(Index)->Flags |= NAMEFLAG_4000000;
}
