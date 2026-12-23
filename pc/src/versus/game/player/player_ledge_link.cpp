// player_ledge_link.cpp -- the check for a ledge, linked in as context
//
// Never a unit of its own. The caller, SBase.SPlayerController.CheckArmsZone, passes its
// arguments in registers because this body is linked with it. The body is the recorded one
// (0x1a4420), built here with the types of its siblings, whose link context it shares.
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// The recorded file finds its own types already declared.
#define VERSUS_GAME_PLAYER_SPLAYER_LEDGE_LAYOUT_H

// FAKEMATCH: the originals are the events ASPlayerController::eventAutoFeetLedge (0x1b2e20),
// eventWaistLedge (0x1b2df0) and eventLedge (0x1b2dd0)
__declspec(noinline) void RaiseAutoFeetLedge(ASPlayerController *Player)
{
    Player->ProcessEvent(Player->FindFunctionChecked(NAME_AutoFeetLedge, 0), 0, 0);
}

__declspec(noinline) void RaiseWaistLedge(ASPlayerController *Player, UBOOL bStanding)
{
    UBOOL Parms = bStanding;
    Player->ProcessEvent(Player->FindFunctionChecked(NAME_WaistLedge, 0), &Parms, 0);
}

__declspec(noinline) void RaiseLedge(ASPlayerController *Player)
{
    Player->ProcessEvent(Player->FindFunctionChecked(NAME_Ledge, 0), 0, 0);
}
#define eventAutoFeetLedge() RaiseAutoFeetLedge(this)
#define eventWaistLedge(bStanding) RaiseWaistLedge(this, bStanding)
#define eventLedge() RaiseLedge(this)

#include "arms_ledge.cpp"
