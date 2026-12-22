// versus_name_from_text_link.cpp -- FName's constructor from text, linked in as context
//
// Never a unit of its own: the body follows the unit versus-vd-1ff70, so that the link gives it
// the convention it has in retail (this in EBX, the text in EAX).
#include "versus_player_profile_keyboard.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

struct FHashedNameEntry {
    INT               Index;
    DWORD             Flags;
    FHashedNameEntry *HashNext;
    TCHAR             Name[64];
};

extern FHashedNameEntry *FName_NameHash[4096];
extern TArray<INT> FName_Available;
DWORD appStrihash(const TCHAR *Text);

// The value of FindType that has the name flagged, and that flag. The names are invented.
enum { FINDNAME_2 = 2 };
enum { NAMEFLAG_4000000 = 0x04000000 };

FHashedNameEntry *AllocateNameEntry(const TCHAR *Name, DWORD Index, DWORD Flags,
                                    FHashedNameEntry *HashNext)
{
    FHashedNameEntry *Entry = (FHashedNameEntry *)GMalloc->Malloc(
        sizeof(FHashedNameEntry) - (64 - wcslen(Name) - 1) * sizeof(TCHAR), L"FNameEntry");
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
    for (FHashedNameEntry *Hash = FName_NameHash[iHash]; Hash; Hash = Hash->HashNext) {
        if (_wcsicmp(Name, Hash->Name) == 0) {
            Index = Hash->Index;
            if (FindType == FINDNAME_2)
                FName_Names(Index)->Flags |= NAMEFLAG_4000000;
            return;
        }
    }
    if (FindType == FNAME_Find) {
        Index = 0;
        return;
    }
    if (FName_Available.Num()) {
        Index = FName_Available(FName_Available.Num() - 1);
        FName_Available.FArray::Remove(FName_Available.Num() - 1, 1, sizeof(INT));
    } else {
        Index = FName_Names.Add(1, sizeof(FNameEntry *));
    }
    FName_NameHash[iHash] = AllocateNameEntry(Name, Index, 0, FName_NameHash[iHash]);
    FName_Names(Index) = (FNameEntry *)FName_NameHash[iHash];
    if (FindType == FINDNAME_2)
        FName_Names(Index)->Flags |= NAMEFLAG_4000000;
}
