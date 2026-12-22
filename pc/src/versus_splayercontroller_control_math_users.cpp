// versus_splayercontroller_control_math_users.cpp -- ordinary callers of the math bodies
//
// Link context, not a unit, compiled without /GL: the calls keep the bodies in the two files
// versus_splayercontroller_control_math_link.cpp and _coords_link.cpp in their ordinary calling
// convention.
#include "versus_splayercontroller_control_layout.h"

void Users_ControlMath(FVector *Vectors, FRotator *Turns, FCoords *Coords)
{
    Vectors[0].Normalize();
    Vectors[1] = Turns[0].Vector();
    Coords[0] = Coords[1] / Turns[1];
    Coords[1] /= Turns[2];
}
