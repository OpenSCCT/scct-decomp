// versus_geometric_index.h -- a level's geometric elements with their search tree
//
// The level owns one index. Its elements, the tree over them and the list the tree's leaves share
// are saved with the level. The class and member names are invented. Offsets come from the retail
// code at 0x17a7f0-0x17c040.
#ifndef VERSUS_GEOMETRIC_INDEX_H
#define VERSUS_GEOMETRIC_INDEX_H

#include "versus_geometric_tree.h"
#include "versus_core_archive.h"

FArchive &operator<<(FArchive &Ar, FGeometricElement *&Element);

void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);
    void CountBytes(FArchive &Ar, INT ElementSize)
    {
        Ar.CountBytes(ArrayNum * ElementSize, ArrayMax * ElementSize);
    }
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Add() { return FArray::Add(1, sizeof(T)); }
    void Empty(INT Slack)
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        FArray::Empty(sizeof(T), Slack);
    }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Remove(INT Index) { FArray::Remove(Index, 1, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = ArrayNum;
        if (++ArrayNum > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
        }
        (*this)(Index) = Item;
        return Index;
    }
    // The same through FArray::Add.
    INT AddCopy(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    INT AddUniqueItem(const T &Item)
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return Index;
        return AddItem(Item);
    }
    friend FArchive &operator<<(FArchive &Ar, TArray &Array)
    {
        Array.CountBytes(Ar, sizeof(T));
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
};

#include "versus_geometric_level_index.h"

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
