// versus_pawn_pipe_climb_level_users.cpp -- ordinary caller of ULevel::SingleLineCheck, linked in as
// context
//
// Compiled without /GL, so the link keeps the function on the ordinary member convention.
#include "versus_pawn_pipe_climb_layout.h"

void UseLineCheck(ULevel *Level, AActor *Actor, const FVector *Points, FCheckResult &Hit)
{
    Level->SingleLineCheck(Hit, Actor, Points[0], Points[1], 0, Points[2]);
}
