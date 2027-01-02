// pawn_foot_views.h -- methods of APawn about the feet that pawns.h does not have yet
#ifndef CAMPAIGN_ACTOR_PAWN_FOOT_VIEWS_H
#define CAMPAIGN_ACTOR_PAWN_FOOT_VIEWS_H

#include "pawns.h"

// VIEW: part of APawn, to be joined with pawns.h. The names are invented.
class APawnFeet : public APawn {
public:
    void StopFootFade();        // 0x1799d0
    UBOOL IsFootFadeDone();     // 0x179a00
    void UpdateFootFade(FLOAT DeltaTime);       // 0x17f930
    void ValidateFeetIK(UBOOL bOnGround);       // 0x1805d0, the name is that of the native
};

#endif // CAMPAIGN_ACTOR_PAWN_FOOT_VIEWS_H
