// coords_over_rotator_users.cpp -- an ordinary caller of FCoords::operator/ for the link
//
// Never a unit of its own.
#include "core_math.h"

void UseCoordsOverRotator(FCoords *Coords, const FRotator &Rotation)
{
    Coords[1] = Coords[0] / Rotation;
}
