// player_profile_gadget_icon.cpp -- the script event that names a gadget's icon
#include "../game/hud/hud_actor_types.h"

#include "../game/mission/player_profile_class.h"

struct USPlayerProfile_eventGetIcoGadgetInCurrentTeam_Parms {
    INT Index;
    ASPlayerController *Controller;
    FString ReturnValue;
};

// USPlayerProfile::eventGetIcoGadgetInCurrentTeam
FString USPlayerProfile::eventGetIcoGadgetInCurrentTeam(INT Index, ASPlayerController *Controller)
{
    USPlayerProfile_eventGetIcoGadgetInCurrentTeam_Parms Parms;
    Parms.Index = Index;
    Parms.Controller = Controller;
    ProcessEvent(FindFunctionChecked(NAME_GetIcoGadgetInCurrentTeam, 0), &Parms, 0);
    return Parms.ReturnValue;
}
