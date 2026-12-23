// pawn_hand_pipe_level_users.cpp -- ordinary callers of the level's move and line check,
// linked in as context
//
// Compiled without /GL, so the link keeps the functions on the ordinary member convention.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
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
#include "pawn_hand_pipe_layout.h"

void UseLevel(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
              FCheckResult &Hit)
{
    Level->MoveActor(Actor, Delta, Rotation, Hit);
    Level->SingleLineCheck(Hit, Actor, Delta, Delta, 1, Delta);
}
