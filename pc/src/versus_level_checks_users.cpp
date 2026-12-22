// versus_level_checks_users.cpp -- ordinary callers of ULevel's move functions, linked in as context
//
// Compiled without /GL, so the link keeps the functions on the ordinary member convention.
#include "versus_pawn_physics_layout.h"

void UseLevelChecks(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
                    FCheckResult &Hit)
{
    Level->MoveActor(Actor, Delta, Rotation, Hit);
    Level->FarMoveActor(Actor, Delta, 0, 0, 0);
}
