// outside_callers.cpp --

#include "../collision/level_collision_layout.h"

void Escape(void *);

void LevelLineCheckUser(ULevel *Level, AActor *Actor, const FVector *V, DWORD TraceFlags,
                        FCheckResult *Hit)
{
    if (Level->SingleLineCheck(*Hit, Actor, V[0], V[1], TraceFlags, V[2]))
        Escape(0);
}
