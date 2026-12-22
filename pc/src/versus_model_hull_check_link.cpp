// versus_model_hull_check_link.cpp -- link context for versus_model_hull_check.cpp: the out-of-line
// math functions it calls, with bodies that give them the retail register conventions
//
// The executable names none of the math functions here. FMatrix, FPlane, FVector and FBox and the
// names of their members follow common usage for this engine and are not confirmed by evidence.
#include "versus_model_hull_check.h"

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

#pragma auto_inline(off)
// 0x140f70: carries a plane through a transform whose transposed adjoint is known. The normal is
// turned by the adjoint and made unit length. It changes side where the determinant is negative.
FPlane FPlane::TransformByUsingAdjointT(const FMatrix &Transform, const FMatrix &Adjoint) const
{
    FVector Normal = Adjoint.TransformNormal(*this).SafeNormal();
    if (Transform.Determinant() < 0.f)
        Normal *= -1.f;
    return FPlane(Transform.TransformFVector(*this * W), Normal);
}

// FVector::SafeNormal
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f) {
        return GMath_Zero;
    }
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0x4ff90: the determinant, expanded along the first two columns. The function computes the six
// two-by-two determinants of the last two columns once, in this order; each is named by its rows.
FLOAT FMatrix::Determinant() const
{
    FLOAT Rows23 = M[2][2] * M[3][3] - M[2][3] * M[3][2];
    FLOAT Rows13 = M[1][2] * M[3][3] - M[1][3] * M[3][2];
    FLOAT Rows12 = M[1][2] * M[2][3] - M[1][3] * M[2][2];
    FLOAT Rows03 = M[0][2] * M[3][3] - M[0][3] * M[3][2];
    FLOAT Rows02 = M[0][2] * M[2][3] - M[0][3] * M[2][2];
    FLOAT Rows01 = M[0][2] * M[1][3] - M[0][3] * M[1][2];

    return M[0][0] * (M[1][1] * Rows23 - M[2][1] * Rows13 + M[3][1] * Rows12)
         - M[1][0] * (M[0][1] * Rows23 - M[2][1] * Rows03 + M[3][1] * Rows02)
         + M[2][0] * (M[0][1] * Rows13 - M[1][1] * Rows03 + M[3][1] * Rows01)
         - M[3][0] * (M[0][1] * Rows12 - M[1][1] * Rows02 + M[2][1] * Rows01);
}

// 0x140e80: the transposed adjoint of the rotation part, with the rest as in the identity
FMatrix FMatrix::TransposeAdjoint() const
{
    FMatrix Result;
    Result.M[0][0] = M[1][1] * M[2][2] - M[2][1] * M[1][2];
    Result.M[0][1] = M[2][0] * M[1][2] - M[1][0] * M[2][2];
    Result.M[0][2] = M[2][1] * M[1][0] - M[2][0] * M[1][1];
    Result.M[0][3] = 0.f;
    Result.M[1][0] = M[2][1] * M[0][2] - M[0][1] * M[2][2];
    Result.M[1][1] = M[0][0] * M[2][2] - M[2][0] * M[0][2];
    Result.M[1][2] = M[2][0] * M[0][1] - M[2][1] * M[0][0];
    Result.M[1][3] = 0.f;
    Result.M[2][0] = M[0][1] * M[1][2] - M[0][2] * M[1][1];
    Result.M[2][1] = M[1][0] * M[0][2] - M[0][0] * M[1][2];
    Result.M[2][2] = M[1][1] * M[0][0] - M[1][0] * M[0][1];
    Result.M[2][3] = 0.f;
    Result.M[3][0] = 0.f;
    Result.M[3][1] = 0.f;
    Result.M[3][2] = 0.f;
    Result.M[3][3] = 1.f;
    return Result;
}

// FBox::operator+=
FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f)
    {
        Min.X = ::Min(Min.X, Other.X); Min.Y = ::Min(Min.Y, Other.Y); Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X); Max.Y = ::Max(Max.Y, Other.Y); Max.Z = ::Max(Max.Z, Other.Z);
    }
    else
    {
        Max = Other;
        Min = Max;
    }
    return *this;
}

// Scaffolding for the link, not part of the unit.
void Driver_BoxAdd(FBox *Box, const FVector *Point) { *Box += *Point; }
#pragma auto_inline(on)
