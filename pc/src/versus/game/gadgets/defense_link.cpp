// defense_link.cpp -- Core vector math, linked in as context for the functions of
// game/objects/interactions.cpp and the guards' files. Never a unit of its own.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "defense_layout.h"
#pragma intrinsic(sqrt)

// FVector::SafeNormalInPlace (0x140e00)
__declspec(noinline) FVector FVector::SafeNormalInPlace()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return GMath_Zero;
}

// FRotator::Vector (0x41330)
__declspec(noinline) FVector FRotator::Vector()
{
    return (GMath.UnitCoords / *this).XAxis;
}

typedef FVector (FRotator::*VectorMethod)();
void Escape(void *);
void Driver_Vector()
{
    VectorMethod M = &FRotator::Vector;
    Escape(&M);
}
