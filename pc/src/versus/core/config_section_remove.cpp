// config_section_remove.cpp -- removes every entry of a configuration section with one key

#include "string_pair_map.h"

inline INT appStricmp(const TCHAR *A, const TCHAR *B)
{
    return _wcsicmp(A, B);
}

// TMultiMap<FString, FString>::Remove

INT TStringMap::Remove(const TCHAR *InKey)
{
    INT Count = 0;
    for (INT i = Pairs.Num() - 1; i >= 0; i--)
        if (appStricmp(*Pair(i).Key, InKey) == 0) {
            RemovePairs(i, 1);
            Count++;
        }
    if (Count)
        Relax();
    return Count;
}

// Scaffolding for the link, not part of the units.
void Driver_SectionRemove(TStringMap *Maps, const TCHAR *Key)
{
    Maps[0].Remove(Key);
    Maps[1].Remove(Key + 1);
}

// The bodies follow the units. Never a unit of its own; noinline stands for the callers this link
// does not have.

// The link reads the functions below as context. Other sources record them.

DWORD appStrihash(const TCHAR *Text);

// TPair<FString, FString>::~TPair
__declspec(noinline) TPairStringString::~TPairStringString()
{
}

// TMapBase<FString, FString>::Rehash
__declspec(noinline) void TStringMap::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPairStringString &Entry = Pair(i);
        INT iHash = appStrihash(*Entry.Key) & (HashCount - 1);
        Entry.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}
