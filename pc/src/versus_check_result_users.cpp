// versus_check_result_users.cpp -- ordinary callers of the level's moves and traces, linked in as
// context
//
// Never a unit of its own. Compiled without /GL, so the link keeps these functions on the calling
// conventions their classes declare, as in retail.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_level.h"

void UseLevel(ULevel *Level, AActor *Actor, const FVector &V, const FRotator &Rotation,
              FCheckResult &Hit, FLOAT Time)
{
    Hit = FCheckResult(Time, &Hit);
    Level->MoveActor(Actor, V, Rotation, Hit, 0, 0, 0, 0, 0);
    Level->FarMoveActor(Actor, V, 0, 0, 0);
    Level->SingleLineCheck(Hit, Actor, V, V, 0, V);
}
