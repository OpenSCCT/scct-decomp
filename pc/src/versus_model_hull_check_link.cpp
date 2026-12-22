// versus_model_hull_check_link.cpp -- link context for versus_model_hull_check.cpp: the out-of-line
// math functions it calls, with bodies that give them the retail register conventions
#include "versus_model_hull_check.h"

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

#pragma auto_inline(off)
// FPlane::TransformByUsingAdjointT
FPlane FPlane::TransformByUsingAdjointT(const FMatrix &M, const FMatrix &TA) const
{
    FVector NewNormal = TA.TransformNormal(*this).SafeNormal();
    if (M.Determinant() < 0.f) {
        NewNormal *= -1.f;
    }
    return FPlane(M.TransformFVector(*this * W), NewNormal);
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

// FMatrix::Determinant
FLOAT FMatrix::Determinant() const
{
    return  M[0][0] * (
                M[1][1] * (M[2][2] * M[3][3] - M[2][3] * M[3][2]) -
                M[2][1] * (M[1][2] * M[3][3] - M[1][3] * M[3][2]) +
                M[3][1] * (M[1][2] * M[2][3] - M[1][3] * M[2][2])
                ) -
            M[1][0] * (
                M[0][1] * (M[2][2] * M[3][3] - M[2][3] * M[3][2]) -
                M[2][1] * (M[0][2] * M[3][3] - M[0][3] * M[3][2]) +
                M[3][1] * (M[0][2] * M[2][3] - M[0][3] * M[2][2])
                ) +
            M[2][0] * (
                M[0][1] * (M[1][2] * M[3][3] - M[1][3] * M[3][2]) -
                M[1][1] * (M[0][2] * M[3][3] - M[0][3] * M[3][2]) +
                M[3][1] * (M[0][2] * M[1][3] - M[0][3] * M[1][2])
                ) -
            M[3][0] * (
                M[0][1] * (M[1][2] * M[2][3] - M[1][3] * M[2][2]) -
                M[1][1] * (M[0][2] * M[2][3] - M[0][3] * M[2][2]) +
                M[2][1] * (M[0][2] * M[1][3] - M[0][3] * M[1][2])
                );
}

// FMatrix::TransposeAdjoint
FMatrix FMatrix::TransposeAdjoint() const
{
    FMatrix TA;

    TA.M[0][0] = M[1][1] * M[2][2] - M[2][1] * M[1][2];
    TA.M[0][1] = M[2][0] * M[1][2] - M[1][0] * M[2][2];
    TA.M[0][2] = M[2][1] * M[1][0] - M[2][0] * M[1][1];
    TA.M[0][3] = 0.0f;

    TA.M[1][0] = M[2][1] * M[0][2] - M[0][1] * M[2][2];
    TA.M[1][1] = M[0][0] * M[2][2] - M[2][0] * M[0][2];
    TA.M[1][2] = M[2][0] * M[0][1] - M[2][1] * M[0][0];
    TA.M[1][3] = 0.0f;

    TA.M[2][0] = M[0][1] * M[1][2] - M[0][2] * M[1][1];
    TA.M[2][1] = M[1][0] * M[0][2] - M[0][0] * M[1][2];
    TA.M[2][2] = M[1][1] * M[0][0] - M[1][0] * M[0][1];
    TA.M[2][3] = 0.0f;

    TA.M[3][0] = 0.0f;
    TA.M[3][1] = 0.0f;
    TA.M[3][2] = 0.0f;
    TA.M[3][3] = 1.0f;

    return TA;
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
