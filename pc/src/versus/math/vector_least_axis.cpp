// vector_least_axis.cpp -- an axis that a direction is not close to
#include "core_math.h"


extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
inline FLOAT Abs(FLOAT F) { return (FLOAT)fabs(F); }

// FVector::UnkFunc_109885b0 -- the first unit axis after the one this unit vector leans to
const FVector &FVector::OrthogonalAxis() const
{
    if (Abs(X) > 0.57f)
        return GMath_UnitY;
    if (Abs(Y) > 0.57f)
        return GMath_UnitZ;
    return GMath_UnitX;
}
