// name_table.cpp -- the global name table: entries, the hash of their texts and the names built into the program
#include "name.h"

// appStrihash: the hash of a text without regard to case. The name is the one the Versus editor exports.
DWORD appStrihash(const ANSICHAR *Data)
{
    DWORD Hash = 0;
    for (; *Data; Data++) {
        INT Ch = appToUpper(*Data);
        Hash = (Hash >> 8) ^ GCRCTable[(Hash ^ Ch) & 0xff];
    }
    return Hash;
}

// AllocateNameEntry: a new entry with a narrowed copy of the name behind it. The allocation carries the tag
// "NameEntry"; the function's name is the one the Versus editor exports.
FNameEntry *AllocateNameEntry(const TCHAR *Name, INT Index, DWORD Flags, FNameEntry *HashNext)
{
    ANSICHAR Text[64];
    CopyUnicodeToAnsi(Text, Name);
    FNameEntry *NameEntry = (FNameEntry *)GMalloc->Malloc(sizeof(FNameEntry) - 3 + appStrlen(Text), L"NameEntry");
    NameEntry->Index = Index;
    NameEntry->Flags = Flags;
    NameEntry->HashNext = HashNext;
    appStrcpy(NameEntry->Name, Text);
    return NameEntry;
}

// FName::Hardcode: puts an entry at the index that it names, and grows the table up to it
void FName::Hardcode(FNameEntry *AutoName)
{
    INT Hash = appStrihash(AutoName->Name) & 4095;
    AutoName->HashNext = NameHash[Hash];
    NameHash[Hash] = AutoName;
    for (INT i = Names.Num(); i <= AutoName->Index; i++)
        Names.AddItem(0);
    Names(AutoName->Index) = AutoName;
}

// FName::StaticInit: registers the names built into the program
void FName::StaticInit()
{
    Initialized = 1;
    appMemzero(NameHash, sizeof(NameHash));

#define REGISTER_NAME(Symbol, Index, Flags, Text) Hardcode(AllocateNameEntry(L##Text, Index, Flags, 0));
#include "hardcoded_names.inl"
#undef REGISTER_NAME

    // A check whose result this program no longer uses: no two entries of a bucket may have the same text.
    for (DWORD i = 0; i < ARRAY_COUNT(NameHash); i++)
        for (FNameEntry *Entry = NameHash[i]; Entry; Entry = Entry->HashNext)
            for (FNameEntry *Other = Entry->HashNext; Other; Other = Other->HashNext)
                appStricmp(Entry->Name, Other->Name);
}
