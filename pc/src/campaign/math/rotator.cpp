// rotator.cpp -- FRotator: brings the angles of a turn into the range around 0
#include "core_math.h"

// Brings an angle into the range -32768 to 32767. The name is invented.
static inline INT NormalizeAngle(INT Angle)
{
    Angle &= 65535;
    if (Angle > 32767)
        Angle -= 65536;
    return Angle;
}

// FRotator::Normalized: the same turn with each angle between -32768 and 32767. The name is invented.
FRotator FRotator::Normalized() const
{
    return FRotator(NormalizeAngle(Pitch), NormalizeAngle(Yaw), NormalizeAngle(Roll));
}
