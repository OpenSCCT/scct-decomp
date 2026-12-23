// vertex_mesh_matrix_link.cpp -- the matrices a vertex mesh's transform is made of
//
// Context for the link, never a unit of its own. Each body is the one recorded, byte for byte, at
// the address its comment gives.
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "vertex_mesh_render.h"

// FMatrix::FMatrix (0x4fbc0) stays undefined: with its body in view the link would know that it
// returns its own address, which retail's constructors below do not use.

// FScaleMatrix::FScaleMatrix (0x81910)
FScaleMatrix::FScaleMatrix(const FVector &Scale)
    : FMatrix(FPlane(Scale.X, 0, 0, 0), FPlane(0, Scale.Y, 0, 0), FPlane(0, 0, Scale.Z, 0),
              FPlane(0, 0, 0, 1))
{
}

// FTranslationMatrix::FTranslationMatrix (0x819b0)
FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(0, 0, 1, 0),
              FPlane(Delta.X, Delta.Y, Delta.Z, 1))
{
}

// FRotationMatrix::FRotationMatrix (0x81810)
FRotationMatrix::FRotationMatrix(const FRotator &Rot)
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

// FMatrix::operator* (0x7b110)
#include "../math/matrix_product.inl"
