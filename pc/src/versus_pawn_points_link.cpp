// versus_pawn_points_link.cpp -- PointsAreNear, linked in as context
//
// The body follows the recorded unit at 0x17cdd0. It stands as an inline function the compiler does
// not expand, so its callers take its scratch registers as lost. Never a unit.
#include "versus_pawn_physics_layout.h"

static inline FLOAT Distance(FLOAT Value)
{
    return Value >= 0.f ? Value : -Value;
}

// Whether two points lie within a tolerance on every axis.
__declspec(noinline) inline INT PointsAreNear(const FVector &A, const FVector &B, FLOAT Tolerance)
{
    if (Distance(A.X - B.X) >= Tolerance)
        return 0;
    if (Distance(A.Y - B.Y) >= Tolerance)
        return 0;
    if (Distance(A.Z - B.Z) >= Tolerance)
        return 0;
    return 1;
}

INT ComparePoints(const FVector *Points)
{
    return PointsAreNear(Points[0], Points[1], 0.1f) + PointsAreNear(Points[2], Points[3], 0.1f);
}
