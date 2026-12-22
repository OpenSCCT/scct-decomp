// versus_pawn_modes_users.cpp -- ordinary callers of the level queries, linked in as context
//
// Never a unit of its own. Compiled without /GL, so the link keeps these functions on the calling
// conventions their classes declare, as in retail.
#include "versus_pawn_modes_layout.h"

void UseLevel(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
              FCheckResult &Hit)
{
    Level->MoveActor(Actor, Delta, Rotation, Hit);
}
