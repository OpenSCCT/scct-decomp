// goggle.h -- AEGoggle
#ifndef CAMPAIGN_GAME_HUD_GOGGLE_H
#define CAMPAIGN_GAME_HUD_GOGGLE_H

#include "../../actor/actor.h"

class AEGameplayObject;
class AEPlayerController;

enum eForceSwitch {
    eForce_None,
    eForce_In,
    eForce_Out,
};

enum eGoggleMovement {
    eGoggleMove_None,
    eGoggleMove_Down,
    eGoggleMove_Up,
};

enum eCamAction {
    CAM_InOut,
    CAM_Previous,
    CAM_Next,
};

// Echelon.EGoggle: 0x2dc bytes, 166 virtual functions
class AEGoggle : public AActor {
public:
    AEPlayerController *EPC;
    INT CurrentMode;
    INT TargetMode;
    INT BackupMode;
    BYTE eMove;  // eGoggleMovement
    BYTE eSwitch;  // eForceSwitch
    TArrayNoInit<AEGameplayObject *> LaunchedCameras;
    INT currentCamera;
    INT LastUsedCamera;

    virtual ~AEGoggle() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();

    // Functions that scripts call.
    void execSwitchCam(FFrame &Stack, void *const Result);
    void execRemoveCam(FFrame &Stack, void *const Result);
    void execAddCam(FFrame &Stack, void *const Result);
    void execIsInCamMode(FFrame &Stack, void *const Result);
    void execHasAvailableCam(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEGoggle, L"Echelon")
};

#endif // CAMPAIGN_GAME_HUD_GOGGLE_H
