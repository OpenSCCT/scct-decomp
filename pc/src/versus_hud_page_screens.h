// versus_hud_page_screens.h -- the in-game HUD pages: the player's display, the cameras, the binoculars
//
// Class and member names are invented unless a constructor or a text names them.
#ifndef VERSUS_HUD_PAGE_SCREENS_H
#define VERSUS_HUD_PAGE_SCREENS_H

#include "versus_hud_page_actors.h"
#include "versus_mgm.h"
#include "versus_mgm_content.h"

// A page of a package, and the events it takes.
class MgmScreen {
public:
    MgmScreen(const FString &PackageName, const FString &PageName);
    virtual ~MgmScreen();
    virtual bool ScreenEvent1(INT Value);
    virtual bool ScreenEvent2(INT);
    virtual bool ScreenEvent3(INT, INT);
    virtual bool ScreenEvent4(INT, INT);
    virtual bool UpdateScreen(INT Message, INT Argument);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual bool ScreenQuery8();
    virtual INT ScreenQuery9(INT, INT);
    virtual bool ScreenEvent10(INT, INT, INT);
    virtual void ScreenEvent11(INT);

    void PlaySound(USound *Sound);
    MgmChild *FindChild(const FString &Name);

    INT RefCount;
    BYTE unk_8[0xc - 0x8];
    FString PackageName;
    FString PageName;
    MgmPackage *Package;
    MgmArea *Page;
    BYTE unk_2c[0xb4 - 0x2c];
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
    virtual bool ScreenEvent1(INT Value);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual INT FindBoundKey(const TCHAR *Command);
};

class MgmPlayerHud : public MgmHudPage {
public:
    MgmPlayerHud(const FString &PackageName, const FString &PageName);
    virtual bool ScreenEvent1(INT Value);
    virtual bool UpdateScreen(INT Message, INT Argument);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void CloseInteractionPage();
    virtual void UpdateGauge();
    virtual void UpdateGadget();
    virtual void UpdateClock();
    virtual void UpdateHackTimer();
    virtual void UpdateAlarmTimer();
    virtual bool UpdateObjectiveTimers();
    virtual void UpdateObjective();
    virtual void UpdateRadar();
    virtual bool PositionRadarIcons(MgmChild *Icon, MgmChild *Higher, MgmChild *Lower,
                                   MgmChild *Arrow, FVector Location, FLOAT Sine, FLOAT Cosine);
    virtual bool UpdateRadarIcon(FVector Location, FLOAT Sine, FLOAT Cosine, INT Team, INT Index);
    virtual void UpdateBallistic();
    virtual void UpdateMessages();
    virtual void UpdateTutorialMessage();
    virtual void UpdateSpeak();
    virtual void UpdateRadarTrap();
    virtual void UpdateConnectedPlayers();

    ASPlayerController *Controller;
    ASHud *Hud;
    ASBasePawn *Pawn;
    MgmHudPage *BinocularPage;
    MgmHudPage *InteractionPage;
    MgmHudPage *SpectatorPage;
    MgmArea *Gauge;
    MgmImageRegion *GaugeBar;
    MgmImageRegion *GaugeLeft;
    MgmImageRegion *GaugeRight;
    FLOAT GaugeHeight;
    FLOAT ReferenceGaugeValue;
    INT GaugeSample;
    MgmInterpolator GaugeInterpolator;
    MgmArea *PoisonGauge;
    TCHAR GadgetNumberLabel[20];
    MgmArea *Gadget;
    MgmImageContent *GadgetIcon;
    MgmTextContent *GadgetNumber;
    TCHAR GadgetNameLabel[30];
    MgmTextContent *GadgetName;
    MgmPackage *Options;
    TCHAR ClockLabel[20];
    MgmArea *Clock;
    MgmTextContent *ClockText;
    BYTE ClockActive;
    TCHAR HackLabel[20];
    MgmArea *HackTimer;
    MgmTextContent *HackTime;
    TCHAR AlarmLabel[20];
    MgmArea *AlarmTimer;
    MgmTextContent *AlarmTime;
    FString ObjectiveNames[2];
    MgmArea *ObjectiveTimers[2];
    MgmTextContent *ObjectiveTimes[2];
    MgmArea *Objective;
    TCHAR ObjectiveLabel[20];
    MgmTextContent *ObjectiveText;
    INT LastObjectiveCount;
    BYTE unk_274[4];
    MgmArea *Radar;
    MgmArea *CompassBackground;
    INT RadarIconLeft;
    MgmImage *CompassImage;
    BYTE unk_288[4];
    INT RadarTeammateCount;
    INT RadarEnemyCount;
    TArray<MgmChild *> Teammates;
    TArray<MgmChild *> TeammatesHigher;
    TArray<MgmChild *> TeammatesLower;
    TArray<MgmChild *> Enemies;
    TArray<MgmChild *> EnemiesHigher;
    TArray<MgmChild *> EnemiesLower;
    TArray<MgmChild *> EnemyArrows;
    MgmArea *Ballistic;
    FLOAT BallisticState;
    TCHAR SystemLabel[1024];
    TCHAR StateLabel[1024];
    TCHAR GameLabel[1024];
    TCHAR TutorialLabel[1024];
    TCHAR ZoneLabel[1024];
    MgmArea *ZoneMessage;
    MgmArea *SystemMessage;
    MgmArea *StateMessage;
    MgmArea *GameMessage;
    MgmChild *TutorialMessageChild;
    MgmChild *ZoneMessageChild;
    MgmTextContent *SystemMessageText;
    MgmTextContent *StateMessageText;
    MgmTextContent *GameMessageText;
    MgmTextContent *TutorialMessageText;
    MgmTextContent *ZoneMessageText;
    MgmArea *TutorialMessage;
    MgmArea *Heart[2];
    BYTE unk_2b28[0x2b30 - 0x2b28];
    BYTE Active;
    MgmArea *Speak;
    MgmTextContent *SpeakText;
    MgmArea *RadarTrap;
    MgmArea *ConnectedPlayers;
    MgmChild *PlayerChildren[4];
    MgmChild *ObjectiveChildren[4];
    MgmChild *LivesChildren[4];
    MgmTextContent *PlayerText[4];
    MgmTextContent *PlayerObjectiveText[4];
    MgmTextContent *LivesText[4];
    TCHAR ObjectiveLabels[4][10];
    TCHAR LivesLabels[4][10];
    MgmChild *SpyIcons[4];
    MgmChild *MercIcons[4];
    MgmChild *SpectatorIcons[4];
};

