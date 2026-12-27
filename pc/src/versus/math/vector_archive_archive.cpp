// vector_archive_archive.cpp -- operator<<
//
// FVector / box helpers (Unreal Engine 2 UnMath.h style).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "core_math.h"
#include "../object/object.h"
#include "../core/containers.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

template<class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

#pragma auto_inline(off)

// FBox::operator+=
FBox &FBox::operator+=(const FVector &Other)
{
    if (IsValid())
    {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    }
    else
    {
        Max = Other;
        Min = Max;
    }
    return *this;
}

#pragma auto_inline(on)

// TMap<UObject*,INT>::TMap() with TMapBase's ctor inlined.

#define AR_INDEX(intref) (*(FCompactIndex *)&(intref))

// operator<<
FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.ArIsLoading && !Ar.ArIsSaving)
    {
        Ar.Serialize(&I.Value, sizeof(I.Value));
        return Ar;
    }
    INT Original = I.Value;
    DWORD V = Original < 0 ? -Original : Original;
    unsigned char B0 = (unsigned char)(((Original >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40)));
    I.Value = 0;
    Ar.Serialize(&B0, 1);
    if (B0 & 0x40)
    {
        V >>= 6;
        unsigned char B1 = (unsigned char)((V < 0x80) ? V : ((V & 0x7f) + 0x80));
        Ar.Serialize(&B1, 1);
        I.Value = B1 & 0x7f;
    }
    if (B0 & 0x80)
        I.Value = -I.Value;
    return Ar;
}

// Element: a 12-byte array type whose constructor (FArray::FArray) this unit calls rather than
// inlines.
class FUnnamedArray_4f6c0 : public FArray
{
public:
    FUnnamedArray_4f6c0();
    ~FUnnamedArray_4f6c0();
};
class FArrayEx : public FArray
{
public:
    INT Add(INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    friend FArchive &operator<<(FArchive &Ar, FUnnamedArray_4f6c0 &A);
};

#pragma auto_inline(off)
FArchive &operator<<(FArchive &Ar, FUnnamedArray_4f6c0 &InA)
{
    FArrayEx &A = (FArrayEx &)InA;
    Ar.CountBytes(A.ArrayNum, A.ArrayMax);
    if (Ar.IsLoading())
    {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(1, NewNum);
        A.ArrayNum = NewNum;
        Ar.Serialize(A.Data, NewNum);
    }
    else
    {
        Ar << AR_INDEX(A.ArrayNum);
        Ar.Serialize(A.Data, A.ArrayNum);
    }
    return Ar;
}
#pragma auto_inline(on)

class TWordArray : public FArray
{
public:
    FUnnamedArray_4f6c0 &operator()(INT i) { return ((FUnnamedArray_4f6c0 *)Data)[i]; }
    INT AddSlots(INT Count) { return ((FArrayEx *)this)->Add(Count, sizeof(FUnnamedArray_4f6c0)); }
    void CountBytes(FArchive &Ar) { Ar.CountBytes(ArrayNum * sizeof(FUnnamedArray_4f6c0), ArrayMax * sizeof(FUnnamedArray_4f6c0)); }
    void Empty(INT Slack);
    // Inline helper; its explicit destructor call makes the compiler emit the
    // scalar deleting destructor here, outside the auto_inline(off) region.
    void Remove(INT Index, INT Count)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~FUnnamedArray_4f6c0();
    }
    friend FArchive &operator<<(FArchive &Ar, TWordArray &A);
};
#pragma auto_inline(off)
// TWordArray::Empty
void TWordArray::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FUnnamedArray_4f6c0();
    ((FArrayEx *)this)->Empty(sizeof(FUnnamedArray_4f6c0), Slack);
}
#pragma auto_inline(on)
inline void *operator new(unsigned int, TWordArray &Array)
{
    INT Index = Array.AddSlots(1);
    return &Array(Index);
}

#pragma auto_inline(off)
FArchive &operator<<(FArchive &Ar, TWordArray &A)
{
    A.CountBytes(Ar);
    if (Ar.IsLoading())
    {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        A.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new(A) FUnnamedArray_4f6c0;
    }
    else
    {
        Ar << AR_INDEX(A.ArrayNum);
        for (INT i = 0; i < A.ArrayNum; i++)
            Ar << A(i);
    }
    return Ar;
}
#pragma auto_inline(on)

// Scaffolding for the link, not part of the units.
void Escape(void *);
typedef FArchive &(*SerializeArrayFn)(FArchive &, TWordArray &);
FArchive *Driver_4f6c0(FArchive *Ar, TWordArray *A) { Escape((void *)(SerializeArrayFn)operator<<); return &(*Ar << *A); }
void Driver_4f820(FBox *B, const FVector *V) { *B += *V; }
