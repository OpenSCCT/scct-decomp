// versus_pawn_ledge_users.cpp -- ordinary callers of the inline vector math, linked in as context
//
// Never a unit of its own. Built without /GL, so these functions keep the calling conventions
// their classes declare, as in retail.
#include "versus_pawn_ledge_layout.h"

#pragma inline_depth(0)

void UseLedgeMath(FVector *V, UBOOL *Flags, FLOAT Scale)
{
    V[0] = V[1] - V[2];
    V[3] = V[4] * Scale;
    Flags[0] = V[5].IsZero();
}
