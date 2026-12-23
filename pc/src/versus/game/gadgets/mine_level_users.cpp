// mine_level_users.cpp -- ordinary callers of ULevel::SingleLineCheck and UObject::IsA,
// linked in as context
//
// Compiled without /GL, so the link keeps the functions on the ordinary member convention.
#include "../mission/mission_types.h"

void UseLevelTrace(ULevel *Level, FCheckResult &Hit, AActor *Actor, const FVector &End,
                   const FVector &Start, const FVector &Extent)
{
    Level->SingleLineCheck(Hit, Actor, End, Start, 0, Extent);
}

UBOOL UseIsA(const UObject *Object, UClass *Base)
{
    return Object->IsA(Base);
}
