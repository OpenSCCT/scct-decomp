// rain_volume_render_link.cpp -- functions the drawing of a rain volume calls
//
// Link context: these bodies give the calls their register conventions. Each one is recorded in a
// unit of its own at the RVA given above it.
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "rain_volume_render.h"
#include "../core/app_memzero.h"
#include "../math/core_math.h"

#pragma auto_inline(off)

// RVA 0x4fbc0
__declspec(noinline) inline FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW)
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
FTranslationMatrix::FTranslationMatrix(const FVector &Delta)
    : FMatrix(FPlane(1.f, 0.f, 0.f, 0.f), FPlane(0.f, 1.f, 0.f, 0.f), FPlane(0.f, 0.f, 1.f, 0.f),
              FPlane(Delta.X, Delta.Y, Delta.Z, 1.f))
{
}

// RVA 0x81810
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

// RVA 0x7b110
#include "../math/matrix_product.inl"

// RVA 0x4ff90
#include "../math/matrix_determinant.inl"

// RVA 0x53af0
#include "../math/matrix_inverse.inl"

// RVA 0x4ff40
FVector FMatrix::TransformFVector(const FVector &V) const
{
    return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
}

// RVA 0x4f820
FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Min = Max = Other;
    }
    return *this;
}

// RVA 0x81ad0
FBox::FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    *this += InMin;
    *this += InMax;
}

// RVA 0x15400
INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

#pragma auto_inline(on)

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_RainLink(AERainVolume *Volume)
{
    Escape(&GMath);
    Escape(&GMalloc);
    Escape((void *)&GMath_Zero);
    Escape((void *)&GMath_UnitX);
}
