// versus_hud_interaction_events.cpp -- script events the HUD asks before it opens a page
#include "versus_hud_actor_types.h"

// The script functions take nothing and return one flag.
struct ReturnFlagParms {
    UBOOL ReturnValue;
};

// ASPlayerController::eventCanInteract
UBOOL ASPlayerController::eventCanInteract()
{
    ReturnFlagParms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CanInteract, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASHud::eventIsInCamNetwork
UBOOL ASHud::eventIsInCamNetwork()
{
    ReturnFlagParms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_IsInCamNetwork, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// ASHud::eventIsInSticky
UBOOL ASHud::eventIsInSticky()
{
    ReturnFlagParms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_IsInSticky, 0), &Parms, 0);
    return Parms.ReturnValue;
}