// What a mercenary sees while he looks through a network camera.
class CameraNetworkHudPage : public MgmHudPage {
public:
    CameraNetworkHudPage();
    virtual bool UpdateScreen(INT Message, INT Argument);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void RefreshKeyBindings();
    virtual void UpdateAlert();

    ASPlayerController *Controller;
    USPlayerProfile *PlayerProfile;
    ASHud *Hud;
    ASBasePawn *Pawn;
    TCHAR CameraLabel[100];
    MgmArea *CameraArea;
    MgmTextContent *CameraText;
    TCHAR UseKey[50];
    TCHAR ZoomKeys[50];
    TCHAR FireKey[50];
    MgmArea *MessageAlert;
};

class StickyCameraHudPage : public MgmHudPage {
public:
    StickyCameraHudPage();
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void RefreshKeyBindings();

    ASHud *Hud;
    MgmArea *Background;
    ASPlayerController *Controller;
    USPlayerProfile *PlayerProfile;
    TCHAR UseKey[50];
    TCHAR ZoomKeys[50];
    TCHAR FireKey[50];
};

class SpyBinocularHudPage : public MgmHudPage {
public:
    SpyBinocularHudPage();
    virtual bool UpdateScreen(INT Message, INT Argument);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void RefreshKeyBindings();
    virtual void UpdateSpeak();

    ASPlayerController *Controller;
    USPlayerProfile *PlayerProfile;
    ASHud *Hud;
    TCHAR ZoomKeys[50];
    TCHAR SwitchKey[50];
    TCHAR HackKey[50];
    TCHAR ZoomLabels[3][10];
    MgmPoint Right, Center, Left;
    MgmArea *Zoom;
    MgmTextContent *ZoomValue;
    MgmImage *ZoomInside;
    INT ZoomLevel;
    MgmArea *Speak;
    MgmTextContent *SpeakText;
};

class MercBinocularHudPage : public MgmHudPage {
public:
    MercBinocularHudPage();
    virtual bool UpdateScreen(INT Message, INT Argument);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void RefreshKeyBindings();
    virtual void UpdateAlert();
    virtual void UpdateSpeak();
    virtual void UpdateReticuleMessage();

    ASPlayerController *Controller;
    USPlayerProfile *PlayerProfile;
    ASHud *Hud;
    MgmArea *Zoom;
    MgmArea *Frame;
    INT ZoomLevel;
    TCHAR ZoomLabels[3][10];
    MgmTextContent *ZoomValue;
    MgmImage *Sights;
    MgmKeyframe *HorizontalAxis;
    MgmKeyframe *VerticalAxis;
    MgmPoint Position;
    INT HalfWidth;
    INT HalfHeight;
    MgmArea *BreathGauge;
    MgmTextContent *Distance;
    FString DistanceText;
    MgmArea *MessageAlert;
    MgmArea *Speak;
    MgmTextContent *SpeakText;
    TCHAR FireKey[50];
    TCHAR ZoomKeys[50];
    TCHAR SwitchKey[50];
    TCHAR HackKey[50];
    MgmChild *ReticuleMessageChild;
    MgmTextContent *ReticuleMessageText;
    MgmKeyframe *ReticuleMessageKeyframe;
    FString ReticuleMessage;
};

#endif
