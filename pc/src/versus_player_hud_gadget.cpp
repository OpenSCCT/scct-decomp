// versus_player_hud_gadget.cpp -- the selected gadget's icon, name and number of charges
#include "versus_hud_page_actors.h"
#include "versus_player_hud_classes.h"

// MgmPlayerHud::UpdateGadget
void MgmPlayerHud::UpdateGadget()
{
    ASTeamInfo *Team = static_cast<ASTeamInfo *>(Controller->PlayerReplicationInfo->Team);
    if (Team && Team->iNBGadgets > 0) {
        if (Pawn && Pawn->SelectedGadget && Pawn->Health > 0) {
            FindMgmChild(Gadget, "Gadget")->Visible = 1;
            appStrcpy(GadgetNameLabel, *Pawn->SelectedGadget->ItemName);
            GadgetName->SetText(GadgetNameLabel);
            if (Pawn->SelectedGadget->Charge < 0) {
                appSprintf(GadgetNumberLabel, L"");
                GadgetNumber->SetText(GadgetNumberLabel);
            } else {
                appStrcpy(GadgetNumberLabel, IntToString(Pawn->SelectedGadget->Charge));
                GadgetNumber->SetText(GadgetNumberLabel);
            }
            if (Pawn->SelectedGadget->MagmaIconName.Num())
                GadgetIcon->SetMaterial(
                    FindMgmMaterial(Options, appToAnsi(*Pawn->SelectedGadget->MagmaIconName, 0)));
            if (!Gadget->Visible)
                Gadget->SetVisible(1, 1);
        }
    } else {
        Gadget->SetVisible(0, 1);
    }
}
