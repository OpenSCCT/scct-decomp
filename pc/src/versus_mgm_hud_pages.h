#ifndef VERSUS_MGM_HUD_PAGES_H
#define VERSUS_MGM_HUD_PAGES_H

#if !defined(UNREAL_CONTAINERS_H) && !defined(VERSUS_ARRAYS_H) && !defined(VERSUS_STATS_ARRAYS_H)
#include "versus_ansi_fstring.h"
#endif

class MgmArea;
class MgmChild;
class APlayerController;
class ASHud;
struct MgmTextContent;
class USound;
class MgmPackage;
class ASPlayerController;

// Construction of each screen takes its MGM package and page names by reference.
class MgmScreen {
public:
    MgmScreen(const FString &PackageName, const FString &PageName);
    virtual ~MgmScreen();
    virtual bool ScreenEvent1(INT);
    virtual bool ScreenEvent2(INT);
    virtual bool ScreenEvent3(INT, INT);
    virtual bool ScreenEvent4(INT, INT);
    virtual bool UpdateScreen(INT, INT);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual bool ScreenQuery8();
    virtual INT ScreenQuery9(INT, INT);
    virtual bool ScreenEvent10(INT, INT, INT);
    virtual void ScreenEvent11(INT);

    BYTE IsPageVisible() const;
    void PlaySound(USound *Sound);
    MgmChild *FindChild(const FString &Name);

    INT RefCount;
    BYTE Unknown08;
    FString PackageName;
    FString PageName;
    MgmPackage *Package;
    MgmArea *Page;
    UBOOL DeleteOnClose;
    UBOOL TopLevel;
    BYTE Unknown34[0xb4 - 0x34];
};

class MgmGameScreen : public MgmScreen {
public:
    MgmGameScreen(const FString &PackageName, const FString &PageName);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void ApplyPlayerSettings();
    virtual void ReadPlayerSettings();
};

class MgmHudPage : public MgmGameScreen {
public:
    MgmHudPage(const FString &PackageName, const FString &PageName);
    virtual bool ScreenEvent1(INT);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void ScreenEvent14(INT);
};

class MgmInteractionPage : public MgmHudPage {
public:
    MgmInteractionPage(const FString &PackageName, const FString &PageName);
    virtual bool UpdateScreen(INT, INT);
    virtual void InitResources();
    virtual void CloseScreen();
};

class EndGameHudPage : public MgmHudPage {
public:
    EndGameHudPage();
    virtual bool UpdateScreen(INT, INT);
    virtual void InitResources();

    ASPlayerController *Controller;
    MgmArea *YouWin, *YouLose, *Finish, *FinishSpectator;
};

class SpectatorHudPage : public MgmHudPage {
public:
    SpectatorHudPage();
    virtual bool UpdateScreen(INT, INT);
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
    MgmTextContent *PlayerText[4], *ObjectiveText[4], *LivesText[4];
    TCHAR ObjectiveLabels[4][10], LivesLabels[4][10];
    MgmChild *SpyIcons[4], *MercIcons[4], *SpectatorIcons[4];
    BYTE Tutorial;
    INT TipNumber;
};

class MercInteractionHudPage : public MgmInteractionPage {
public:
    MercInteractionHudPage();
};

class SpyInteractionHudPage : public MgmInteractionPage {
public:
    SpyInteractionHudPage();

    BYTE UnknownB4[0xbc - 0xb4];
};

#endif
