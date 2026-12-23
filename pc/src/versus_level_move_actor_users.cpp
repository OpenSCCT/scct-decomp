// versus_level_move_actor_users.cpp -- a caller of the axis system operators outside the link's reach
//
// Not a reconstruction and never a unit. FCoords::operator/ (0x411a0) keeps the standard calling
// convention in retail, as a function has that an object compiled without /GL calls.
#define VERSUS_ROTATOR_ADD_TO_CALLED   // retail calls the copy out of line
#define VERSUS_ROTATOR_EQUAL_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "versus_level_collision_layout.h"

FCoords TurnBack(const FCoords &Coords, const FRotator &Rot)
{
    return Coords / Rot;
}
