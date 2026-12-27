// box.cpp -- FBox: growing, transforming and storing a bounding box
//
// FVector / box helpers (Unreal Engine 2 UnMath.h style).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

#define SMALL_NUMBER (1.e-8f)

template<class T> inline T Square(const T A) { return A*A; }
template<class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// FVector::Normalize
UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= SMALL_NUMBER)
    {
        FLOAT Scale = 1.f / appSqrt(SquareSum);
        X *= Scale; Y *= Scale; Z *= Scale;
        return 1;
    }
    return 0;
}

#pragma auto_inline(off)
// FBox::CheckValid
UBOOL FBox::CheckValid() const
{
    return IsValid();
}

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

// FDistSquared
FLOAT FDistSquared(const FVector &V1, const FVector &V2)
{
    return Square(V2.X-V1.X) + Square(V2.Y-V1.Y) + Square(V2.Z-V1.Z);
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

// FBox::TransformBy
__declspec(noinline) FBox FBox::TransformBy(const FMatrix &M) const
{
    FBox NewBox(0);
    for (INT i = 0; i < 2; i++)
        for (INT j = 0; j < 2; j++)
            for (INT k = 0; k < 2; k++)
                NewBox += M.TransformFVector(
                    FVector(GetExtrema(i).X, GetExtrema(j).Y, GetExtrema(k).Z));
    return NewBox;
}

// FRotationMatrix::FRotationMatrix
__declspec(noinline) FRotationMatrix::FRotationMatrix(const FRotator &Rot)
{
    FLOAT SR, SP, SY, CR, CP, CY;
    GMath.SinCos(Rot.Yaw, &SY, &CY);
    GMath.SinCos(Rot.Pitch, &SP, &CP);
    GMath.SinCos(Rot.Roll, &SR, &CR);

    M[0][0] = CP * CY;
    M[0][1] = CP * SY;
    M[0][2] = SP;
    M[0][3] = 0.f;

    M[1][0] = SR * SP * CY - CR * SY;
    M[1][1] = SR * SP * SY + CR * CY;
    M[1][2] = -SR * CP;
    M[1][3] = 0.f;

    M[2][0] = -(CR * SP * CY + SR * SY);
    M[2][1] = CY * SR - CR * SP * SY;
    M[2][2] = CR * CP;
    M[2][3] = 0.f;

    M[3][0] = 0.f;
    M[3][1] = 0.f;
    M[3][2] = 0.f;
    M[3][3] = 1.f;
}

struct FScaleMatrix : public FMatrix
{
    FScaleMatrix(const FVector &Scale);
};

// FScaleMatrix::FScaleMatrix
__declspec(noinline) FScaleMatrix::FScaleMatrix(const FVector &Scale)
    : FMatrix(
        FPlane(Scale.X, 0.f, 0.f, 0.f),
        FPlane(0.f, Scale.Y, 0.f, 0.f),
        FPlane(0.f, 0.f, Scale.Z, 0.f),
        FPlane(0.f, 0.f, 0.f, 1.f))
{
}

// FTranslationMatrix::FTranslationMatrix
__declspec(noinline) FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(
        FPlane(1.f, 0.f, 0.f, 0.f),
        FPlane(0.f, 1.f, 0.f, 0.f),
        FPlane(0.f, 0.f, 1.f, 0.f),
        FPlane(Delta.X, Delta.Y, Delta.Z, 1.f))
{
}

// FBox::FBox
__declspec(noinline) FBox::FBox(const FVector &InMin, const FVector &InMax)
    : Min(InMin), Max(InMax)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    *this += InMin;
    *this += InMax;
}

// FBox::ExpandBy
__declspec(noinline) FBox FBox::ExpandBy(FLOAT W) const
{
    return FBox(Min - FVector(W, W, W), Max + FVector(W, W, W));
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
typedef FArchive &(*SerializeArrayFn)(FArchive &, TWordArray &);
FArchive *Driver_4f6c0(FArchive *Ar, TWordArray *A) { Escape((void *)(SerializeArrayFn)operator<<); return &(*Ar << *A); }
UBOOL Driver_4f800(const FBox *B) { return B->CheckValid(); }
void Driver_4f820(FBox *B, const FVector *V) { *B += *V; }
FLOAT Driver_4f910(const FVector *A, const FVector *B) { return FDistSquared(*A, *B); }

void Driver_TransformBy(const FBox *Box, const FMatrix *M)
{
    FBox Moved = Box->TransformBy(*M);
    Escape(&Moved);
    FBox Other = Moved.TransformBy(M[1]);
    Escape(&Other);
}

void Driver_81810(FMatrix *Out, const FRotator *R) { Escape(&GMath); new (Out) FRotationMatrix(*R); }
void Driver_81a70(FBox *Out, const FBox *B, FLOAT W) { Escape((void *)&GMath_Zero); Escape((void *)&GMath_UnitX); new (Out) FBox(B->ExpandBy(W)); }
void Driver_81ad0(FBox *Out, const FVector *A, const FVector *B) { Escape((void *)&GMath_Zero); Escape((void *)&GMath_UnitX); new (Out) FBox(*A, *B); }
// Driver_4fbc0
void Driver_4fbc0(FMatrix *Out, const FPlane *P)
{
    for (INT i = 0; i < 8; i++)
    {
        new (&Out[i * 4 + 0]) FMatrix(P[0], P[1], P[2], P[3]);
        new (&Out[i * 4 + 1]) FMatrix(P[4], P[5], P[6], P[7]);
        new (&Out[i * 4 + 2]) FMatrix(P[8], P[9], P[10], P[11]);
        new (&Out[i * 4 + 3]) FMatrix(P[12], P[13], P[14], P[15]);
    }
}
// Retail callers compose the matrices in one expression.
void Driver_Compose(FMatrix *Out, const FVector *A, const FRotator *R, const FVector *S, const FVector *B)
{
    Escape(&GMath);
    *Out = FTranslationMatrix(*A) * FRotationMatrix(*R) * FScaleMatrix(*S) * FScaleMatrix(*B) * FTranslationMatrix(*B);
}
