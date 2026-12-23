// vector_unsafe_normal.cpp -- FVector::SizeSquared, FVector::UnsafeNormal
// FVector / FCoords inline helpers (Unreal Engine 2 UnMath.h),

#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

#pragma auto_inline(off)

// FVector::UnsafeNormal
FVector FVector::UnsafeNormal() const
{
    FLOAT Scale = 1.f / appSqrt(X * X + Y * Y + Z * Z);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

#pragma auto_inline(on)

// Scaffolding for the link, not part of the units.
FLOAT Driver_40780(const FVector *V) { return V->SizeSquared(); }
void Driver_407e0(const FVector *V, FVector *Out) { *Out = V->UnsafeNormal(); }
