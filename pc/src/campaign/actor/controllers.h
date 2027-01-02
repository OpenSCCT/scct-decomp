// controllers.h -- AController and its children: the minds that move pawns
#ifndef CAMPAIGN_ACTOR_CONTROLLERS_H
#define CAMPAIGN_ACTOR_CONTROLLERS_H

#include "actor.h"
#include "../engine/event_names.h"

class UClass;
class APhysicsVolume;
class AEInteractObject;
class AActor;
class AController;
class AECoopInteractObject;
class AHUD;
class AMover;
class ANavigationPoint;
class APawn;
class UCheatManager;
class UEInteractionManager;
class UERumble;
class UPlayer;
class UPlayerInput;
class USound;

enum EAttitude {
    ATTITUDE_Fear,
    ATTITUDE_Hate,
    ATTITUDE_Frenzy,
    ATTITUDE_Threaten,
    ATTITUDE_Ignore,
    ATTITUDE_Friendly,
    ATTITUDE_Follow,
};

// Engine.Controller: 0x394 bytes
class AController : public AActor {
public:
    APawn *Pawn;
    FLOAT SightCounter;
    FLOAT FovAngle;
    DWORD bIsPlayer : 1;
    DWORD bLOSflag : 1;
    DWORD bCanOpenDoors : 1;
    DWORD bCanDoSpecial : 1;
    DWORD bAdjusting : 1;
    DWORD bNoTact : 1;
    DWORD bTacticalDir : 1;
    DWORD bPreparingMove : 1;
    DWORD bControlAnimations : 1;
    DWORD bWalkingBehaviour : 1;
    FVector AdjustLoc;
    BYTE bDuck;
    BYTE bDuckHold;
    BYTE bFire;
    BYTE bAltFire;
    AController *nextController;
    FLOAT Stimulus;
    FLOAT Skill;
    FLOAT MoveTimer;
    AActor *MoveTarget;
    FVector Destination;
    FVector FocalPoint;
    AActor *Focus;
    FVector LastSeenPos;
    FVector LastSeeingPos;
    FLOAT LastSeenTime;
    APawn *Enemy;
    AActor *Target;
    AMover *PendingMover;
    ANavigationPoint *home;
    FLOAT MinHitWall;
    AActor *RouteCache[16];
    AActor *RouteGoal;
    FLOAT RouteDist;
    BYTE AttitudeToPlayer;  // EAttitude
    UClass *PawnClass;  // class<Engine.Pawn>
    ANavigationPoint *StartSpot;
    FName NextState;
    FName NextLabel;
    UERumble *Rumble;

    virtual ~AController() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x178b30
    virtual void VirtualSlot70();  // 70: 0x179de0
    virtual void VirtualSlot71();  // 71: 0x179e90
    virtual UBOOL AnimationFinished(INT Channel);  // 72: 0x179860

    // New virtual functions, with their slots.
    virtual void VirtualSlot166(INT, INT, INT);  // 166: 0x94670
    virtual void VirtualSlot167(INT);  // 167: 0x94680
    virtual void VirtualSlot168();  // 168: 0x1032b0
    virtual void VirtualSlot169(INT);  // 169: 0x103310
    virtual void AvoidWall(FVector HitNormal, AActor *HitActor);  // 170: 0x103340, the name is invented
    virtual void VirtualSlot171(INT, INT, INT);  // 171: 0x103360
    virtual void VirtualSlot172();  // 172: 0x94690
    virtual void VirtualSlot173(INT, INT, INT, INT, INT, INT);  // 173: 0x182090
    virtual void VirtualSlot174(INT, INT);  // 174: 0x946a0
    virtual void VirtualSlot175(INT);  // 175: 0x946b0

    // Whether nothing hides Other from the controller's view. The name is an invented one of the Versus sources.
    UBOOL LineOfSightTo(AActor *Other, UBOOL bUseLOSFlag);                   // 0x104410
    UBOOL CanSee(APawn *Other, INT Option2);                                // 0x105e60, named after execCanSee

