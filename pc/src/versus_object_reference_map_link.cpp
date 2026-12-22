// versus_object_reference_map_link.cpp -- the reference map's lookups, linked in as context
//
// The bodies follow the units versus-vd-1f550, object-map-set, versus-vd-1f940 and
// object-value-map-rehash. Never a unit of its own; noinline stands for the callers this link does
// not have.
#include "versus_object_archives.h"

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.Data) + Index * Size;
}

inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

// FReferenceMap::Rehash
__declspec(noinline) void FReferenceMap::Rehash()
{
    INT *NewHash = new (L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// FReferenceMap::Add
__declspec(noinline) FReferenceStep &FReferenceMap::Add(UObject *const &InKey,
    const FReferenceStep &InValue)
{
    TPair &Pair = *new (Pairs) TPair(InKey, InValue);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// FReferenceMap::Find
__declspec(noinline) FReferenceStep *FReferenceMap::Find(UObject *const &InKey)
{
    for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == InKey)
            return &Pairs(i).Value;
    return 0;
}

// FReferenceMap::Set
__declspec(noinline) FReferenceStep &FReferenceMap::Set(UObject *const &InKey,
    const FReferenceStep &InValue)
{
    for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1; ) {
        TPair &Pair = Pairs(i);
        if (Pair.Key == InKey) {
            Pair.Value = InValue;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return Add(InKey, InValue);
}
