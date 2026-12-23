// spectator_hud_update.cpp -- the spectator page's frame update
#include "../math/core_math.h"
#include "../build.h"
#include "../core/containers.h"
#include "mgm_hud_pages.h"
#include "../magma/files.h"
#include "../magma/children.h"
#include "../game/hud/hud_actor_types.h"
#include "mgm_localize.h"
#include "../core/empty_text.h"

APlayerController *GetMgmPlayerController();
AGameInfo *GetMgmGameInfo();
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// SBase.SPersistentData
class USPersistentData : public UObject {
public:
    BYTE unk_28[0x34 - 0x28];
    FString LevelName;
    BYTE unk_40[0x58 - 0x40];
    BITFIELD bDedicatedServer : 1;
};

USPersistentData *GetMgmPersistentData();

// SpectatorHudPage::OnTick
bool SpectatorHudPage::OnTick(MgmPage *Shown, FLOAT DeltaSeconds)
{
    Hud = 0;
    Controller = GetMgmPlayerController();
    if (Controller)
        Hud = static_cast<ASHud *>(Controller->myHUD);
    if (static_cast<ASPlayerController *>(Controller)->bGameEnded) {
        if (Spectator->Visible)
            Spectator->SetVisible(0, 1);
        return false;
    }
    if (Hud && Hud->bHideHUD) {
        if (Page->Visible)
            Page->SetVisible(0, 1);
        return false;
    }
    if (!Page->Visible) {
        Page->SetVisible(1, 1);
        FindMgmChild(Spectator, "bouton01")->Visible = 0;
        FindMgmChild(Spectator, "bouton02")->Visible = 0;
    }
    if (!Spectator->Visible)
        Spectator->SetVisible(1, 1);

    if (Controller->GameReplicationInfo) {
        const FString &ServerName = Controller->GameReplicationInfo->ServerName;
        FString &LevelName = GetMgmPersistentData()->LevelName;
        LevelName = ServerName;
        if (Controller->GameReplicationInfo->GameMode == GM_DiskHunt)
            appSprintf(ObjectivesLabel, L"%u/%u",
                       Controller->GameReplicationInfo->NumDisks -
                           static_cast<ASPlayerController *>(Controller)->eventGetObjectivesLeft(),
                       Controller->GameReplicationInfo->NumDisksToWin);
        else
            appSprintf(ObjectivesLabel, L"%u/%u",
                       Controller->GameReplicationInfo->NumObjectives -
                           static_cast<ASPlayerController *>(Controller)->eventGetObjectivesLeft(),
                       Controller->GameReplicationInfo->NumObjectives);
        INT Elapsed = Controller->GameReplicationInfo->ElapsedTime;
        INT Minutes = Controller->GameReplicationInfo->TimeLimit - Elapsed / 60 - 1;
        if (Minutes < 0)
            appSprintf(RemainingTimeLabel, LocalizeMgm(NAME_Inifite_Short));
        else
            appSprintf(RemainingTimeLabel, L"%u:%02u", Minutes, 59 - Elapsed % 60);
    }

    if (Controller->PlayerReplicationInfo) {
        appSprintf(TipLabel, L"");
        if (!Controller->PlayerReplicationInfo->bOnlySpectator) {
            if (Controller->PlayerReplicationInfo->NumLives < 100)
                appSprintf(DeathsLabel, L"%u", Controller->PlayerReplicationInfo->NumLives);
            else
                appSprintf(DeathsLabel, LocalizeMgm(NAME_Inifite_Short));
            ASBasePawn *Watched = static_cast<ASPlayerController *>(Controller)->SpecTarget;
            if (Watched) {
                if (!TeamLives->Visible) {
                    TeamLives->Visible = 1;
                    NumTeamLives->Visible = 1;
                }
                INT Lives = Controller->GameReplicationInfo->TotalTeamLives[
                    static_cast<ASPlayerController *>(Controller)->SPawnType];
                if (Lives < 100)
                    appSprintf(TeamLivesLabel, L"%u",
                               Lives - Controller->PlayerReplicationInfo->NumLives);
                else
                    appSprintf(TeamLivesLabel, LocalizeMgm(NAME_Inifite_Short));
                if (Watched->PlayerReplicationInfo) {
                    appSprintf(WatchedPlayerLabel, L"%s",
                               TextOf(Watched->PlayerReplicationInfo->PlayerName));
                    Watching->Visible = 1;
                    if (Watched->PlayerReplicationInfo->Team->Size >= 3 && !TipElements[0]->Visible)
                        TipElements[0]->Visible = 1;
                } else {
                    appSprintf(WatchedPlayerLabel, L"");
                }
            } else {
                if (TeamLives->Visible) {
                    TeamLives->Visible = 0;
                    NumTeamLives->Visible = 0;
                }
                appSprintf(WatchedPlayerLabel, L"");
            }
        } else {
            if (!TipElements[0]->Visible)
                TipElements[0]->Visible = 1;
            ASBasePawn *Watched = static_cast<ASPlayerController *>(Controller)->SpecTarget;
            if (Watched && Watched->PlayerReplicationInfo) {
                if (TeamLives->Visible) {
                    TeamLives->Visible = 0;
                    NumTeamLives->Visible = 0;
                }
                if (Watched->PlayerReplicationInfo->NumLives < 100)
                    appSprintf(DeathsLabel, L"%u", Watched->PlayerReplicationInfo->NumLives);
                else
                    appSprintf(DeathsLabel, LocalizeMgm(NAME_Inifite_Short));
                if (Watched->PlayerReplicationInfo) {
                    // The string object itself is passed here and for the tip below. The first
                    // word of an FString points to its text, which is why "%s" still works.
                    appSprintf(WatchedPlayerLabel, L"%s", Watched->PlayerReplicationInfo->PlayerName);
                    Watching->Visible = 1;
                } else {
                    appSprintf(WatchedPlayerLabel, L"");
                }
            }
        }
        if (Controller->PlayerReplicationInfo->Team) {
            ASTeamInfo *Team = static_cast<ASTeamInfo *>(Controller->GameReplicationInfo->Teams[
                Controller->PlayerReplicationInfo->Team->TeamIndex]);
            if (TipNumber < Team->aTipStrings.ArrayNum)
                appSprintf(TipLabel, L"%s", static_cast<FString *>(Team->aTipStrings.Data)[TipNumber]);
        }
        if (Controller->PlayerReplicationInfo->NumLives > 0 &&
            !Controller->IsInState(NAME_s_Spectating_Visitor)) {
            INT Seconds = INT(static_cast<ASPlayerController *>(Controller)->fRespawnDate -
                              Controller->XLevel->TimeSeconds + 1.0);
            if (Seconds > 0 && Seconds < 50) {
                appSprintf(RespawnLabel, L"%u", Seconds);
                RespawnCountdown->Visible = 1;
                RespawnTime->Visible = 1;
            } else {
                appSprintf(RespawnLabel, L"");
                RespawnCountdown->Visible = 0;
                RespawnTime->Visible = 0;
            }
            NoRespawn->Visible = 0;
        } else {
            NoRespawn->Visible = 1;
            RespawnCountdown->Visible = 0;
            RespawnTime->Visible = 0;
        }
    }

    UpdateConnectedPlayers();
    if (GetMgmPersistentData()->bDedicatedServer) {
        if (!SpyLivesSuddenDeath->Visible)
            SpyLivesSuddenDeath->Visible = 1;
        if (!MercLivesSuddenDeath->Visible)
            MercLivesSuddenDeath->Visible = 1;
        if (GetMgmGameInfo()->NumPlayers <= 2) {
            TipElements[0]->Visible = 0;
            TipElements[1]->Visible = 0;
            TipElements[2]->Visible = 0;
        }
        appSprintf(TeamLivesLabel, L"%u", Controller->GameReplicationInfo->TotalTeamLives[0]);
        appSprintf(DeathsLabel, L"%u", Controller->GameReplicationInfo->TotalTeamLives[1]);
        NumTeamLives->Visible = 1;
        TeamLives->Visible = 0;
        Deaths->Visible = 0;
        NoRespawn->Visible = 0;
        return false;
    }
    if (SpyLivesSuddenDeath->Visible)
        SpyLivesSuddenDeath->Visible = 0;
    if (MercLivesSuddenDeath->Visible)
        MercLivesSuddenDeath->Visible = 0;
    return false;
}