    void execTestSearchPoint(FFrame &Stack, void *const Result);
    void execMoveToDestination(FFrame &Stack, void *const Result);
    void execPickAnyTarget(FFrame &Stack, void *const Result);
    void execPickTarget(FFrame &Stack, void *const Result);
    void execPickWallAdjust(FFrame &Stack, void *const Result);
    void execactorReachable(FFrame &Stack, void *const Result);
    void execpointReachable(FFrame &Stack, void *const Result);
    void execEAdjustJump(FFrame &Stack, void *const Result);
    void execFindRandomDest(FFrame &Stack, void *const Result);
    void execFindPathTowardNearest(FFrame &Stack, void *const Result);
    void execFindPathToward(FFrame &Stack, void *const Result);
    void execFindPathTo(FFrame &Stack, void *const Result);
    void execCanSee(FFrame &Stack, void *const Result);
    void execMoveToward(FFrame &Stack, void *const Result);
    void execMoveTo(FFrame &Stack, void *const Result);
    void execFinishRotation(FFrame &Stack, void *const Result);
    void execClearPaths(FFrame &Stack, void *const Result);
    void execWaitForLanding(FFrame &Stack, void *const Result);
    void execAddController(FFrame &Stack, void *const Result);
    void execRemoveController(FFrame &Stack, void *const Result);
    void execStopWaiting(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventDestroyed()
    {
        if (IsProbing(NAME_Destroyed)) {
            ProcessEvent(FindFunctionChecked(ENGINE_Destroyed), 0);
        }
    }
    void eventPreBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_PreBeginPlay), 0);
    }
    FVector eventAdjustTarget(FVector ShotDirection)
    {
        struct {
            FVector ShotDirection;
            FVector ReturnValue;
        } Parms;
        Parms.ReturnValue = FVector(0, 0, 0);
        Parms.ShotDirection = ShotDirection;
        ProcessEvent(FindFunctionChecked(ENGINE_AdjustTarget), &Parms);
        return Parms.ReturnValue;
    }
    INT eventGetTurnSpeed()
    {
        struct {
            INT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_GetTurnSpeed), &Parms);
        return Parms.ReturnValue;
    }
    void eventSetHandIK(UBOOL in_activate, FLOAT in_fade)
    {
        struct {
            UBOOL in_activate;
            FLOAT in_fade;
        } Parms;
        Parms.in_activate = in_activate;
        Parms.in_fade = in_fade;
        ProcessEvent(FindFunctionChecked(ENGINE_SetHandIK), &Parms);
    }
    void eventStepDampingChanged()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_StepDampingChanged), 0);
    }
    FVector eventGetTargetPosition()
    {
        struct {
            FVector ReturnValue;
        } Parms;
        Parms.ReturnValue = FVector(0, 0, 0);
        ProcessEvent(FindFunctionChecked(ENGINE_GetTargetPosition), &Parms);
        return Parms.ReturnValue;
    }
    void eventNotifyFiring()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_NotifyFiring), 0);
    }
    void eventNotifyOutOfAmmo()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_NotifyOutOfAmmo), 0);
    }
    void eventNotifyReloading()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_NotifyReloading), 0);
    }
    UBOOL eventMayReload()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_MayReload), &Parms);
        return Parms.ReturnValue;
    }
    void eventMoveToDestinationFailed()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_MoveToDestinationFailed), 0);
    }
    void eventMoveToDestinationSucceeded()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_MoveToDestinationSucceeded), 0);
    }
    FLOAT eventStepDampingFadeOut()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_StepDampingFadeOut), &Parms);
        return Parms.ReturnValue;
    }
    void eventRumbleShake(FLOAT duration, FLOAT Strenth, FLOAT Buildup)
    {
        struct {
            FLOAT duration;
            FLOAT Strenth;
            FLOAT Buildup;
        } Parms;
        Parms.duration = duration;
        Parms.Strenth = Strenth;
        Parms.Buildup = Buildup;
        ProcessEvent(FindFunctionChecked(ENGINE_RumbleShake), &Parms);
    }
    void eventRumbleVibrate(FLOAT duration, FLOAT Strenth, FLOAT Buildup)
    {
        struct {
            FLOAT duration;
            FLOAT Strenth;
            FLOAT Buildup;
        } Parms;
        Parms.duration = duration;
        Parms.Strenth = Strenth;
        Parms.Buildup = Buildup;
        ProcessEvent(FindFunctionChecked(ENGINE_RumbleVibrate), &Parms);
    }
    void eventMayFall()
    {
        if (IsProbing(NAME_MayFall)) {
            ProcessEvent(FindFunctionChecked(ENGINE_MayFall), 0);
        }
    }
    void eventAIHearSound(AActor *Actor, USound *S)
    {
        if (IsProbing(NAME_AIHearSound)) {
            struct {
                AActor *Actor;
                USound *S;
            } Parms;
            Parms.Actor = Actor;
            Parms.S = S;
            ProcessEvent(FindFunctionChecked(ENGINE_AIHearSound), &Parms);
        }
    }
    void eventLongFall()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_LongFall), 0);
    }
    UBOOL eventNotifyPhysicsVolumeChange(APhysicsVolume *NewVolume)
    {
        struct {
            APhysicsVolume *NewVolume;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        if (IsProbing(NAME_NotifyPhysicsVolumeChange)) {
            Parms.NewVolume = NewVolume;
            ProcessEvent(FindFunctionChecked(ENGINE_NotifyPhysicsVolumeChange), &Parms);
        }
        return Parms.ReturnValue;
    }
    UBOOL eventNotifyLanded(FVector HitNormal, AActor *HitActor)
    {
        struct {
            FVector HitNormal;
            AActor *HitActor;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        if (IsProbing(NAME_NotifyLanded)) {
            Parms.HitNormal = HitNormal;
            Parms.HitActor = HitActor;
            ProcessEvent(FindFunctionChecked(ENGINE_NotifyLanded), &Parms);
        }
        return Parms.ReturnValue;
    }
    UBOOL eventNotifyHitWall(FVector HitNormal, AActor *wall)
    {
        struct {
            FVector HitNormal;
            AActor *wall;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        if (IsProbing(NAME_NotifyHitWall)) {
            Parms.HitNormal = HitNormal;
            Parms.wall = wall;
            ProcessEvent(FindFunctionChecked(ENGINE_NotifyHitWall), &Parms);
        }
        return Parms.ReturnValue;
    }
    UBOOL eventNotifyBump(AActor *Other, INT Pill)
    {
        struct {
            AActor *Other;
            INT Pill;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        if (IsProbing(NAME_NotifyBump)) {
            Parms.Other = Other;
            Parms.Pill = Pill;
            ProcessEvent(FindFunctionChecked(ENGINE_NotifyBump), &Parms);
        }
        return Parms.ReturnValue;
    }
    void eventNotifyHitMover(FVector HitNormal, AMover *wall)
    {
        struct {
            FVector HitNormal;
            AMover *wall;
        } Parms;
        Parms.HitNormal = HitNormal;
        Parms.wall = wall;
        ProcessEvent(FindFunctionChecked(ENGINE_NotifyHitMover), &Parms);
    }
    void eventNotifyTouchWall(FVector HitNormal, AActor *wall)
    {
        struct {
            FVector HitNormal;
            AActor *wall;
        } Parms;
        Parms.HitNormal = HitNormal;
        Parms.wall = wall;
        ProcessEvent(FindFunctionChecked(ENGINE_NotifyTouchWall), &Parms);
    }
    void eventNoMoreFloor()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_NoMoreFloor), 0);
    }
    void eventHearNoise(FLOAT Loudness, AActor *NoiseMaker)
    {
        if (IsProbing(NAME_HearNoise)) {
            struct {
                FLOAT Loudness;
                AActor *NoiseMaker;
            } Parms;
            Parms.Loudness = Loudness;
            Parms.NoiseMaker = NoiseMaker;
            ProcessEvent(FindFunctionChecked(ENGINE_HearNoise), &Parms);
        }
    }
    void eventSeePlayer(APawn *Seen)
    {
        if (IsProbing(NAME_SeePlayer)) {
            struct {
                APawn *Seen;
            } Parms;
            Parms.Seen = Seen;
            ProcessEvent(FindFunctionChecked(ENGINE_SeePlayer), &Parms);
        }
    }
    void eventEnemyNotVisible()
    {
        if (IsProbing(NAME_EnemyNotVisible)) {
            ProcessEvent(FindFunctionChecked(ENGINE_EnemyNotVisible), 0);
        }
    }

    DECLARE_LAZY_CLASS_IN(AController, L"Engine")
};

