// versus_fov_perspective_matrix.cpp -- the projection of a perspective view
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

extern "C" double __cdecl tan(double);
#pragma intrinsic(tan)

inline FLOAT appTan(FLOAT Value) { return (FLOAT)tan(Value); }

struct FPerspectiveMatrix : public FMatrix {
    FPerspectiveMatrix(FLOAT FOVX, FLOAT FOVY, FLOAT MultFOVX, FLOAT MultFOVY, FLOAT MinZ,
                       FLOAT MaxZ);
};

// FMatrix::FMatrix: context for the link, matched elsewhere. As an inline function it is compiled
// after its callers, which then load what they need again after the call as retail does.
__declspec(noinline) inline FMatrix::FMatrix(const FPlane &InX, const FPlane &InY,
                                             const FPlane &InZ, const FPlane &InW)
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

// FPerspectiveMatrix::FPerspectiveMatrix
FPerspectiveMatrix::FPerspectiveMatrix(FLOAT FOVX, FLOAT FOVY, FLOAT MultFOVX, FLOAT MultFOVY,
                                       FLOAT MinZ, FLOAT MaxZ)
    : FMatrix(FPlane(MultFOVX / appTan(FOVX), 0.f, 0.f, 0.f),
              FPlane(0.f, MultFOVY / appTan(FOVY), 0.f, 0.f),
              FPlane(0.f, 0.f, MaxZ / (MaxZ - MinZ), 1.f),
              FPlane(0.f, 0.f, -MinZ * (MaxZ / (MaxZ - MinZ)), 0.f))
{
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_117cf0(const FLOAT *F)
{
    FPerspectiveMatrix First(F[0], F[1], F[2], F[3], F[4], F[5]);
    FPerspectiveMatrix Second(F[6], F[7], F[8], F[9], F[10], F[11]);
    Escape(&First);
    Escape(&Second);
}
