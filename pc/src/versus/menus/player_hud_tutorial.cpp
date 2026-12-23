// player_hud_tutorial.cpp -- the player's HUD page: the messages of the tutorial

#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../game/pawn/pawn_action_events.h"
#include "../render/scene_level_types.h"
#include "../game/hud/hud_objective_types.h"
#include "mgm_hud_context.h"

INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// MgmPlayerHud::UpdateTutorialMessage
void MgmPlayerHud::UpdateTutorialMessage()
{
    if (Hud->sTutoMap.Len() >= 4 &&
        GetMgmPlayerController()->GetLevel()->GetLevelInfo()->NetMode == NM_Standalone) {
        // The x86 variadic call passes the FString by value. Its first word supplies the %s buffer.
        appSprintf(TutorialLabel, L"%s", Hud->sTutoMap);
        if (!TutorialMessage->Visible) {
            TutorialMessage->SetVisible(1, 1);
            TutorialMessage->SetTime(0, 1);
            TutorialMessage->SetPlaying(1);
        }
    } else {
        appSprintf(TutorialLabel, L"");
        if (TutorialMessage->Visible)
            TutorialMessage->SetVisible(0, 1);
    }
    TutorialMessageText->SetText(TutorialLabel);
}