// Engine.AIController: 0x394 bytes
class AAIController : public AController {
public:

    // Events that the scripts define.
    void eventPreBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_PreBeginPlay), 0);
    }

    DECLARE_LAZY_CLASS_IN(AAIController, L"Engine")

    virtual ~AAIController() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void VirtualSlot169(INT);  // 169: 0x103320
    virtual void AvoidWall(FVector HitNormal, AActor *HitActor);  // 170: 0x103350
    virtual void VirtualSlot171(INT, INT, INT);  // 171: 0x103370

    // New virtual functions, with their slots.
    virtual void VirtualSlot176(INT);  // 176: 0x94750
    virtual void VirtualSlot177(INT);  // 177: 0x94760
};

// Engine.PlayerController: 0x494 bytes
class APlayerController : public AController {
public:
    UPlayer *Player;
    DWORD bPressedJump : 1;
    DWORD bCheatFlying : 1;
    DWORD bSavingGameBad : 1;
    DWORD bLoadingGameBad : 1;
    DWORD bStopRenderWorld : 1;
    DWORD bViewBlurred : 1;
    DWORD bStopInput : 1;
    DWORD bOverrideStopInput : 1;
    DWORD bBlockInput : 1;
    DWORD m_bForceRumble : 1;
    DWORD bUseCursor : 1;
    DWORD bDisableCheat : 1;
    DWORD WaitingCoopInteract : 1;
    DWORD bWideScreen : 1;
    INT netWarmUP;
    FLOAT aMouseX;
    FLOAT aMouseY;
    FLOAT aBakForward;
    FLOAT aBakStrafe;
    FLOAT aForward;
    FLOAT aStrafe;
    FLOAT aTurn;
    FLOAT aLookUp;
    FLOAT aAltFire;
    FLOAT aFire;
    FLOAT fViewportMouseX;
    FLOAT fViewportMouseY;
    FLOAT fViewportResX;
    FLOAT fViewportResY;
    FVector ViewportWorldLoc;
    FVector ViewportCameraLoc;
    FLOAT mouseWheelSpeedFactor;
    DWORD mouseWheelFactorEnabled : 1;
    DWORD mouseWheelFactorModifiable : 1;
    INT translateMagmaKeys;
    BYTE bStrafe;
    UEInteractionManager *IManager;

