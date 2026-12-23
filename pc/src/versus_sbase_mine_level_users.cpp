// versus_sbase_mine_level_users.cpp -- an ordinary caller of ULevel::SingleLineCheck, linked in as
// context
//
// Compiled without /GL, so the link keeps the function on the ordinary member convention.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_mission_types.h"

void UseLevelTrace(ULevel *Level, FCheckResult &Hit, AActor *Actor, const FVector &End,
                   const FVector &Start, const FVector &Extent)
{
    Level->SingleLineCheck(Hit, Actor, End, Start, 0, Extent);
}
