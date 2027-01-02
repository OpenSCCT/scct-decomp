// angle_nearness.cpp -- whether two angles are about the same
#include "core_math.h"

// AnglesAreNear: whether two angles differ by less than five units. The name is invented.
UBOOL AnglesAreNear(INT A, INT B)
{
    return Abs((A & 0xffff) - (B & 0xffff)) < 5;
}
