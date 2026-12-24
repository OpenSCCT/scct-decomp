// coop_alt_comm_sync_methods.cpp -- AECoopAltCommSync: two players agree on an action
#include "../../actor/controllers.h"
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../player/coop_player_controller.h"
#include "coop_alt_comm_sync.h"
#include "coop_exit_interaction.h"
#include "coop_interact_object.h"
#include "interaction_manager.h"

// AECoopAltCommSync::GetDescription: overrides the function of AEInteractObject.
void AECoopAltCommSync::GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"AltComm", L"Localization\\HUD", 0, 0, 1));
}
