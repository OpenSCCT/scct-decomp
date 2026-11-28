#include "versus_build.h"
#include "versus_pawn_action_events.h"
#include "versus_game_replication_info.h"
#include "versus_persistent_data.h"
#include "versus_mgm_hud_pages.h"
#include "versus_mgm_hud_context.h"
#include "versus_mgm_bindings.h"
#include "versus_mgm_content.h"

INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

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
    static_cast<MgmTextContent *>(RespawnTime->Content)->SetExternalText(RespawnLabel);
    static_cast<MgmTextContent *>(FindMgmChild(Spectator, "textNbObjectives")->Content)->SetExternalText(ObjectivesLabel);
    static_cast<MgmTextContent *>(NumTeamLives->Content)->SetExternalText(TeamLivesLabel);
    static_cast<MgmTextContent *>(FindMgmChild(Spectator, "textNbRemainingTime")->Content)->SetExternalText(RemainingTimeLabel);
    static_cast<MgmTextContent *>(FindMgmChild(Spectator, "textNbDeaths")->Content)->SetExternalText(DeathsLabel);
    static_cast<MgmTextContent *>(FindMgmChild(Spectator, "textPlayerWatched")->Content)->SetExternalText(WatchedPlayerLabel);
    static_cast<MgmTextContent *>(FindMgmChild(Spectator, "textTip")->Content)->SetExternalText(TipLabel);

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
        PlayerText[i] = static_cast<MgmTextContent *>(PlayerChildren[i]->Content);
        ObjectiveText[i] = static_cast<MgmTextContent *>(ObjectiveChildren[i]->Content);
        LivesText[i] = static_cast<MgmTextContent *>(LivesChildren[i]->Content);
        appSprintf(LivesLabels[i], L"");
        appSprintf(ObjectiveLabels[i], L"");
        ObjectiveText[i]->SetExternalText(ObjectiveLabels[i]);
        LivesText[i]->SetExternalText(LivesLabels[i]);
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
