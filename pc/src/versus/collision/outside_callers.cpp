// outside_callers.cpp --

#include "../game/pawn/pawn_physics_layout.h"

// UseCheckResult
void UseCheckResult(FCheckResult &Hit)
{
    FCheckResult Next(1.f, &Hit);
    Hit = Next;
}

// UseLevelTrace
void UseLevelTrace(ULevel *Level, FCheckResult &Hit, AActor *Actor, const FVector &End,
                   const FVector &Start, const FVector &Extent)
{
    Level->SingleLineCheck(Hit, Actor, End, Start, 0, Extent);
}
