// versus_look_at_matrix.cpp -- look-at matrix used by the shadow projection code
//
// The two planes are subtracted as FPlane (four components), which is why the difference passes
// through a 16-byte temporary before it becomes the Z axis.

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#define SMALL_NUMBER 1.e-8f

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator^(const FVector &V) const {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    UBOOL Normalize();
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FPlane &P) : FVector(P.X, P.Y, P.Z), W(P.W) {}
    FPlane operator-(const FPlane &V) const {
        return FPlane(X - V.X, Y - V.Y, Z - V.Z, W - V.W);
    }
};

struct FMatrix {
    FPlane XPlane, YPlane, ZPlane, WPlane;

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
};

// FVector::Normalize: context for the link, matched elsewhere. As an inline function it is compiled
// after its callers, which then keep every register over the call as retail does.
__declspec(noinline) inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= SMALL_NUMBER) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

#pragma auto_inline(off)

// FMatrix::FMatrix: context for the link, matched elsewhere.
FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW)
    : XPlane(InX), YPlane(InY), ZPlane(InZ), WPlane(InW)
{
}

// MakeLookAtMatrix (name invented): the world-to-view matrix of a viewer at Eye that looks at
// Target.
void MakeLookAtMatrix(FMatrix &Result, const FPlane &Target, const FPlane &Eye, const FVector &Up)
{
    FVector ZAxis = Target - Eye;
    ZAxis.Normalize();
    FVector XAxis = ZAxis ^ Up;
    XAxis.Normalize();
    FVector YAxis = XAxis ^ ZAxis;
    YAxis.Normalize();
    Result = FMatrix(
        FPlane(XAxis.X, YAxis.X, ZAxis.X, 0.0f),
        FPlane(XAxis.Y, YAxis.Y, ZAxis.Y, 0.0f),
        FPlane(XAxis.Z, YAxis.Z, ZAxis.Z, 0.0f),
        FPlane(-(XAxis | Eye), -(YAxis | Eye), -(ZAxis | Eye), 1.0f));
}

#pragma auto_inline(on)

// Link scaffolding, not part of any unit.
void Escape(void *);

void Driver_Vectors(FVector *V)
{
    Escape(V);
    V[0].Normalize();
    V[5].Normalize();
}

void Driver_LookAt(FMatrix *M, const FPlane *P, const FVector *V)
{
    MakeLookAtMatrix(M[0], P[0], P[1], V[0]);
    MakeLookAtMatrix(M[1], P[2], P[3], V[1]);
}
