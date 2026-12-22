// versus_player_profile_gadget_icon.cpp -- the script event that names a gadget's icon
#include "versus_hud_actor_types.h"

// SBase.SPlayerProfile
class USPlayerProfile : public UObject {
public:
    FString eventGetIcoGadgetInCurrentTeam(INT Index, ASPlayerController *Controller);
};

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
