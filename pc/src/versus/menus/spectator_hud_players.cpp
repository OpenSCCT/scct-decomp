// spectator_hud_players.cpp -- The spectator scoreboard shows spies, mercenaries, then spectators.
#include "../build.h"
#include "../engine/stats_arrays.h"
#include "../game/pawn/pawn_action_events.h"
#include "../actor/game_replication_info.h"
#include "mgm_hud_pages.h"
#include "../game/hud/hud_objective_types.h"
#include "../magma/files.h"
#include "../magma/children.h"
#include "../magma/contents.h"
#include "mgm_localize.h"

TCHAR *IntToString(INT Value);
TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// SpectatorHudPage::UpdateConnectedPlayers
void SpectatorHudPage::UpdateConnectedPlayers()
{
    if (Hud && Hud->bShowConnectedPlayers) {
        ConnectedPlayers->SetVisible(1, 1);
        INT Row = 0;
        AGameReplicationInfo *Game = Controller->GameReplicationInfo;
        for (INT Index = 0; Index < Game->PRIArray.Num(); ++Index) {
            APlayerReplicationInfo *Player = Game->PRIArray(Index);
            if (!Player->bOnlySpectator && Player->Team->TeamIndex == 0) {
                PlayerText[Row]->SetText(*Player->PlayerName);
                if (Player->NumLives < 100)
                    appStrcpy(LivesLabels[Row], IntToString(Player->NumLives));
                else
                    appStrcpy(LivesLabels[Row], LocalizeMgm(NAME_Inifite_Short));
                LivesText[Row]->SetText(LivesLabels[Row]);

                if (Controller->GameReplicationInfo->GameMode == GM_DeathMatch)
                    appSprintf(ObjectiveLabels[Row], IntToString(Player->Kills));
                else
                    appSprintf(ObjectiveLabels[Row], IntToString(Player->iNbObjectivesTaken));
                ObjectiveText[Row]->SetText(ObjectiveLabels[Row]);
                MercIcons[Row]->Visible = 0;
                SpectatorIcons[Row]->Visible = 0;
                ++Row;
            }
        }
        for (INT Index = 0; Index < Game->PRIArray.Num(); ++Index) {
            APlayerReplicationInfo *Player = Game->PRIArray(Index);
            if (!Player->bOnlySpectator && Player->Team->TeamIndex == 1) {
                PlayerText[Row]->SetText(*Player->PlayerName);
                if (Player->NumLives < 100)
                    appStrcpy(LivesLabels[Row], IntToString(Player->NumLives));
                else
                    appStrcpy(LivesLabels[Row], LocalizeMgm(NAME_Inifite_Short));
                LivesText[Row]->SetText(LivesLabels[Row]);
                appSprintf(ObjectiveLabels[Row], IntToString(Player->Kills));
                ObjectiveText[Row]->SetText(ObjectiveLabels[Row]);
                SpyIcons[Row]->Visible = 0;
                SpectatorIcons[Row]->Visible = 0;
                ++Row;
            }
        }
        for (INT Index = 0; Index < Game->PRIArray.Num(); ++Index) {
            APlayerReplicationInfo *Player = Game->PRIArray(Index);
            if (Player->bOnlySpectator
                && ((Game->ServerOnly && !Player->bIAmServer) || !Game->ServerOnly)) {
                PlayerText[Row]->SetText(*Player->PlayerName);
                ObjectiveChildren[Row]->Visible = 0;
                LivesChildren[Row]->Visible = 0;
                SpyIcons[Row]->Visible = 0;
                MercIcons[Row]->Visible = 0;
                ++Row;
            }
        }
        for (; Row < 4; ++Row) {
            PlayerChildren[Row]->Visible = 0;
            ObjectiveChildren[Row]->Visible = 0;
            LivesChildren[Row]->Visible = 0;
            SpyIcons[Row]->Visible = 0;
            MercIcons[Row]->Visible = 0;
            SpectatorIcons[Row]->Visible = 0;
        }
    } else if (ConnectedPlayers->Visible) {
        ConnectedPlayers->SetVisible(0, 1);
    }
}
