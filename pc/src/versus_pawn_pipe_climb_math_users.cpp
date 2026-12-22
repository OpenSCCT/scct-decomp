// versus_pawn_pipe_climb_math_users.cpp -- ordinary callers of core library functions and of the check
// result constructor, linked in as context
//
// Compiled without /GL, so the link keeps the functions on the ordinary member convention.
#include "versus_pawn_pipe_climb_layout.h"

void UsePipeMath(FVector &Vector, FCoords &Coords, FRotator &Rotation, FCheckResult &Hit)
{
    FCheckResult Next(1.f, &Hit);
    Hit = Next;
    Vector = Vector - Rotation.Vector();
    Vector = Vector.TransformPointBy(Coords);
    Coords = Coords / Rotation;
}
