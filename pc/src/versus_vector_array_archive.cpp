// versus_vector_array_archive.cpp -- serializers of arrays of vectors, transforms and
// texture coordinates
//
// The element types are not identified; each is described by what its serializer reads.
#include "versus_object_construction.h"

struct FCompactIndex { INT Value; };

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD InNum, DWORD InMax);
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);

    INT Ver() const { return ArVer; }
    UBOOL IsLoading() const { return ArIsLoading; }

    INT ArVer;
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;
    UBOOL ArIsSaving;
};

FArchive &operator<<(FArchive &Ar, FCompactIndex &I);       // RVA 0x1ea40
inline FArchive &operator<<(FArchive &Ar, INT &I)
{
    Ar.Serialize(&I, 4);
    return Ar;
}
inline FArchive &operator<<(FArchive &Ar, FLOAT &F)
{
    Ar.Serialize(&F, 4);
    return Ar;
}
inline FArchive &operator<<(FArchive &Ar, FVector &V)
{
    return Ar << V.X << V.Y << V.Z;
}

template<class T> class TArchiveArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);                    // RVA 0x44e0
    void Empty(INT ElementSize, INT Slack);                 // RVA 0x4550
    INT AddItem(const T &Item);
    void CountBytes(FArchive &Ar)
    {
        Ar.CountBytes(ArrayNum * sizeof(T), ArrayMax * sizeof(T));
    }
};

template<class T> inline void *operator new(unsigned int, TArchiveArray<T> &Array)
{
    INT Index = Array.Add(1, sizeof(T));
    return &Array(Index);
}

template<class T> FArchive &operator<<(FArchive &Ar, TArchiveArray<T> &Array)
{
    Array.CountBytes(Ar);
    if (Ar.IsLoading()) {
        FCompactIndex Count;
        Ar << Count;
        Array.Empty(sizeof(T), Count.Value);
        for (INT i = 0; i < Count.Value; i++)
            Ar << *new (Array) T;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}

// TArchiveArray::AddItem
template<class T> INT TArchiveArray<T>::AddItem(const T &Item)
{
    INT Index = Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}

// A texture coordinate pair.
struct FCoordinatePair {
    FLOAT U;
    FLOAT V;
    friend FArchive &operator<<(FArchive &Ar, FCoordinatePair &C) { return Ar << C.U << C.V; }
};

// A vector with an object it belongs to.
struct FObjectVector {
    UObject *Object;
    FLOAT X;
    FLOAT Y;
    FLOAT Z;
    friend FArchive &operator<<(FArchive &Ar, FObjectVector &V)
    {
        return Ar << V.Object << V.X << V.Y << V.Z;
    }
};

// Two vectors; the first component of each has a default. Its serializer is at RVA 0x860d0.
struct FUnnamedPair_860d0 {
    FUnnamedPair_860d0()
    {
        A.X = 1.f;
        B.X = 0.f;
    }
    FVector A;
    FVector B;
};
FArchive &operator<<(FArchive &Ar, FUnnamedPair_860d0 &P);

// A vertex with a second vector and four more numbers.
struct FStreamVertex {
    FVector Position;
    FVector Normal;
    FLOAT unk_18;
    FLOAT unk_1c;
    FLOAT unk_20;
    FLOAT unk_24;
};

// operator<<(FArchive &, FStreamVertex &)
FArchive &operator<<(FArchive &Ar, FStreamVertex &V)
{
    Ar << V.Position.X << V.Position.Y << V.Position.Z;
    Ar << V.Normal;
    Ar << V.unk_18 << V.unk_1c << V.unk_20 << V.unk_24;
    return Ar;
}

struct FElement_1c { BYTE unk_0[0x1c]; };

template FArchive &operator<<(FArchive &Ar, TArchiveArray<FCoordinatePair> &Array);
template FArchive &operator<<(FArchive &Ar, TArchiveArray<FObjectVector> &Array);
template FArchive &operator<<(FArchive &Ar, TArchiveArray<FUnnamedPair_860d0> &Array);

// Scaffolding for the link, not part of the unit.
FArchive &Driver_VectorArrays(FArchive &Ar, char *Object, const FElement_1c &Item)
{
    FArchive &Result = Ar << *(TArchiveArray<FCoordinatePair> *)Object
                          << *(TArchiveArray<FObjectVector> *)(Object + 0x20)
                          << *(TArchiveArray<FUnnamedPair_860d0> *)(Object + 0x40);
    ((TArchiveArray<FElement_1c> *)(Object + 0x60))->AddItem(Item);
    for (INT i = 0; i < 4; i++)
        Result << ((FStreamVertex *)(Object + 0x80))[i];
    return Result;
}
