// versus_pawn_ledge_math_link.cpp -- core members the ledge movement calls, linked in as context
//
// The vector members follow their recorded units (versus_vd3_item_0201.cpp,
// versus_vd4_item_0153.cpp and versus_vd6_item_0389.cpp). Never a unit.
#include "versus_pawn_ledge_layout.h"

__declspec(noinline) UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

__declspec(noinline) UBOOL FVector::IsNearlyZero() const
{
    return appFabs(X) < 1.e-4f && appFabs(Y) < 1.e-4f && appFabs(Z) < 1.e-4f;
}

__declspec(noinline) FVector FVector::UnsafeNormal() const
{
    FLOAT Scale = 1.f / appSqrt(X * X + Y * Y + Z * Z);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
