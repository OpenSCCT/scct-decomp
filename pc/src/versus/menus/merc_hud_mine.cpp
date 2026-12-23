// merc_hud_mine.cpp -- the mercenary's HUD page: his mines

#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../game/sbase_classes.h"

// MercHud::UpdateMineChoices
void MercHud::UpdateMineChoices()
{
    ASGadMultiMinesLauncher *Mines = static_cast<ASGadMultiMinesLauncher *>(Controller->SBPawn->SelectedGadget);
    for (INT i = 0; i < 5; ++i) {
        if (i < Mines->NbIT) {
            if (!MineLabels(i)->Visible)
                MineLabels(i)->Visible = 1;
            static_cast<MgmText *>(MineLabels(i)->Content)->SetText(const_cast<TCHAR *>(*Mines->MineName[i]));
            MgmTextKeyframe *Key = static_cast<MgmTextKeyframe *>(MineLabels(i)->Content->Keyframe);
            if (i == Mines->iCurrentMineType) {
                MgmPoint Position;
                Key->GetPosition(Position);
                Position.X -= 16;
                MineButtonImage->SetPosition(Position);
            }
            if (!Mines->CanUse[i] && i < Mines->NbIT - 1)
                Key->TextColor = 0x80808080;
            else
                Key->TextColor = (i == Mines->iCurrentMineType) ? 0xffffffff : 0xffc8c8c8;
        } else if (MineLabels(i)->Visible) {
            MineLabels(i)->Visible = 0;
        }
    }
}
