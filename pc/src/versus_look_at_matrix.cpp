// versus_look_at_matrix.cpp -- look-at matrix used by the shadow projection code
//
// The two planes are subtracted as FPlane (four components), which is why the difference passes
// through a 16-byte temporary before it becomes the Z axis.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#define SMALL_NUMBER 1.e-8f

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
