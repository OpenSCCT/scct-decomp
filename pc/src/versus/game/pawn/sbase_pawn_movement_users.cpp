// sbase_pawn_movement_users.cpp -- ordinary callers, compiled without /GL as link context
//
// Never a unit of its own. Retail reaches these functions from objects outside the link-time code
// generation too, so they keep the ordinary conventions there.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "sbase_pawn_movement_layout.h"

UBOOL UseMovementCallees(const UObject *Object, UClass *Class, FVector *Direction,
                         FRotator &Rotation)
{
    *Direction = Rotation.Vector();
    return Object->IsA(Class);
}
