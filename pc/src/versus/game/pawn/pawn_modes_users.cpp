// pawn_modes_users.cpp -- ordinary callers of the level queries, linked in as context
//
// Never a unit of its own. Compiled without /GL, so the link keeps these functions on the calling
// conventions their classes declare, as in retail.
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"

void UseLevel(ULevel *Level, AActor *Actor, const FVector &Delta, const FRotator &Rotation,
              FCheckResult &Hit)
{
    Level->MoveActor(Actor, Delta, Rotation, Hit);
}
