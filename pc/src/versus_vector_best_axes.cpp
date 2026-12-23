// versus_vector_best_axes.cpp -- FVector::FindBestAxisVectors
//
// The compiler orders the operands of a product itself; the order follows the shape of the whole
// function, so the parentheses in the helpers here are part of the match.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double X);
extern "C" double __cdecl fabs(double X);

inline FLOAT Abs(FLOAT Value) { return ((FLOAT)fabs(Value)); }

// FVector::SafeNormal (0x50d30), defined here so that the link gives it the convention of the
// executable. It is compared on its own elsewhere.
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

// Scaffolding for the link, not part of the unit.
void Driver_FindBestAxisVectors(const FVector *V, FVector *Axis1, FVector *Axis2)
{
    V->FindBestAxisVectors(*Axis1, *Axis2);
}
