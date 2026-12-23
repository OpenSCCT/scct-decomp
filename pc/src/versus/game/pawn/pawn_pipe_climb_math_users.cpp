// pawn_pipe_climb_math_users.cpp -- ordinary callers of core library functions and of the check
// result constructor, linked in as context
//
// Compiled without /GL, so the link keeps the functions on the ordinary member convention.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_NEGATE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SCALE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "pawn_pipe_climb_layout.h"

void UsePipeMath(FVector &Vector, FCoords &Coords, FRotator &Rotation, FCheckResult &Hit)
{
    FCheckResult Next(1.f, &Hit);
    Hit = Next;
    Vector = Vector - Rotation.Vector();
    Vector = Vector.TransformPointBy(Coords);
    Coords = Coords / Rotation;
}
