// vector_nearness.cpp -- whether vectors and angles lie close together
#include "core_math.h"

// FVector::IsNearlyZero: whether all three parts are close to zero. The name is that of Versus.
UBOOL FVector::IsNearlyZero() const
{
    return Abs(X) < 0.0001 && Abs(Y) < 0.0001 && Abs(Z) < 0.0001;
}

// PointsAreNear2D: whether two points lie close together on the map. The name follows PointsAreNear of Versus.
UBOOL PointsAreNear2D(const FVector &A, const FVector &B, FLOAT Distance)
{
    if (Abs(A.X - B.X) >= Distance)
        return 0;
    if (Abs(A.Y - B.Y) >= Distance)
        return 0;
    return 1;
}
