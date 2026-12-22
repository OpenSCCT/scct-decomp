// versus_pawn_math_users.cpp -- ordinary callers of two core math members, linked in as context
//
// Compiled without /GL, so the link keeps the functions on the ordinary member convention.
#include "versus_pawn_physics_layout.h"

void UsePawnMath(FVector &Vector, FCoords &Coords, const FRotator &Rotation)
{
    Vector.Normalize();
    Coords = Coords / Rotation;
}
