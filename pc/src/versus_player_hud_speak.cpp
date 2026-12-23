// versus_player_hud_speak.cpp -- the prompt to talk to a player nearby
#include "versus_hud_page_actors.h"
#include "versus_player_hud_classes.h"
#include "versus_mgm_bindings.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline DOUBLE appSqrt(DOUBLE Value)
{
    return sqrt(Value);
}

// MgmPlayerHud::UpdateSpeak
void MgmPlayerHud::UpdateSpeak()
{
    bool bNear = false;
    for (INT i = 0; i < Controller->GetLevel()->Pawns.Num(); i++) {
        ASBasePawn *Other = static_cast<ASBasePawn *>(Controller->GetLevel()->Pawns(i));
        if (Other && Other->Health > 0 && Other->SPawnType != Controller->SPawnType &&
            Controller->Pawn && Other->bLyingOnGround &&
            (Other->Location - Pawn->Location).Size() < Controller->fDistToTalkWhenOnGround) {
            bNear = true;
            break;
        }
    }
    if (!Controller->CanTalkToGuy() && !Controller->CanListenSpyBulletedGuy() && !bNear) {
        if (Speak->Visible)
            Speak->SetVisible(0, 1);
        return;
    }
    if (!Controller->CanTalkToGuy() && !bNear)
        SpeakText->SetText(LocalizeMgm(NAME_TextChat2, NAME_HUD));
    else
        SpeakText->SetText(LocalizeMgm(NAME_TextChat1, NAME_HUD));
    if (!Speak->Visible) {
        Speak->SetVisible(1, 1);
        HideMgmChild(Speak, "Element1");
        HideMgmChild(Speak, "Element2");
        HideMgmChild(Speak, "Element3");
        HideMgmChild(Speak, "Element4");
        Speak->SetTime(0, 1);
        Speak->SetPlaying(1);
    }
}
