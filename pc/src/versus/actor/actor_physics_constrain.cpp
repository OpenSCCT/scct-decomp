// Work item w3 0106: Versus RVA 0xb0630.
// Constrains a velocity-like vector V against a pair of surface normals
// (Normal and OldNormal) and damps it by (1 - Damping); W is a reference
// direction the result must not oppose. Link-time code generated: Normal in
// ECX, OldNormal in EDX, V in ESI, W in EDI; this (unused) and Damping on the
// stack (callee pops, ret 8). Callers pass an actor-like object as this; the
// class and method names are neutral (no symbol evidence). The parameter order
// and the explicit FVector copy constructor are needed for the match.

#include "../math/core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// Zero vector (retail 0x10ccacc0, read through a pointer).

class UnnamedClass_b0630
{
public:
    void Constrain(const FVector &W, FVector &V, const FVector &Normal, const FVector &OldNormal, FLOAT Damping);
};

// RVA 0xb0630. The owning class is not known; the method never reads this.
__declspec(noinline) void UnnamedClass_b0630::Constrain(const FVector &W, FVector &V, const FVector &Normal, const FVector &OldNormal, FLOAT Damping)
{
    if ((OldNormal | Normal) <= 0.f)
    {
        FVector Dir = Normal ^ OldNormal;
        Dir = Dir.SafeNormal();
        V = Dir * ((Dir | V) * (1.f - Damping));
        if ((V | W) < 0.f)
            V = V * -1.f;
    }
    else
    {
        V = (V - Normal * (Normal | V)) * (1.f - Damping);
        if ((V | W) <= 0.f)
            V = GMath_Zero;
    }
}

// Callee, defined here so the link gives it its retail register convention.
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// Scaffolding for the link, not part of the unit.
void Driver_b0630(UnnamedClass_b0630 *A, const FVector *N, const FVector *O, FVector *V, const FVector *W, FLOAT D)
{
    A->Constrain(*W, *V, *N, *O, D);
    A->Constrain(*W, *V, *O, *N, D);
}
