// level_trace_users.cpp -- an ordinary caller of ULevel::SingleLineCheck, linked in as context
#include "../game/pawn/pawn_physics_layout.h"

// UseLevelTrace
void UseLevelTrace(ULevel *Level, FCheckResult &Hit, AActor *Actor, const FVector &End,
                   const FVector &Start, const FVector &Extent)
{
    Level->SingleLineCheck(Hit, Actor, End, Start, 0, Extent);
}
