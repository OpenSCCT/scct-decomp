// versus_pawn_hand_pipe_level_users.cpp -- ordinary callers of the level's move and line check,
// linked in as context
//
// Compiled without /GL, so the link keeps the functions on the ordinary member convention.
#include "versus_pawn_hand_pipe_layout.h"

void UseLevel(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
              FCheckResult &Hit)
{
    Level->MoveActor(Actor, Delta, Rotation, Hit);
    Level->SingleLineCheck(Hit, Actor, Delta, Delta, 1, Delta);
}
