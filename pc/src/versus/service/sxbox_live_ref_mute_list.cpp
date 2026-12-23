// sxbox_live_ref_mute_list.cpp -- the PC build keeps no list of muted players
#include "../game/player/splayer_moves.h"
#include "../core/containers.h"

#include "sxbox_live_ref.h"

// SBase.SXBoxLiveRef.MuteListCheck: does nothing with the player's two part identifier.
void USXBoxLiveRef::execMuteListCheck(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(IdLow);
    P_GET_INT(IdHigh);
    P_FINISH;
}

// Scaffolding for the link, not part of the unit.
typedef void (USXBoxLiveRef::*LiveNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(LiveNative);
void Driver_MuteList()
{
    EscapeNative(&USXBoxLiveRef::execMuteListCheck);
}
