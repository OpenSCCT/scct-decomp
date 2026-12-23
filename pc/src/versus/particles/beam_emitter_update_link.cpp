// beam_emitter_update_link.cpp -- the box and matrix functions a beam update calls
//
// Link context: these bodies give the calls their register conventions. Each one is recorded in a
// unit of its own at the RVA given above it.
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "beam_emitter_types.h"
#include "../math/core_math.h"

// RVA 0x4f820
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (IsValid()) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Max = Other;
        Min = Max;
    }
    return *this;
}

#include "../math/matrix_product.inl"

// RVA 0x4fbc0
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

// RVA 0x819b0
__declspec(noinline) FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(FPlane(1.0f, 0.0f, 0.0f, 0.0f), FPlane(0.0f, 1.0f, 0.0f, 0.0f),
              FPlane(0.0f, 0.0f, 1.0f, 0.0f), FPlane(Delta.X, Delta.Y, Delta.Z, 1.0f))
{
}

// RVA 0x81810
__declspec(noinline) FRotationMatrix::FRotationMatrix(const FRotator &Rotation)
{
    FLOAT SR, SP, SY, CR, CP, CY;
    GMath.SinCos(Rotation.Yaw, &SY, &CY);
    GMath.SinCos(Rotation.Pitch, &SP, &CP);
    GMath.SinCos(Rotation.Roll, &SR, &CR);

    M[0][0] = CP * CY;
    M[0][1] = CP * SY;
    M[0][2] = SP;
    M[0][3] = 0.0f;

    M[1][0] = SR * SP * CY - CR * SY;
    M[1][1] = SR * SP * SY + CR * CY;
    M[1][2] = -SR * CP;
    M[1][3] = 0.0f;

    M[2][0] = -(CR * SP * CY + SR * SY);
    M[2][1] = CY * SR - CR * SP * SY;
    M[2][2] = CR * CP;
    M[2][3] = 0.0f;

    M[3][0] = 0.0f;
    M[3][1] = 0.0f;
    M[3][2] = 0.0f;
    M[3][3] = 1.0f;
}

// RVA 0x50da0
__declspec(noinline) FBox FBox::TransformBy(const FMatrix &M) const
{
    FBox NewBox(0);
    for (INT i = 0; i < 2; i++)
        for (INT j = 0; j < 2; j++)
            for (INT k = 0; k < 2; k++)
                NewBox += M.TransformFVector(
                    FVector(GetExtrema(i).X, GetExtrema(j).Y, GetExtrema(k).Z));
    return NewBox;
}
