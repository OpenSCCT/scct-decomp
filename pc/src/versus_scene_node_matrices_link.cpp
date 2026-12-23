// versus_scene_node_matrices_link.cpp -- link context for versus_scene_node_matrices.cpp: the matrix
// members it calls, so that link-time code generation gives them the retail register conventions
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#define VERSUS_PLANE_FLOATS_CALLED   // retail calls the copy out of line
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

// FPerspectiveMatrix::FPerspectiveMatrix, 0x117cf0
FPerspectiveMatrix::FPerspectiveMatrix(FLOAT FOVX, FLOAT FOVY, FLOAT MultFOVX, FLOAT MultFOVY,
                                       FLOAT MinZ, FLOAT MaxZ)
    : FMatrix(FPlane(MultFOVX / appTan(FOVX), 0.f, 0.f, 0.f),
              FPlane(0.f, MultFOVY / appTan(FOVY), 0.f, 0.f),
              FPlane(0.f, 0.f, MaxZ / (MaxZ - MinZ), 1.f),
              FPlane(0.f, 0.f, -MinZ * (MaxZ / (MaxZ - MinZ)), 0.f))
{
}

// FInverseRotationMatrix::FInverseRotationMatrix, 0x50ed0
__declspec(noinline) FInverseRotationMatrix::FInverseRotationMatrix(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(-Rot.Yaw, &S, &C);
    FPlane W(GMath_Zero, 1.f);
    *(FMatrix *)this = FMatrix(FPlane(+C, +S, 0.f, 0.f), FPlane(-S, +C, 0.f, 0.f),
                               FPlane(GMath_UnitZ, 0.f), W);
    GMath.SinCos(-Rot.Pitch, &S, &C);
    *this *= FMatrix(FPlane(+C, 0.f, +S, 0.f), FPlane(GMath_UnitY, 0.f),
                     FPlane(-S, 0.f, +C, 0.f), W);
    GMath.SinCos(-Rot.Roll, &S, &C);
    *this *= FMatrix(FPlane(GMath_UnitX, 0.f), FPlane(0.f, +C, -S, 0.f),
                     FPlane(0.f, +S, +C, 0.f), W);
}

// FMatrix::operator*=, 0x4fc30
__declspec(noinline) void FMatrix::operator*=(const FMatrix &Other)
{
    FMatrix Result;
    Result.M[0][0] = M[0][0] * Other.M[0][0] + M[0][1] * Other.M[1][0] + M[0][2] * Other.M[2][0] + M[0][3] * Other.M[3][0];
    Result.M[0][1] = M[0][0] * Other.M[0][1] + M[0][1] * Other.M[1][1] + M[0][2] * Other.M[2][1] + M[0][3] * Other.M[3][1];
    Result.M[0][2] = M[0][0] * Other.M[0][2] + M[0][1] * Other.M[1][2] + M[0][2] * Other.M[2][2] + M[0][3] * Other.M[3][2];
    Result.M[0][3] = M[0][0] * Other.M[0][3] + M[0][1] * Other.M[1][3] + M[0][2] * Other.M[2][3] + M[0][3] * Other.M[3][3];

    Result.M[1][0] = M[1][0] * Other.M[0][0] + M[1][1] * Other.M[1][0] + M[1][2] * Other.M[2][0] + M[1][3] * Other.M[3][0];
    Result.M[1][1] = M[1][0] * Other.M[0][1] + M[1][1] * Other.M[1][1] + M[1][2] * Other.M[2][1] + M[1][3] * Other.M[3][1];
    Result.M[1][2] = M[1][0] * Other.M[0][2] + M[1][1] * Other.M[1][2] + M[1][2] * Other.M[2][2] + M[1][3] * Other.M[3][2];
    Result.M[1][3] = M[1][0] * Other.M[0][3] + M[1][1] * Other.M[1][3] + M[1][2] * Other.M[2][3] + M[1][3] * Other.M[3][3];

    Result.M[2][0] = M[2][0] * Other.M[0][0] + M[2][1] * Other.M[1][0] + M[2][2] * Other.M[2][0] + M[2][3] * Other.M[3][0];
    Result.M[2][1] = M[2][0] * Other.M[0][1] + M[2][1] * Other.M[1][1] + M[2][2] * Other.M[2][1] + M[2][3] * Other.M[3][1];
    Result.M[2][2] = M[2][0] * Other.M[0][2] + M[2][1] * Other.M[1][2] + M[2][2] * Other.M[2][2] + M[2][3] * Other.M[3][2];
    Result.M[2][3] = M[2][0] * Other.M[0][3] + M[2][1] * Other.M[1][3] + M[2][2] * Other.M[2][3] + M[2][3] * Other.M[3][3];

    Result.M[3][0] = M[3][0] * Other.M[0][0] + M[3][1] * Other.M[1][0] + M[3][2] * Other.M[2][0] + M[3][3] * Other.M[3][0];
    Result.M[3][1] = M[3][0] * Other.M[0][1] + M[3][1] * Other.M[1][1] + M[3][2] * Other.M[2][1] + M[3][3] * Other.M[3][1];
    Result.M[3][2] = M[3][0] * Other.M[0][2] + M[3][1] * Other.M[1][2] + M[3][2] * Other.M[2][2] + M[3][3] * Other.M[3][2];
    Result.M[3][3] = M[3][0] * Other.M[0][3] + M[3][1] * Other.M[1][3] + M[3][2] * Other.M[2][3] + M[3][3] * Other.M[3][3];
    *this = Result;
}
