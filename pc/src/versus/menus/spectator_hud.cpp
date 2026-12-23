// spectator_hud.cpp -- the page of a spectator
#include "../build.h"
#include "../core/ansi_fstring.h"
#include "mgm_hud_pages.h"
#include "../engine/stats_arrays.h"
#include "../game/pawn/pawn_action_events.h"
#include "../actor/game_replication_info.h"
#include "../game/hud/hud_objective_types.h"
#include "../magma/files.h"
#include "../magma/children.h"
#include "../magma/contents.h"
#include "mgm_localize.h"
#include "../game/mission/persistent_data.h"
#include "mgm_hud_context.h"
#include "mgm_bindings.h"

TCHAR *IntToString(INT Value);
TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// SpectatorHudPage::InitResources
void SpectatorHudPage::InitResources()
{
    Controller = GetMgmPlayerController();
    BindMgmArea(Spectator, Package, "A_Spectator");
    NoRespawn = FindMgmChild(Spectator, "textNoRespawnLeft");
    NoRespawn->Visible = 0;
    RespawnCountdown = FindMgmChild(Spectator, "textRespawnInTime");
    RespawnCountdown->Visible = 0;
    RespawnTime = FindMgmChild(Spectator, "textRespawnTime");
    RespawnTime->Visible = 0;
    TeamLives = FindMgmChild(Spectator, "textTeamLives");
    NumTeamLives = FindMgmChild(Spectator, "textNbTeamLives");
    Watching = FindMgmChild(Spectator, "textWatching");
    NumDeaths = FindMgmChild(Spectator, "textNbDeaths");
    Deaths = FindMgmChild(Spectator, "textDeaths");
    Watching->Visible = 0;
    SpyLivesSuddenDeath = FindMgmChild(Spectator, "textSpyLivesSD");
    MercLivesSuddenDeath = FindMgmChild(Spectator, "textMercLivesSD");

    appSprintf(RespawnLabel, L"");
    appSprintf(ObjectivesLabel, L"");
    appSprintf(TeamLivesLabel, L"");
    appSprintf(RemainingTimeLabel, L"");
    appSprintf(DeathsLabel, L"");
    appSprintf(WatchedPlayerLabel, L"");
    appSprintf(TipLabel, L"");

    FindMgmChild(Spectator, "bouton01")->Visible = 0;
    FindMgmChild(Spectator, "bouton02")->Visible = 0;
    static_cast<MgmText *>(RespawnTime->Content)->SetText(RespawnLabel);
    static_cast<MgmText *>(FindMgmChild(Spectator, "textNbObjectives")->Content)->SetText(ObjectivesLabel);
    static_cast<MgmText *>(NumTeamLives->Content)->SetText(TeamLivesLabel);
    static_cast<MgmText *>(FindMgmChild(Spectator, "textNbRemainingTime")->Content)->SetText(RemainingTimeLabel);
    static_cast<MgmText *>(FindMgmChild(Spectator, "textNbDeaths")->Content)->SetText(DeathsLabel);
    static_cast<MgmText *>(FindMgmChild(Spectator, "textPlayerWatched")->Content)->SetText(WatchedPlayerLabel);
    static_cast<MgmText *>(FindMgmChild(Spectator, "textTip")->Content)->SetText(TipLabel);

    {
        INT NumTut, NumTeam;
        if (GetMgmPersistentData()->eventCurLevelIsTutorial(NumTut, NumTeam)) {
            Tutorial = 1;
            Page->SetVisible(0, 1);
        } else {
            Tutorial = 0;
            Page->SetVisible(1, 1);
        }
    }

    BindMgmArea(ConnectedPlayers, Package, "A_PCConnectedPlayers");
    PlayerChildren[0] = FindMgmChild(ConnectedPlayers, "PCTextPlayer1");
    PlayerChildren[1] = FindMgmChild(ConnectedPlayers, "PCTextPlayer2");
    PlayerChildren[2] = FindMgmChild(ConnectedPlayers, "PCTextPlayer3");
    PlayerChildren[3] = FindMgmChild(ConnectedPlayers, "PCTextPlayer4");
    ObjectiveChildren[0] = FindMgmChild(ConnectedPlayers, "PCText_ObjOrKills1");
    ObjectiveChildren[1] = FindMgmChild(ConnectedPlayers, "PCText_ObjOrKills2");
    ObjectiveChildren[2] = FindMgmChild(ConnectedPlayers, "PCText_ObjOrKills3");
    ObjectiveChildren[3] = FindMgmChild(ConnectedPlayers, "PCText_ObjOrKills4");
    LivesChildren[0] = FindMgmChild(ConnectedPlayers, "PCText_Lives1");
    LivesChildren[1] = FindMgmChild(ConnectedPlayers, "PCText_Lives2");
    LivesChildren[2] = FindMgmChild(ConnectedPlayers, "PCText_Lives3");
    LivesChildren[3] = FindMgmChild(ConnectedPlayers, "PCText_Lives4");

    for (INT i = 0; i < 4; ++i) {
        PlayerText[i] = static_cast<MgmText *>(PlayerChildren[i]->Content);
        ObjectiveText[i] = static_cast<MgmText *>(ObjectiveChildren[i]->Content);
        LivesText[i] = static_cast<MgmText *>(LivesChildren[i]->Content);
        appSprintf(LivesLabels[i], L"");
        appSprintf(ObjectiveLabels[i], L"");
        ObjectiveText[i]->SetText(ObjectiveLabels[i]);
        LivesText[i]->SetText(LivesLabels[i]);
    }

    SpyIcons[0] = FindMgmChild(ConnectedPlayers, "IcoSpy1");
    SpyIcons[1] = FindMgmChild(ConnectedPlayers, "IcoSpy2");
    SpyIcons[2] = FindMgmChild(ConnectedPlayers, "IcoSpy3");
    SpyIcons[3] = FindMgmChild(ConnectedPlayers, "IcoSpy4");
    MercIcons[0] = FindMgmChild(ConnectedPlayers, "IcoMerc1");
    MercIcons[1] = FindMgmChild(ConnectedPlayers, "IcoMerc2");
    MercIcons[2] = FindMgmChild(ConnectedPlayers, "IcoMerc3");
    MercIcons[3] = FindMgmChild(ConnectedPlayers, "IcoMerc4");
    SpectatorIcons[0] = FindMgmChild(ConnectedPlayers, "IcoSpectator1");
    SpectatorIcons[1] = FindMgmChild(ConnectedPlayers, "IcoSpectator2");
    SpectatorIcons[2] = FindMgmChild(ConnectedPlayers, "IcoSpectator3");
    SpectatorIcons[3] = FindMgmChild(ConnectedPlayers, "IcoSpectator4");

    FindMgmArea(Package, "A_GameInvite")->SetVisible(0, 1);
    BindMgmChild(TipElements[0], Spectator, "Element11");
    BindMgmChild(TipElements[1], Spectator, "Element10");
    BindMgmChild(TipElements[2], Spectator, "Element");
    TipElements[0]->Visible = 0;
    TipElements[1]->Visible = 0;
    TipElements[2]->Visible = 0;

    TipNumber = Controller->PlayerReplicationInfo->iTipNumber;
    MgmHudPage::InitResources();
}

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

// SpectatorHudPage::SpectatorHudPage
SpectatorHudPage::SpectatorHudPage() : MgmHudPage("Hud", "P_SpectatorMode")
{
}
