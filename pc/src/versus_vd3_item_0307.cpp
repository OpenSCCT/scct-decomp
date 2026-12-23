// Work item 0307: Versus RVA 0x81810-0x81b34.
// Core math (UnMath.h style) compiled with /GL and linked with /LTCG:
// FRotationMatrix, FScaleMatrix and FTranslationMatrix constructors, a
// TArray<INT>-style AddItem on an unnamed class, FBox::ExpandBy and the
// two-point FBox constructor. Retail calls use LTCG register conventions.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

// RVA 0x4fbc0 (item 0202), copied so LTCG gives it its retail convention
// (this in EAX, InZ in EDX, InW in ECX, InX and InY on the stack).
__declspec(noinline) FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW)
{
    M[0][0] = InX.X;
    M[0][1] = InX.Y;
    M[0][2] = InX.Z;
    M[0][3] = InX.W;
    M[1][0] = InY.X;
    M[1][1] = InY.Y;
    M[1][2] = InY.Z;
    M[1][3] = InY.W;
    M[2][0] = InZ.X;
    M[2][1] = InZ.Y;
    M[2][2] = InZ.Z;
    M[2][3] = InZ.W;
    M[3][0] = InW.X;
    M[3][1] = InW.Y;
    M[3][2] = InW.Z;
    M[3][3] = InW.W;
}

// FGlobalMath at 0x10ccac00; its sine/cosine helper is RVA 0x40950.

// RVA 0x81810 (LTCG: this in ESI, Rot in EDI).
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

// RVA 0x81910 (LTCG: this in ESI, Scale in EAX). Near miss: our build passes
// Scale in ECX and this in EAX, reusing the FMatrix constructor's returned
// this; retail keeps this in ESI and reloads EAX around the call.
__declspec(noinline) FScaleMatrix::FScaleMatrix(const FVector &Scale)
    : FMatrix(
        FPlane(Scale.X, 0.f, 0.f, 0.f),
        FPlane(0.f, Scale.Y, 0.f, 0.f),
        FPlane(0.f, 0.f, Scale.Z, 0.f),
        FPlane(0.f, 0.f, 0.f, 1.f))
{
}

// RVA 0x819b0 (LTCG: this in ESI, Delta in EAX). Near miss, as 0x81910.
__declspec(noinline) FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(
        FPlane(1.f, 0.f, 0.f, 0.f),
        FPlane(0.f, 1.f, 0.f, 0.f),
        FPlane(0.f, 0.f, 1.f, 0.f),
        FPlane(Delta.X, Delta.Y, Delta.Z, 1.f))
{
}

class FArray
{
public:
    INT Add(INT Count, INT ElementSize);   // RVA 0x44e0
protected:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray
{
public:
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        ((T *)Data)[Index] = Item;
        return Index;
    }
};

// Neutral name: an unnamed class holding a 4-byte-element TArray at +0x28.
class UnnamedClass_81a50
{
public:
    void AddEntry(INT Entry);
    char unk_0[0x28];
    TArray<INT> Entries;
};

// RVA 0x81a50 (LTCG: this in EAX, Entry on the stack).
__declspec(noinline) void UnnamedClass_81a50::AddEntry(INT Entry)
{
    Entries.AddItem(Entry);
}

template<class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// RVA 0x4f820 (item 0201), copied so LTCG gives it its retail convention
// (this in ECX, Other in EDX).
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f)
    {
        Min.X = ::Min(Min.X, Other.X); Min.Y = ::Min(Min.Y, Other.Y); Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X); Max.Y = ::Max(Max.Y, Other.Y); Max.Z = ::Max(Max.Z, Other.Z);
    }
    else
    {
        Min = Max = Other;
    }
    return *this;
}

// RVA 0x81ad0 (LTCG: this in ESI, InMin in EDX, InMax in EDI).
__declspec(noinline) FBox::FBox(const FVector &InMin, const FVector &InMax)
    : Min(InMin), Max(InMax)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    *this += InMin;
    *this += InMax;
}

// RVA 0x81a70 (LTCG: this in EAX, result in ECX, W on the stack).
__declspec(noinline) FBox FBox::ExpandBy(FLOAT W) const
{
    return FBox(Min - FVector(W, W, W), Max + FVector(W, W, W));
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_81810(FMatrix *Out, const FRotator *R) { Escape(&GMath); new (Out) FRotationMatrix(*R); }
void Driver_81a50(UnnamedClass_81a50 *C, INT E) { C->AddEntry(E); }
void Driver_81a70(FBox *Out, const FBox *B, FLOAT W) { Escape((void *)&GMath_Zero); Escape((void *)&GMath_UnitX); new (Out) FBox(B->ExpandBy(W)); }
void Driver_81ad0(FBox *Out, const FVector *A, const FVector *B) { Escape((void *)&GMath_Zero); Escape((void *)&GMath_UnitX); new (Out) FBox(*A, *B); }
// Many direct FMatrix constructions, as in retail, fix 0x4fbc0's register convention.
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
