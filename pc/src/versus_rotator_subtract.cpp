// versus_rotator_subtract.cpp -- FRotator::operator-
#define VERSUS_ROTATOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

// FRotator::operator-: kept as a function of its own at this address
__declspec(noinline) FRotator FRotator::operator-(const FRotator &R) const
{
    return FRotator(Pitch - R.Pitch, Yaw - R.Yaw, Roll - R.Roll);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_FRotator_Subtract(FRotator *A, FRotator *B, FRotator *Out)
{
    *Out = *A - *B;
}
