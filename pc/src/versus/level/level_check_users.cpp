// level_check_users.cpp -- calls that hold the level's checks to the ordinary convention
#include "../collision/level_collision_layout.h"

void Escape(void *);

void LevelLineCheckUser(ULevel *Level, AActor *Actor, const FVector *V, DWORD TraceFlags,
                        FCheckResult *Hit)
{
    if (Level->SingleLineCheck(*Hit, Actor, V[0], V[1], TraceFlags, V[2]))
        Escape(0);
}
