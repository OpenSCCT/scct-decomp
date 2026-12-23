// versus_splayercontroller_control_math_link.cpp -- vector bodies for the link of the controls
//
// Link context, not a unit: versus_splayercontroller_control_math_users.cpp holds both functions to
// their ordinary conventions.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_ADD_TO_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_splayercontroller_control_layout.h"

// FVector::Normalize (recorded elsewhere)
__declspec(noinline) UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// FRotator::Vector (retail 0x41330)
__declspec(noinline) FVector FRotator::Vector()
{
    return (GMath.UnitCoords / *this).XAxis;
}
