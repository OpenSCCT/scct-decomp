// check_result_users.cpp -- ordinary callers of the level's moves and traces, linked in as
// context
#include "../game/camera/level.h"

// UseLevel
void UseLevel(ULevel *Level, AActor *Actor, const FVector &V, const FRotator &Rotation,
              FCheckResult &Hit, FLOAT Time)
{
    Hit = FCheckResult(Time, &Hit);
    Level->MoveActor(Actor, V, Rotation, Hit, 0, 0, 0, 0, 0);
    Level->FarMoveActor(Actor, V, 0, 0, 0);
    Level->SingleLineCheck(Hit, Actor, V, V, 0, V);
}
