// versus_mgm_device_pages.h -- the pages a camera or the binoculars put over the game
//
// Class and member names are invented unless a constructor or a text names them.
#ifndef VERSUS_MGM_DEVICE_PAGES_H
#define VERSUS_MGM_DEVICE_PAGES_H

#include "versus_mgm_screen_types.h"
#include "versus_mgm_hud_context.h"

class AHUD;
class ASBasePawn;
class ASHud;
class ASPlayerController;
class MgmImageKeyframe;
class MgmText;
class USPlayerProfile;

// What a mercenary sees while he looks through a network camera, "P_CamNetwork". 0x2c4 bytes.
class CameraNetworkHudPage : public MgmHudPage {
public:
    CameraNetworkHudPage();
    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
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
    MgmText *CameraText;
    TCHAR UseKey[50];
    TCHAR ZoomKeys[50];
    TCHAR FireKey[50];
    MgmArea *MessageAlert;
};

// 0x1f0 bytes
class StickyCameraHudPage : public MgmHudPage {
public:
    StickyCameraHudPage();
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void RefreshKeyBindings();

    AHUD *Hud;
    MgmArea *Background;
    APlayerController *Controller;
    USPlayerProfile *PlayerProfile;
    TCHAR UseKey[50];
    TCHAR ZoomKeys[50];
    TCHAR FireKey[50];
};

class SpyBinocularHudPage : public MgmHudPage {
public:
    SpyBinocularHudPage();
    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
    virtual void InitResources();
    virtual void CloseScreen();
    virtual void RefreshKeyBindings();
    virtual void UpdateSpeak();

    ASPlayerController *Controller;
    USPlayerProfile *PlayerProfile;
    AHUD *Hud;
    TCHAR ZoomKeys[50];
    TCHAR SwitchKey[50];
    TCHAR HackKey[50];
    TCHAR ZoomLabels[3][10];
    MgmPoint Right, Center, Left;
    MgmArea *Zoom;
    MgmText *ZoomValue;
    MgmImageKeyframe *ZoomInside;
    INT ZoomLevel;
    MgmArea *Speak;
    MgmText *SpeakText;
};

class MercBinocularHudPage : public MgmHudPage {
public:
    MercBinocularHudPage();
    virtual bool OnTick(MgmPage *Shown, FLOAT DeltaSeconds);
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
    MgmText *ZoomValue;
    MgmImageKeyframe *Sights;
    MgmKeyframe *HorizontalAxis;
    MgmKeyframe *VerticalAxis;
    MgmPoint Position;
    INT HalfWidth;
    INT HalfHeight;
    MgmArea *BreathGauge;
    MgmText *Distance;
    FString DistanceText;
    MgmArea *MessageAlert;
    MgmArea *Speak;
    MgmText *SpeakText;
    TCHAR FireKey[50];
    TCHAR ZoomKeys[50];
    TCHAR SwitchKey[50];
    TCHAR HackKey[50];
    MgmChild *ReticuleMessageChild;
    MgmText *ReticuleMessageText;
    MgmKeyframe *ReticuleMessageKeyframe;
    FString ReticuleMessage;
};

#endif
