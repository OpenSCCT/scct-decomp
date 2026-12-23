// pawn_ledge_math_link.cpp -- core members the ledge movement calls, linked in as context
//
// The vector members follow their recorded units (math/box.cpp,
// math/vector_unsafe_normal.cpp and actor/actor_events_bullet_went_tru.cpp). Never a unit.
#include "pawn_ledge_layout.h"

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
