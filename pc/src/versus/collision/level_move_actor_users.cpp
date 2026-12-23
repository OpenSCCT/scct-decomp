// level_move_actor_users.cpp -- a caller of the axis system operators outside the link's reach
#define VERSUS_ROTATOR_EQUAL_CALLED   // the original calls the copy out of line
#include "level_collision_layout.h"

// TurnBack
FCoords TurnBack(const FCoords &Coords, const FRotator &Rot)
{
    return Coords / Rot;
}