    APlayerController *GetPeerEPC();
    AECoopInteractObject *shareInteraction;
    AECoopInteractObject *reviveInteraction;
    INT ShowFlags;
    INT Misc1;
    INT Misc2;
    INT Misc3;
    INT Misc5;
    INT Misc6;
    FLOAT Misc4;
    INT RendMap;
    DWORD bEnableSpecular : 1;
    DWORD bPassFlowOptimization : 1;
    DWORD bEnableEnvMapping : 1;
    DWORD bEnableNoise : 1;
    DWORD bEnableSoftDisplayFilter : 1;
    DWORD bEnableLighting : 1;
    FLOAT OrthoZoom;
    AActor *ViewTarget;
    FLOAT MaskingLevel;
    FLOAT NonMaskingLevel;
    FLOAT HeadSetNoise;
    USound *BarkTriggerAlarm;
    USound *BarkMissShot;
    FLOAT DesiredFOV;
    FLOAT DefaultFOV;
    BYTE eFishEyeState;  // eFishEyeType
    FLOAT _flashBangDuration;
    FLOAT _flashBangElapsed;
    FLOAT _flashBangWhitenessScale;
    DWORD _flashBangPauseOccured : 1;
    INT _flashBangLastCycle;
    FLOAT _flashBangBGFactor;
    FLOAT _flashBagnWhiteFactor;
    AHUD *myHUD;
    INT iErrorMsg;
    DWORD bSniping : 1;
    DWORD bForceFoggingFromCameraPos : 1;
    DWORD bCinActor : 1;
    UCheatManager *CheatManager;
    UClass *CheatClass;  // class<Engine.CheatManager>
    UPlayerInput *PlayerInput;
    UClass *InputClass;  // class<Engine.PlayerInput>
    DWORD bWasPaused : 1;
    DWORD bWantsEnterViewSharing : 1;
    DWORD bWantsExitViewSharing : 1;

