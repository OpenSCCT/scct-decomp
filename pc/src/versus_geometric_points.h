// versus_geometric_points.h -- comparing the points of geometric elements
#ifndef VERSUS_GEOMETRIC_POINTS_H
#define VERSUS_GEOMETRIC_POINTS_H

#include "versus_geometric_element.h"

static inline FLOAT Abs(FLOAT Value)
{
    return Value >= 0.f ? Value : -Value;
}

// Whether two points lie within a tolerance on every axis.
// Retail keeps this one copy, and its callers take its scratch registers as lost: what the compiler
// does with an inline function it does not expand.
__declspec(noinline) inline UBOOL PointsAreNear(const FVector &A, const FVector &B, FLOAT Tolerance)
{
    if (Abs(A.X - B.X) >= Tolerance)
        return 0;
    if (Abs(A.Y - B.Y) >= Tolerance)
        return 0;
    if (Abs(A.Z - B.Z) >= Tolerance)
        return 0;
    return 1;
}

#endif // VERSUS_GEOMETRIC_POINTS_H
