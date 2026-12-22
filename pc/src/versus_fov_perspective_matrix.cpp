// versus_fov_perspective_matrix.cpp -- the projection of a perspective view
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl tan(double);
#pragma intrinsic(tan)

inline FLOAT appTan(FLOAT Value) { return (FLOAT)tan(Value); }

struct FPlane {
    FLOAT X, Y, Z, W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
};

struct FMatrix {
    FPlane XPlane, YPlane, ZPlane, WPlane;

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);  // 0x4fbc0
};

struct FPerspectiveMatrix : public FMatrix {
    FPerspectiveMatrix(FLOAT FOVX, FLOAT FOVY, FLOAT MultFOVX, FLOAT MultFOVY, FLOAT MinZ,
                       FLOAT MaxZ);
};

// FMatrix::FMatrix: context for the link, matched elsewhere. As an inline function it is compiled
// after its callers, which then load what they need again after the call as retail does.
__declspec(noinline) inline FMatrix::FMatrix(const FPlane &InX, const FPlane &InY,
                                             const FPlane &InZ, const FPlane &InW)
    : XPlane(InX), YPlane(InY), ZPlane(InZ), WPlane(InW)
{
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
