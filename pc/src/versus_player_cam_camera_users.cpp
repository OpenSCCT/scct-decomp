// versus_player_cam_camera_users.cpp -- ordinary callers of the camera's helpers, linked in as
// context
//
// Never a unit of its own. Compiled without /GL, so the link keeps these functions on the calling
// conventions their declarations give, as in retail.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"
#include "versus_player_cam_level.h"

void UseRotatorVector(FRotator *Rotations, FVector *Directions)
{
    Directions[0] = Rotations[0].Vector();
    Directions[1] = Rotations[1].Vector();
}

void UseInterpConstantTo(FLOAT *Values)
{
    Values[0] = FInterpConstantTo(Values[1], Values[2], Values[3], Values[4]);
}
