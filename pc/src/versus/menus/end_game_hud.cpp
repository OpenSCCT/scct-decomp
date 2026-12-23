// end_game_hud.cpp -- the page shown when a match has ended
#include "../build.h"
#include "../core/ansi_fstring.h"
#include "mgm_hud_pages.h"
#include "../game/pawn/pawn_action_events.h"
#include "../engine/viewport_types.h"
#include "../actor/game_replication_info.h"
#include "../game/mission/persistent_data.h"
#include "mgm_hud_context.h"
#include "../magma/files.h"
#include "../magma/children.h"

// EndGameHudPage::OnTick
bool EndGameHudPage::OnTick(MgmPage *Shown, FLOAT DeltaSeconds)
{
    INT NumTut = 0, NumTeam = 0;
    if (GetMgmViewport() && GetMgmViewport()->Actor) {
        Controller = static_cast<ASPlayerController *>(GetMgmPlayerController());
        if (GetMgmPersistentData()->eventCurLevelIsTutorial(NumTut, NumTeam)) {
            if (!Finish->Visible) {
                Finish->SetVisible(1, 1);
                Finish->SetFrame(0, 1);
                Finish->SetPlaying(1);
                YouWin->SetVisible(0, 1);
                YouLose->SetVisible(0, 1);
                FinishSpectator->SetVisible(0, 1);
            }
        } else if (GetMgmGameReplicationInfo()->WinningTeam != 255 && Controller->PlayerReplicationInfo->Team) {
            if (Controller->PlayerReplicationInfo->Team->TeamIndex == GetMgmGameReplicationInfo()->WinningTeam) {
                if (!YouWin->Visible) {
                    YouWin->SetVisible(1, 1);
                    YouWin->SetFrame(0, 1);
                    YouWin->SetPlaying(1);
                    YouLose->SetVisible(0, 1);
                    Finish->SetVisible(0, 1);
                    FinishSpectator->SetVisible(0, 1);
                }
            } else if (!YouLose->Visible) {
                YouLose->SetVisible(1, 1);
                YouLose->SetFrame(0, 1);
                YouLose->SetPlaying(1);
                YouWin->SetVisible(0, 1);
                Finish->SetVisible(0, 1);
                FinishSpectator->SetVisible(0, 1);
            }
        }
    } else if (!FinishSpectator->Visible) {
        FinishSpectator->SetVisible(1, 1);
        FinishSpectator->SetTime(0, 1);
        FinishSpectator->SetPlaying(1);
        YouWin->SetVisible(0, 1);
        YouLose->SetVisible(0, 1);
        Finish->SetVisible(0, 1);
    }
    return false;
}

// EndGameHudPage::EndGameHudPage
EndGameHudPage::EndGameHudPage() : MgmHudPage("Hud", "P_EndGame")
{
}
