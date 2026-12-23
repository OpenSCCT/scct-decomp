// versus_mgm_hud_pages.h -- the smaller pages of the in-game display
//
// Class and member names are invented unless a constructor or a text names them.
#ifndef VERSUS_MGM_HUD_PAGES_H
#define VERSUS_MGM_HUD_PAGES_H

#include "versus_mgm_screen_types.h"

class APlayerController;
class ASPlayerController;
class ASHud;
class MgmList;
class MgmText;

// The list of objects the player can use from where he stands. 0xbc bytes.
class MgmInteractionPage : public MgmHudPage {
public:
    MgmInteractionPage(const FString &InPackageName, const FString &InPageName);
    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
    virtual void InitResources();
    virtual void CloseScreen();

    void RefreshList();

    ASPlayerController *Controller;
    MgmList *List;
};

class MercInteractionHudPage : public MgmInteractionPage {
public:
    MercInteractionHudPage();
};

class SpyInteractionHudPage : public MgmInteractionPage {
public:
    SpyInteractionHudPage();
};

// 0xc8 bytes
class EndGameHudPage : public MgmHudPage {
public:
    EndGameHudPage();
    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
    virtual void InitResources();

    ASPlayerController *Controller;
    MgmArea *YouWin, *YouLose, *Finish, *FinishSpectator;
};

// 0xad0 bytes
class SpectatorHudPage : public MgmHudPage {
public:
    SpectatorHudPage();
    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void UpdateConnectedPlayers();

    APlayerController *Controller;
    ASHud *Hud;
    MgmArea *Spectator;
    MgmChild *NoRespawn, *RespawnCountdown, *RespawnTime;
    MgmChild *TeamLives, *NumTeamLives, *Watching, *Deaths, *NumDeaths;
    TCHAR RespawnLabel[10], ObjectivesLabel[10], TeamLivesLabel[10];
    TCHAR RemainingTimeLabel[10], DeathsLabel[10], WatchedPlayerLabel[30];
    TCHAR TipLabel[1024];
    MgmChild *TipElements[3];
    MgmChild *SpyLivesSuddenDeath, *MercLivesSuddenDeath;
    MgmArea *ConnectedPlayers;
    MgmChild *PlayerChildren[4], *ObjectiveChildren[4], *LivesChildren[4];
    MgmText *PlayerText[4], *ObjectiveText[4], *LivesText[4];
    TCHAR ObjectiveLabels[4][10], LivesLabels[4][10];
    MgmChild *SpyIcons[4], *MercIcons[4], *SpectatorIcons[4];
    BYTE Tutorial;
    INT TipNumber;
};

#endif
