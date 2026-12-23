// index.h -- a level's geometric elements with their search tree
//
// The level owns one index. Its elements, the tree over them and the list the tree's leaves share
// are saved with the level. The class and member names are invented. Offsets come from the retail
// code at 0x17a7f0-0x17c040.
#ifndef VERSUS_GEOMETRIC_INDEX_H
#define VERSUS_GEOMETRIC_INDEX_H

#include "tree.h"
#include "../core/archive.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_clear.h"
#include "../core/array_empty_all.h"
#include "../core/array_add_item.h"
#include "../core/array_add_unique.h"
#include "../core/array_count.h"

FArchive &operator<<(FArchive &Ar, FGeometricElement *&Element);

void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

template<class T> inline FArchive &operator<<(FArchive &Ar, TArray<T> &Array)
{
    Array.CountBytes(Ar);
    if (Ar.ArIsLoading) {
        FCompactIndex Count;
        Ar << Count;
        Array.Empty(Count.Value);
        for (INT i = 0; i < Count.Value; i++)
            Ar << Array(Array.Add());
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

#include "level_index.h"

// Retail keeps one copy of the destructor for every array of pointers and calls it from all over
// the engine. noinline stands for the callers this link does not have.
template<> __declspec(noinline) inline TArray<FGeometricElement *>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FGeometricElement *));
}

FArchive &operator<<(FArchive &Ar, FGeometricListEntry &Entry);
template<> __declspec(noinline) inline TArray<FGeometricListEntry>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FGeometricListEntry));
}

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

inline FGeometricElement *FGeometricIndex::LoadElement(FArchive &Ar)
{
    INT Index;
    Ar << Index;
    if (Index == -1)
        return 0;
    return Elements(Index);
}

inline FGeometricElement **FGeometricIndex::LoadPlace(FArchive &Ar)
{
    INT Index;
    Ar << Index;
    return &List(Index).Element;
}

inline void FGeometricIndex::SavePlace(FArchive &Ar, FGeometricElement **Place)
{
    INT Index = Place - &List(0).Element;
    Ar << Index;
}

inline void FGeometricIndex::DeleteTree()
{
    delete Root;
    Root = 0;
}

inline void FGeometricIndex::NumberElements()
{
    for (INT i = 0; i < Elements.Num(); i++)
        Elements(i)->unk_4 = i + 1;
}

// The index that is being loaded or saved.
extern FGeometricIndex *GSerializedGeometry;

#endif // VERSUS_GEOMETRIC_INDEX_H
