// level_index.cpp -- a level's geometric index
//
// Creating and destroying the index, loading and saving it with the level, choosing the elements
// of one platform, and gathering what a box touches.

#include "../math/core_math.h"

#include "index.h"
#include "../core/array_remove.h"

extern "C" __declspec(dllimport) void __cdecl qsort(void *Base, unsigned int Count,
    unsigned int Width, int (__cdecl *Compare)(const void *, const void *));

int __cdecl CompareInts(const void *A, const void *B);

// FArray::Add for one element. The original has its growth in line in every function of this file.
inline INT AddOne(FArray &Array, INT ElementSize)
{
    INT Index = Array.ArrayNum;
    if (++Array.ArrayNum > Array.ArrayMax) {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 32;
        if (!Array.Data)
            Array.Data = GMalloc->Malloc(Array.ArrayMax * ElementSize, L"FArray::Add");
        else
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}
template<> inline INT TArray<FGeometricElement *>::AddItem(FGeometricElement *const &Item)
{
    INT Index = AddOne(*this, sizeof(FGeometricElement *));
    (*this)(Index) = Item;
    return Index;
}
template<> inline INT TArray<INT>::AddItem(const INT &Item)
{
    INT Index = AddOne(*this, sizeof(INT));
    (*this)(Index) = Item;
    return Index;
}

struct FPlatformInfo {
    unsigned char unk_0[0x80];
    INT Platform;
};
extern FPlatformInfo *GPlatformInfo;

// FGeometricIndex::FGeometricIndex
FGeometricIndex::FGeometricIndex()
{
    Version = 4;
    Root = 0;
    Min.X = 0;
    Min.Y = 0;
    Min.Z = 0;
    Max.X = 0;
    Max.Y = 0;
    Max.Z = 0;
    Found.First = (FGeometricElement **)GMalloc->Malloc(sizeof(FGeometricElement *), L"geo");
    Found.Last = Found.First;
    Found.End = Found.First + 1;
}

// FGeometricIndex::~FGeometricIndex
FGeometricIndex::~FGeometricIndex()
{
    delete Root;
    for (INT i = 0; i < Elements.Num(); i++)
        delete Elements(i);
    GMalloc->Free(Found.First);
}

// FGeometricIndex::RemoveDuplicates
void FGeometricIndex::RemoveDuplicates()
{
    TArray<INT> Duplicates;
    for (INT i = 0; i < Elements.Num() - 1; i++)
        for (INT j = i + 1; j < Elements.Num(); j++)
            if (Elements(i)->IsSame(Elements(j)))
                Duplicates.AddUniqueItem(j);
    if (Duplicates.Num() > 0) {
        qsort(Duplicates.Data, Duplicates.Num(), sizeof(INT), CompareInts);
        for (INT i = Duplicates.Num() - 1; i >= 0; i--) {
            delete Elements(Duplicates(i));
            Elements.Remove(Duplicates(i));
        }
    }
}

// FGeometricIndex::Empty
void FGeometricIndex::Empty()
{
    DeleteTree();
    List.Empty();
    RemoveDuplicates();
    for (INT i = 0; i < Elements.Num(); i++)
        delete Elements(i);
    Elements.Empty();
}

// FGeometricIndex::SelectForPlatform
// Keeps every element aside and leaves the index those that the platform uses.
void FGeometricIndex::SelectForPlatform(INT Platform)
{
    INT i;
    RemoveDuplicates();
    AllElements.Empty();
    for (i = 0; i < Elements.Num(); i++)
        AllElements.AddItem(Elements(i));
    Elements.Empty();
    for (i = 0; i < AllElements.Num(); i++) {
        FGeometricElement *Element = AllElements(i);
        switch (Element->unk_c) {
        case 0:
            Elements.AddItem(Element);
            break;
        case 1:
            if (GPlatformInfo->Platform == 1)
                Elements.AddItem(Element);
            break;
        case 2:
            if (GPlatformInfo->Platform == 2 || GPlatformInfo->Platform == 3)
                Elements.AddItem(Element);
            break;
        }
    }
    DeleteTree();
}

// FGeometricIndex::RestoreAll
void FGeometricIndex::RestoreAll()
{
    Elements.Empty();
    for (INT i = 0; i < AllElements.Num(); i++)
        Elements.AddItem(AllElements(i));
    AllElements.Empty();
    DeleteTree();
}

// Reads or writes the index of a level.
FArchive &operator<<(FArchive &Ar, FGeometricIndex &Index)
{
    GSerializedGeometry = &Index;
    if (Ar.ArIsLoading)
        Index.Empty();
    else {
        if (Index.Version < 4) {
            Index.Version = 4;
            Index.DeleteTree();
        }
        if (Ar.ArIsSaving)
            Index.SelectForPlatform(GPlatformInfo->Platform);
        if (!Index.Root)
            Index.Build();
    }
    Ar << Index.Version;
    Ar << Index.Min;
    Ar << Index.Max;
    if (Index.Version < 4 && Ar.ArIsLoading) {
        Index.LoadOldVersion(Ar);
        Index.Build();
    } else {
        Ar << Index.Elements;
        Ar << Index.List;
        Ar << Index.Root;
    }
    if (Index.Root)
        Index.Root->Sort();
    Index.NumberElements();
    GSerializedGeometry = 0;
    if (Ar.ArIsSaving)
        Index.RestoreAll();
    return Ar;
}

// A count of an old index that nothing uses any more: a byte that says whether it is there.
static inline void SkipCount(FArchive &Ar)
{
    BYTE bPresent = 0;
    INT Value = 0;
    Ar << bPresent;
    if (bPresent)
        Ar << Value;
}

// FGeometricIndex::LoadOldVersion
// Before version 4 the elements were saved by kind, followed by a tree that is not used.
void FGeometricIndex::LoadOldVersion(FArchive &Ar)
{
    INT NumPoles, NumFences, NumHohs, NumLedges, NumLadders, Unused, NumPipes, NumZls;
    INT NumX, NumY, NumZ, NumLeaves, NumEntries;
    INT i;

    Ar << NumPoles;
    Ar << NumFences;
    Ar << NumHohs;
    Ar << NumLedges;
    Ar << NumLadders;
    Ar << Unused;
    Ar << NumPipes;
    Ar << NumZls;
    Ar << NumX;
    Ar << NumY;
    Ar << NumZ;
    Ar << NumLeaves;
    Ar << NumEntries;
    FLOAT Split;
    FVector Start, End, Side;
    for (i = 0; i < NumPoles; i++) {
        Ar << Start << End;
        Elements.AddItem(new FPoleElement(Start, End));
    }
    for (i = 0; i < NumFences; i++) {
        Ar << Start << End;
        Elements.AddItem(new FFenceElement(Start, End));
    }
    for (i = 0; i < NumHohs; i++) {
        Ar << Start << End;
        Elements.AddItem(new FHandOverHandElement(Start, End));
    }
    for (i = 0; i < NumLedges; i++) {
        Ar << Start << End;
        Elements.AddItem(new FLedgeElement(Start, End));
    }
    for (i = 0; i < NumLadders; i++) {
        Ar << Start << End << Side;
        Elements.AddItem(new FLadderElement(Start, End, Side));
    }
    for (i = 0; i < NumPipes; i++) {
        Ar << Start << End << Side;
        Elements.AddItem(new FPipeElement(Start, End, Side));
    }
    for (i = 0; i < NumZls; i++) {
        Ar << Start << End;
        Elements.AddItem(new FZipLineElement(Start, End));
    }
    SkipCount(Ar);
    for (i = 0; i < NumX + NumY + NumZ; i++) {
        Ar << Split;
        SkipCount(Ar);
        SkipCount(Ar);
    }
    for (i = 0; i < NumLeaves; i++) {
        INT Value = 0;
        Ar << Value;
    }
    for (i = 0; i < NumEntries; i++) {
        INT First = 0;
        INT Second = 0;
        Ar << First;
        Ar << Second;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_GeometricIndex(FArchive &Ar, FGeometricIndex *Indices)
{
    Ar << Indices[0];
    Ar << Indices[1];
    Escape(new FGeometricIndex);
    delete Indices;
    Escape((void *)&GMath_Zero);
    Escape(&GMalloc);
    Escape(&GPlatformInfo);
}
