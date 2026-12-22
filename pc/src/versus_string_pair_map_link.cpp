// versus_string_pair_map_link.cpp -- the string map's rehash and its pairs' destructor, as context
//
// The bodies follow the units at 0x14850 and 0x14e00. Never a unit of its own; noinline stands for
// the callers this link does not have.

#include "versus_string_pair_map.h"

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
