// versus_geometric_build_node.h -- the working tree a geometric index is built through
//
// The builder splits a working tree of its own, then writes it out as the index's nodes. Every
// class and member name is invented. Offsets come from the retail code at 0x17d9c0-0x17f620.
#ifndef VERSUS_GEOMETRIC_BUILD_NODE_H
#define VERSUS_GEOMETRIC_BUILD_NODE_H

typedef int INT;
typedef int UBOOL;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef float FLOAT;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void __cdecl operator delete(void *Data) { GMalloc->Free(Data); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add() { return FArray::Add(1, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

// Walks an array from its first item to its last. The compiled code shows the object: the index
// and the array's address lie together in the frame. An item's address is worked out from the
// index on every pass.
template<class T> class TArrayIterator {
public:
    TArray<T> &Array;
    INT Index;

    TArrayIterator(TArray<T> &InArray) : Array(InArray), Index(0) {}
    void operator++() { Index++; }
    operator UBOOL() const { return Index < Array.Num(); }
    T &operator*() const { return Array(Index); }
    T *operator->() const { return &Array(Index); }
    UBOOL IsLast() const { return Index == Array.Num() - 1; }
    // The item after this one, or the first item after the last.
    T &GetNext() const { return Array(Index < Array.Num() - 1 ? Index + 1 : 0); }
};

// One geometric element of the level, as the builder uses it.
class FGeometricElement {
public:
    // Gives the bounds of the part of the element inside a box, if there is any.
    virtual UBOOL Clip(FVector &OutMin, FVector &OutMax, const FVector &Min,
        const FVector &Max) = 0;
    virtual void GetBounds(FVector &Min, FVector &Max) = 0;
};

struct FGeometricListEntry;
class FGeometricNode;
class FGeometricIndex;
class FGeometricBuilder;

// A working node: a box, the elements in it, and its two halves once split.
class FGeometricBuildNode {
public:
    FGeometricBuilder *Builder;
    FVector Min;
    FVector Max;
    TArray<FGeometricElement *> *Elements;
    FGeometricBuildNode *Children[2];
    FLOAT Split;
    INT Axis;

    FGeometricBuildNode(FGeometricBuilder *InBuilder, const FVector &InMin, const FVector &InMax)
    {
        Builder = InBuilder;
        Elements = 0;
        Children[0] = 0;
        Children[1] = 0;
        Min = InMin;
        Max = InMax;
    }
    ~FGeometricBuildNode()
    {
        delete Children[0];
        delete Children[1];
        delete Elements;
    }

    void Divide(INT Depth);
    INT Measure();
    FGeometricNode *CreateNode(TArray<FGeometricListEntry> &List);
};

// Where a split could go along one axis, and how many elements span it there.
struct FSplitPoint {
    FLOAT Position;
    INT Count;

    FSplitPoint(FLOAT InPosition, INT InCount) : Position(InPosition), Count(InCount) {}
};

// An array of pointers that can free what they point to.
template<class T> class TPointerArray : public TArray<T *> {
public:
    // FAKEMATCH: the original's way of keeping an exception frame out of the caller, which is not
    // known; throw() has the same effect.
    void DeleteAll() throw()
    {
        for (INT i = 0; i < Num(); i++)
            delete (*this)(i);
    }
};

// The places along one axis at which the number of elements changes.
class FAxisProfile {
public:
    FGeometricBuildNode *Node;
    INT Axis;
    TPointerArray<FSplitPoint> Points;

    FAxisProfile(FGeometricBuildNode *InNode, INT InAxis);
    ~FAxisProfile();

    UBOOL FindBest(FLOAT &Score, FLOAT &Position);
    UBOOL ThinsAtMin();
    UBOOL ThinsAtMax();
};

class FGeometricBuilder {
public:
    FGeometricIndex *Index;
    FGeometricBuildNode *Root;
    FVector Min;
    FVector Max;
    INT Depth;
    INT MaxLeafElements;
    FLOAT MinSize;
    FLOAT Margin;
    FLOAT SizeWeight;
    FLOAT MiddleWeight;
    FLOAT CountWeight;
    INT SkipAxis[3];
    INT ListBytes;
    INT LeafBytes;
    INT SplitBytes;
    INT TotalBytes;
    INT NumEntries;
    INT NumSquaredEntries;
    INT NumLeaves;
    INT NumSplits[3];
    INT MostElements;
    INT FewestElements;
    FLOAT Mean;
    FLOAT Deviation;

    FGeometricBuilder(FGeometricIndex *InIndex);
    ~FGeometricBuilder() { delete Root; }

    void Build(INT MaxBytes, INT MaxDepth, INT InMaxLeafElements, INT SkipX, INT SkipY, INT SkipZ,
        FLOAT Size, FLOAT SizeWeight, FLOAT MiddleWeight, FLOAT CountWeight);
};

#endif // VERSUS_GEOMETRIC_BUILD_NODE_H
