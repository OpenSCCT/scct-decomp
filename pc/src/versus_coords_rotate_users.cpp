// versus_coords_rotate_users.cpp -- an ordinary caller of FCoords::operator/, linked in as context
//
// Never a unit of its own. Compiled without /GL, so the link keeps the operator on the calling
// convention its class declares, as in retail.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

void UseCoordsRotate(FCoords *Coords, const FRotator &Rotation)
{
    Coords[1] = Coords[0] / Rotation;
}
