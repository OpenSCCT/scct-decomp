// versus_vector_best_axes.cpp -- FVector::FindBestAxisVectors
//
// The compiler orders the operands of a product itself; the order follows the shape of the whole
// function, so the parentheses in the helpers here are part of the match.
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double X);
extern "C" double __cdecl fabs(double X);

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT Abs(FLOAT Value) { return ((FLOAT)fabs(Value)); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return (X * V.X) + Y * V.Y + Z * V.Z; }
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FVector SafeNormal() const;
    void FindBestAxisVectors(FVector &Axis1, FVector &Axis2) const;
};

extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitZ;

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
