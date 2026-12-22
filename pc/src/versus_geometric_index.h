// versus_geometric_index.h -- a level's geometric elements with their search tree
//
// The level owns one index. Its elements, the tree over them and the list the tree's leaves share
// are saved with the level. The class and member names are invented. Offsets come from the retail
// code at 0x17a7f0-0x17c040.
#ifndef VERSUS_GEOMETRIC_INDEX_H
#define VERSUS_GEOMETRIC_INDEX_H

#include "versus_geometric_tree.h"

struct FCompactIndex {
    INT Value;
};
FArchive &operator<<(FArchive &Ar, FCompactIndex &Index);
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

// Retail keeps one copy of the destructor for every array of pointers and calls it from all over
// the engine. noinline stands for the callers this link does not have.
template<> __declspec(noinline) inline TArray<FGeometricElement *>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FGeometricElement *));
}

// An entry of the list the leaves share. It is saved as the element's place in the index.
struct FGeometricListEntry {
    FGeometricElement *Element;
};
FArchive &operator<<(FArchive &Ar, FGeometricListEntry &Entry);
template<> __declspec(noinline) inline TArray<FGeometricListEntry>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FGeometricListEntry));
}

inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

// The elements a search has found, in address order.
struct FGeometricResults {
    FGeometricElement **First;
    FGeometricElement **Last;
    FGeometricElement **End;
};

class FGeometricCanvas;

class FGeometricIndex {
public:
    BYTE *KindMask;
    TArray<FGeometricElement *> Elements;
    INT Version;
    FGeometricNode *Root;
    TArray<FGeometricListEntry> List;
    FVector Min;
    FVector Max;
    FGeometricResults Found;
    TArray<FGeometricElement *> AllElements;

    // An element is saved as its place in the index, or -1 for none.
    FGeometricElement *LoadElement(FArchive &Ar)
    {
        INT Index;
        Ar << Index;
        if (Index == -1)
            return 0;
        return Elements(Index);
    }
    void SaveElement(FArchive &Ar, FGeometricElement *Element);

    // A pointer into the shared list is saved as its place there.
    FGeometricElement **LoadPlace(FArchive &Ar)
    {
        INT Index;
        Ar << Index;
        return &List(Index).Element;
    }
    void SavePlace(FArchive &Ar, FGeometricElement **Place)
    {
        INT Index = Place - &List(0).Element;
        Ar << Index;
    }

    FGeometricIndex();
    ~FGeometricIndex();
    void DeleteTree()
    {
        delete Root;
        Root = 0;
    }
    // Every element knows its place, counted from one.
    void NumberElements()
    {
        for (INT i = 0; i < Elements.Num(); i++)
            Elements(i)->unk_4 = i + 1;
    }
    void RemoveDuplicates();
    void Empty();
    void Build();
    void SelectForPlatform(INT Platform);
    void RestoreAll();
    void LoadOldVersion(FArchive &Ar);
    void Collect(const FVector &BoxMin, const FVector &BoxMax, TArray<FGeometricElement *> &Out);
    void AddFound(FGeometricElement **First, FGeometricElement **Last);
    void Draw(FGeometricCanvas *Canvas, UBOOL bTree, UBOOL bElements);
    friend FArchive &operator<<(FArchive &Ar, FGeometricIndex &Index);
};

// The index that is being loaded or saved.
extern FGeometricIndex *GSerializedGeometry;

#endif // VERSUS_GEOMETRIC_INDEX_H
