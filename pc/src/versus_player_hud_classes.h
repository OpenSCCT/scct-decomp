// versus_player_hud_classes.h -- the in-game display of each team
//
// Class and member names are invented unless a constructor or a text names them.
#ifndef VERSUS_PLAYER_HUD_CLASSES_H
#define VERSUS_PLAYER_HUD_CLASSES_H

#include "versus_build.h"
#include "versus_mgm_hud_pages.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include "versus_mgm_contents.h"

struct FVector;
class ASBasePawn;

// What both teams see.
class MgmPlayerHud : public MgmHudPage {
public:
    MgmPlayerHud(const FString &InPackageName, const FString &InPageName);
    virtual bool OnActivate(MgmPage *Shown);
    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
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
    MgmInteractionPage *InteractionPage;
    SpectatorHudPage *SpectatorPage;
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
    MgmImage *GadgetIcon;
    MgmText *GadgetNumber;
    TCHAR GadgetNameLabel[30];
    MgmText *GadgetName;
    MgmPackage *Options;
    TCHAR ClockLabel[20];
    MgmArea *Clock;
    MgmText *ClockText;
    BYTE ClockActive;
    TCHAR HackLabel[20];
    MgmArea *HackTimer;
    MgmText *HackTime;
    TCHAR AlarmLabel[20];
    MgmArea *AlarmTimer;
    MgmText *AlarmTime;
    FString ObjectiveNames[2];
    MgmArea *ObjectiveTimers[2];
    MgmText *ObjectiveTimes[2];
    MgmArea *Objective;
    TCHAR ObjectiveLabel[20];
    MgmText *ObjectiveText;
    INT LastObjectiveCount;
    BYTE unk_274[4];
    MgmArea *Radar;
    MgmArea *CompassBackground;
    INT RadarIconLeft;
    MgmImageKeyframe *CompassImage;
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
    MgmText *SystemMessageText;
    MgmText *StateMessageText;
    MgmText *GameMessageText;
    MgmText *TutorialMessageText;
    MgmText *ZoneMessageText;
    MgmArea *TutorialMessage;
    MgmArea *Heart[2];
    BYTE unk_2b28[0x2b30 - 0x2b28];
    BYTE Active;
    MgmArea *Speak;
    MgmText *SpeakText;
    MgmArea *RadarTrap;
    MgmArea *ConnectedPlayers;
    MgmChild *PlayerChildren[4];
    MgmChild *ObjectiveChildren[4];
    MgmChild *LivesChildren[4];
    MgmText *PlayerText[4];
    MgmText *PlayerObjectiveText[4];
    MgmText *LivesText[4];
    TCHAR ObjectiveLabels[4][10];
    TCHAR LivesLabels[4][10];
    MgmChild *SpyIcons[4];
    MgmChild *MercIcons[4];
    MgmChild *SpectatorIcons[4];
};

// 0x2cd8 bytes
class SpyHud : public MgmPlayerHud {
public:
    SpyHud();
    virtual void CloseScreen();
    virtual void UpdateRadar();
    virtual void InitResources();

    virtual bool UpdateRadarIcon(FVector Location, FLOAT Sine, FLOAT Cosine, INT Team, INT Index);

    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
    virtual void UpdateStickyCameraMenu();
    virtual void UpdateEnergyGauge();
    virtual void UpdateCoopMove();
    virtual void UpdateSpeed();
    virtual void UpdateHeartbeatSensor();
    void ShowCoopMove(INT Slot);

    class StickyCameraHudPage *StickyCameraPage;
    MgmArea *Energy;
    MgmImageRegion *EnergyGauge, *EnergyLeft, *EnergyRight;
    FLOAT EnergyGaugeHeight, EnergyReferenceValue;
    MgmArea *StickyCam;
    TArray<MgmChild *> StickyCamText;
    MgmImageKeyframe *StickyCamButtonImage;
    MgmChild *StickyCamButton;
    MgmArea *CoopMove[4];
    MgmChild *CoopButton[4];
    MgmArea *Speed;
    BYTE HeartDetected;
    INT LastHeartFrame;
    FLOAT LastHeartSound;
};

// 0x2e58 bytes
class MercHud : public MgmPlayerHud {
public:
    MercHud();
    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
    class CameraNetworkHudPage *CameraNetworkPage;
    BYTE ShutdownActive;
    INT ShutdownStart;
    INT ShutdownEnd;
    BYTE PerturbationActive;
    MgmArea *Reticule, *WeaponReticule;
    TCHAR AmmoStockLabel[10];
    MgmChild *SoundUp, *SoundDown;
    MgmArea *Sound[4];
    MgmChild *ReticuleMessageChild;
    MgmText *ReticuleMessageText;
    MgmKeyframe *ReticuleMessageKeyframe;
    FString ReticuleMessage;
    MgmText *AmmoStockText;
    MgmArea *AmmoStock, *MessageAlert;
    MgmArea *InteractionMine;
    TArray<MgmChild *> MineLabels;
    MgmImageKeyframe *MineButtonImage;
    MgmChild *MineButton;
    INT AlarmCount;
    TArray<MgmChild *> AlarmIcons, AlarmIconsHigher, AlarmIconsLower, AlarmArrows;
    MgmArea *GasMask, *GasGauge, *RespirationMask, *RespirationMask2;
    BYTE MaskNearlyEmpty;
    bool GasMaskActive;
    MgmArea *SelfPackPage;
    FString SelfPackLabels[4];
    MgmText *SelfPackText[4];
    MgmImage *SelfPackIcons[4];
    MgmArea *FriendPackPage;
    FString FriendPackLabels[4];
    MgmText *FriendPackText[4];
    MgmImage *FriendPackIcons[4];
    MgmArea *SecondFriendPackPage;
    FString SecondFriendPackLabels[4];
    MgmText *SecondFriendPackText[4];
    MgmImage *SecondFriendPackIcons[4];
    MgmArea *Droplets, *StickShock2, *StickShock, *Extinguisher;
    INT LastProjectionStop;
    MgmArea *MoveMerc, *Flash;

    virtual void InitResources();
    virtual void CloseScreen();
    virtual void UpdateRadar();
    virtual bool UpdateRadarIcon(FVector Location, FLOAT Sine, FLOAT Cosine, INT Team, INT Index);
    virtual void UpdateMineChoices();
    virtual bool UpdateShutdown();
    virtual bool UpdatePerturbation();
    virtual void UpdateReticule();
    virtual void UpdateAmmoStock();
    virtual void SetAlertVisible(BYTE Visible);
    virtual void UpdateGasMask();
    virtual void UpdateBackpack();
    virtual void UpdateDroplets();
    virtual void UpdateStickShock();
    virtual bool UpdateExtinguisher();
    virtual void UpdateMovement();
    virtual void UpdateFlash();
};

#endif
