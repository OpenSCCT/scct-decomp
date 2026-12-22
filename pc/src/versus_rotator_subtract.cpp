// versus_rotator_subtract.cpp -- FRotator::operator-
#include "versus_build.h"
#include "unreal_types.h"

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    FRotator operator-(const FRotator &R) const;
    FRotator operator-=(const FRotator &R);
};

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