    virtual ~APlayerController() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x178d90
    virtual void VirtualSlot168();  // 168: 0x1032c0

    // New virtual functions, with their slots.
    virtual void VirtualSlot176(INT, INT);  // 176: 0x947d0
    virtual void VirtualSlot177(INT);  // 177: 0x947e0
    virtual void VirtualSlot178();  // 178: 0x947f0
    virtual void VirtualSlot179(INT);  // 179: 0x178c70
    virtual void VirtualSlot180();  // 180: 0x94800
    virtual void VirtualSlot181(INT);  // 181: 0x94810
    virtual void VirtualSlot182();  // 182: 0x94820
    virtual void VirtualSlot183();  // 183: 0x94830
    virtual void VirtualSlot184(INT, INT, INT);  // 184: 0x94840
    virtual void VirtualSlot185(INT, INT);  // 185: 0x94850

    void StartFlashBang(FLOAT Duration, FLOAT WhitenessScale);  // 0x178460, name invented

    void execSetViewTarget(FFrame &Stack, void *const Result);
    void execStopRenderWorld(FFrame &Stack, void *const Result);
    void execCopyToClipboard(FFrame &Stack, void *const Result);
    void execGetDefaultURL(FFrame &Stack, void *const Result);
    void execUpdateURL(FFrame &Stack, void *const Result);
    void execClientTravel(FFrame &Stack, void *const Result);
    void execConsoleCommand(FFrame &Stack, void *const Result);
    void execGetEntryLevel(FFrame &Stack, void *const Result);
    void execResetKeyboard(FFrame &Stack, void *const Result);
    void execPasteFromClipboard(FFrame &Stack, void *const Result);
    void execGetPeerEPC(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    UBOOL eventSetPause(UBOOL bPause)
    {
        struct {
            UBOOL bPause;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.bPause = bPause;
        ProcessEvent(FindFunctionChecked(ENGINE_SetPause), &Parms);
        return Parms.ReturnValue;
    }
    void eventGotoStateSafe(FName State)
    {
        struct {
            FName State;
        } Parms;
        Parms.State = State;
        ProcessEvent(FindFunctionChecked(ENGINE_GotoStateSafe), &Parms);
    }
    void eventClientTravel(FString URL, BYTE TravelType, UBOOL bItems)
    {
        struct {
            FString URL;
            BYTE TravelType;
            UBOOL bItems;
        } Parms;
        Parms.URL = URL;
        Parms.TravelType = TravelType;
        Parms.bItems = bItems;
        ProcessEvent(FindFunctionChecked(ENGINE_ClientTravel), &Parms);
    }
    UBOOL eventKeyEvent(const FString &Key, BYTE Action, FLOAT Delta, INT iKey)
    {
        struct {
            FString Key;
            BYTE Action;
            FLOAT Delta;
            INT iKey;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.Key = Key;
        Parms.Action = Action;
        Parms.Delta = Delta;
        Parms.iKey = iKey;
        ProcessEvent(FindFunctionChecked(ENGINE_KeyEvent), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventGameFlowSetPause(UBOOL bPause)
    {
        struct {
            UBOOL bPause;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.bPause = bPause;
        ProcessEvent(FindFunctionChecked(ENGINE_GameFlowSetPause), &Parms);
        return Parms.ReturnValue;
    }
    void eventPlayerTick(FLOAT DeltaTime)
    {
        if (IsProbing(NAME_PlayerTick)) {
            struct {
                FLOAT DeltaTime;
            } Parms;
            Parms.DeltaTime = DeltaTime;
            ProcessEvent(FindFunctionChecked(ENGINE_PlayerTick), &Parms);
        }
    }
    void eventEnterViewSharing()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_EnterViewSharing), 0);
    }
    void eventExitViewSharing()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_ExitViewSharing), 0);
    }
    UBOOL eventCanSaveGame()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_CanSaveGame), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventCanLoadGame()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_CanLoadGame), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventCanInteract()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_CanInteract), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventPauseGame(UBOOL bPause, UBOOL bPauseAllSounds)
    {
        struct {
            UBOOL bPause;
            UBOOL bPauseAllSounds;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.bPause = bPause;
        Parms.bPauseAllSounds = bPauseAllSounds;
        ProcessEvent(FindFunctionChecked(ENGINE_PauseGame), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventIsGamePaused()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_IsGamePaused), &Parms);
        return Parms.ReturnValue;
    }
    void eventPlayerGiven()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_PlayerGiven), 0);
    }
    UBOOL eventCanAddInteract(AEInteractObject *IntObj)
    {
        struct {
            AEInteractObject *IntObj;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.IntObj = IntObj;
        ProcessEvent(FindFunctionChecked(ENGINE_CanAddInteract), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventCanPerformCloseInteraction()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_CanPerformCloseInteraction), &Parms);
        return Parms.ReturnValue;
    }
    void eventEndMissionCoop(UBOOL bMissionComplete, INT iFailureType)
    {
        struct {
            UBOOL bMissionComplete;
            INT iFailureType;
        } Parms;
        Parms.bMissionComplete = bMissionComplete;
        Parms.iFailureType = iFailureType;
        ProcessEvent(FindFunctionChecked(ENGINE_EndMissionCoop), &Parms);
    }
    void eventPostBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_PostBeginPlay), 0);
    }
    void eventInitInputSystem()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_InitInputSystem), 0);
    }
    void eventDestroyed()
    {
        if (IsProbing(NAME_Destroyed)) {
            ProcessEvent(FindFunctionChecked(ENGINE_Destroyed), 0);
        }
    }
    void eventPlayerCalcView(AActor *&ViewActor, FVector &CameraLocation, FRotator &CameraRotation)
    {
        struct {
            AActor *ViewActor;
            FVector CameraLocation;
            FRotator CameraRotation;
        } Parms;
        Parms.ViewActor = ViewActor;
        Parms.CameraLocation = CameraLocation;
        Parms.CameraRotation = CameraRotation;
        ProcessEvent(FindFunctionChecked(ENGINE_PlayerCalcView), &Parms);
        ViewActor = Parms.ViewActor;
        CameraLocation = Parms.CameraLocation;
        CameraRotation = Parms.CameraRotation;
    }

    DECLARE_LAZY_CLASS_IN(APlayerController, L"Engine")
};

// Engine.Camera: 0x494 bytes, what a viewport of the editor looks through
class ACamera : public APlayerController {
public:
    DECLARE_LAZY_CLASS_IN(ACamera, L"Engine")
};

#endif // CAMPAIGN_ACTOR_CONTROLLERS_H
