// projector_matrix_link.cpp -- link context for render/projector_matrix.cpp: the functions
// it calls, with bodies that give them the retail register conventions
#define VERSUS_COORDS_AXES_CALLED   // retail calls the copy out of line
#include "../math/core_math.h"

#include "projector_matrix.h"

#pragma auto_inline(off)

// FVector::SafeNormal
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FPlane::FPlane, from three points
FPlane::FPlane(const FVector &A, const FVector &B, const FVector &C)
    : FVector(((B - A) ^ (C - A)).SafeNormal()),
      W(A | ((B - A) ^ (C - A)).SafeNormal())
{
}

// FCoords::FCoords
FCoords::FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY,
                 const FVector &InZ)
    : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ)
{
}

// FCoords::operator/
FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}

// FCoords::Matrix
FMatrix FCoords::Matrix() const
{
    FMatrix Result;
    Result.M[0][0] = XAxis.X;
    Result.M[0][1] = YAxis.X;
    Result.M[0][2] = ZAxis.X;
    Result.M[0][3] = 0.f;
    Result.M[1][0] = XAxis.Y;
    Result.M[1][1] = YAxis.Y;
    Result.M[1][2] = ZAxis.Y;
    Result.M[1][3] = 0.f;
    Result.M[2][0] = XAxis.Z;
    Result.M[2][1] = YAxis.Z;
    Result.M[2][2] = ZAxis.Z;
    Result.M[2][3] = 0.f;
    Result.M[3][0] = -Origin | XAxis;
    Result.M[3][1] = -Origin | YAxis;
    Result.M[3][2] = -Origin | ZAxis;
    Result.M[3][3] = 1.f;
    return Result;
}

// FMatrix::operator*
#include "../math/matrix_product.inl"

#pragma auto_inline(on)
#include "../math/matrix_determinant.inl"
#pragma auto_inline(off)

// FMatrix::Inverse
#include "../math/matrix_inverse.inl"

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// FBox::operator+=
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
        Max = Other;
        Min = Max;
    }
    return *this;
}

#pragma auto_inline(on)
