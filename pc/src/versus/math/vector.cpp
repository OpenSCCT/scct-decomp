// vector.cpp -- FVector: products, lengths and axes
//
// The copies of the inline members of math/core_math.h (UE2 UnMath.h) that the link kept.

#include "engine_math.h"

#pragma auto_inline(off)

// FVector::UnsafeNormal
FVector FVector::UnsafeNormal() const
{
    FLOAT Scale = 1.f / appSqrt(X * X + Y * Y + Z * Z);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

#pragma auto_inline(on)

// The body is the inline one of math/core_math.h.

// The compiler orders the operands of a product itself; the order follows the shape of the whole
// function, so the parentheses in the helpers here are part of the match.

extern "C" double __cdecl sqrt(double X);
extern "C" double __cdecl fabs(double X);

inline FLOAT Abs(FLOAT Value) { return ((FLOAT)fabs(Value)); }

// Defined here so that the link gives it the convention of the executable. It is compared on its
// own elsewhere.
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.0f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FVector::FindBestAxisVectors: two axes at right angles to this vector and to each other
__declspec(noinline) void FVector::FindBestAxisVectors(FVector &Axis1, FVector &Axis2) const
{
    FLOAT NX = Abs(X);
    FLOAT NY = Abs(Y);
    FLOAT NZ = Abs(Z);

    // Start from the unit axis that lies furthest from this vector.
    if (NZ > NX && NZ > NY)
        Axis1 = GMath_UnitX;
    else
        Axis1 = GMath_UnitZ;

    Axis1 = (Axis1 - *this * (Axis1 | *this)).SafeNormal();
    Axis2 = Axis1 ^ *this;
}

#pragma intrinsic(fabs)

// FVector::GetLeastAxis -- the first unit axis after the one this unit vector leans to
const FVector &FVector::OrthogonalAxis() const
{
    if (Abs(X) > 0.57f)
        return GMath_UnitY;
    if (Abs(Y) > 0.57f)
        return GMath_UnitZ;
    return GMath_UnitX;
}

template void Exchange<FVector>(FVector &A, FVector &B);

// Scaffolding for the link, not part of the units.
void Driver_Exchange(FVector *V)
{
    Exchange(V[0], V[1]);
    Exchange(V[2], V[3]);
    Exchange(V[4], V[5]);
}

FLOAT Driver_40780(const FVector *V) { return V->SizeSquared(); }
void Driver_407e0(const FVector *V, FVector *Out) { *Out = V->UnsafeNormal(); }

void Driver_FindBestAxisVectors(const FVector *V, FVector *Axis1, FVector *Axis2)
{
    V->FindBestAxisVectors(*Axis1, *Axis2);
}

// Nothing is expanded here, so each call needs the copy.
#pragma inline_depth(0)
void Escape(void *);        // name invented
void Driver_40660(FVector *R, const FVector *A) { *R = -*A; Escape(R); }
void Driver_40680(FVector *A, const FVector *B) { *A += *B; }
void Driver_406b0(FVector *A, const FVector *B) { *A -= *B; }
void Driver_406e0(FVector *A, FLOAT S) { *A *= S; }
void Driver_40710(FVector *A, FLOAT S) { *A /= S; }
FLOAT Driver_40750(const FVector *A) { return A->Size(); }
#pragma inline_depth()

#pragma inline_depth(0)
UBOOL Driver_IsZero(const FVector *V) { return V->IsZero(); }
#pragma inline_depth()
