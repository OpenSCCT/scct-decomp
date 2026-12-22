// versus_splayer_mate_users.cpp -- ordinary callers of the inline vector math, linked in as context
//
// Never a unit of its own. Built without /GL, so these functions keep the calling conventions
// their classes declare, as in retail.
#include "versus_splayer_mate_layout.h"

#pragma inline_depth(0)

void Users_mate(FVector *V, FRotator *R)
{
    V[0] = V[1] - V[2];
    V[3] = 2.0f * V[4];
    V[5] = R->Vector();
    V[6] = -V[7];
    V[8].Normalize();
}

BYTE UseMate(ASPlayerController *Player, AActor *Mate)
{
    return Player->CheckIfCanInteractWithMate(Mate, 0);
}
