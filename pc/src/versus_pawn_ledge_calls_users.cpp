// versus_pawn_ledge_calls_users.cpp -- ordinary callers of what the ledge movement calls, linked in
// as context
//
// Built without /GL, so these functions keep the calling conventions their classes declare.
#include "versus_pawn_ledge_layout.h"

void UseLedgeCalls(FVector *V, UBOOL *Flags, const FCoords &Coords, ULevel *Level,
                   FCheckResult &Hit)
{
    Flags[0] = V[0].IsNearlyZero();
    V[1] = V[2].TransformPointBy(Coords);
    Flags[1] = Level->SingleLineCheck(Hit, 0, V[3], V[4], 0, V[5]);
}
