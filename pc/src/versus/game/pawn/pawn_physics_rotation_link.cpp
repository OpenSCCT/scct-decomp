// pawn_physics_rotation_link.cpp -- callee of APawn::physicsRotation, linked in as context
//
// AActor::fixedTurn has the body of the recorded unit in
// actor/actor_physics_find_slope_rotation.cpp.
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#include "pawn_physics_rotation.h"

// AActor::fixedTurn (0x12b210)
__declspec(noinline) INT AActor::fixedTurn(INT current, INT desired, INT deltaRate)
{
    INT result = current & 65535;
    if (deltaRate == 0)
        return result;
    current = result;
    desired = desired & 65535;

    if (bFixedRotationDir)
    {
        if (bRotateToDesired)
        {
            if (deltaRate > 0)
            {
                if (current > desired)
                    desired += 65536;
                result += Min(deltaRate, desired - current);
            }
            else
            {
                if (current < desired)
                    current += 65536;
                result += Max(deltaRate, desired - current);
            }
        }
        else
            result += deltaRate;
    }
    else if (bRotateToDesired)
    {
        if (current > desired)
        {
            if (current - desired < 32768)
                result -= Min(current - desired, Abs(deltaRate));
            else
                result += Min(desired + 65536 - current, Abs(deltaRate));
        }
        else
        {
            if (desired - current < 32768)
                result += Min(desired - current, Abs(deltaRate));
            else
                result -= Min(current + 65536 - desired, Abs(deltaRate));
        }
    }
    return (result & 65535);
}
