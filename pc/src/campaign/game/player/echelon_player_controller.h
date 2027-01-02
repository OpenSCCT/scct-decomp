// echelon_player_controller.h -- AEPlayerController
#ifndef CAMPAIGN_GAME_PLAYER_ECHELON_PLAYER_CONTROLLER_H
#define CAMPAIGN_GAME_PLAYER_ECHELON_PLAYER_CONTROLLER_H

#include "../../actor/controllers.h"
#include "../../actor/actor.h"
#include "../event_names.h"

class AActor;
class AEDynamicLight;
class AEGameplayObject;
class AEGoggle;
class AEInteractObject;
class AEInventoryItem;
class AEKnife;
class AEPattern;
class AEPawn;
class AEPlayerCam;
class AEPlayerInfo;
class AERopeActor;
class AESoftBodyActor;
class AEVolume;
class AEWeapon;
class AEchelonGameInfo;
class UEEEV;
class UEMissionManager;
class UESList;
class USound;

enum ePlayerView {
    ePlayerView_Normal,
    ePlayerView_Targeting,
    ePlayerView_Camera,
    ePlayerView_OpticCable,
    ePlayerView_Sniper,
    ePlayerView_EEV,
    ePlayerView_Opsat,
    ePlayerView_Hacking,
    ePlayerView_Computer,
    ePlayerView_TomoeNage,
};

enum eDynCoopMoves {
    DynCoopNone,
    DynCoopScale,
    DynCoopPlanchette,
    DynCoopHoist,
    DynCoopBackFlip,
    DynCoopMax,
};

enum eReloadStep {
    RS_Init,
    RS_Ammo,
    RS_End,
    RS_1,
    RS_2,
    RS_3,
    RS_4,
};

enum eSwitchAttachPart {
    WPART_Scope,
    WPART_Grip,
    WPART_Stock,
};

enum eObjectType {
    EOBJTYPE_None,
    EOBJTYPE_Hacking,
    EOBJTYPE_Lockpick,
    EOBJTYPE_Keypad,
    EOBJTYPE_Elevator,
    EOBJTYPE_Detonator,
    EOBJTYPE_CryoTank,
    EOBJTYPE_MissileHead,
    EOBJTYPE_Crane,
};

enum ePawnTransition {
    PAWNTRANS_None,
    PAWNTRANS_Drawing,
    PAWNTRANS_Sheathing,
    PAWNTRANS_AltFiring,
    PAWNTRANS_Reloading,
    PAWNTRANS_Switching,
    PAWNTRANS_Other,
};

enum eEEVFromState {
    eEEVFrom_None,
    eEEVFrom_Vent,
    eEEVFrom_Split,
};

enum eRopeMode {
    Rope_Rappelling,
    Rope_DualRappelling,
    Rope_DualHacking,
};

enum e_RelativeLocation {
    e_RelativeFront,
    e_RelativeBehind,
};

// Echelon.EPlayerController.stObjectInfo: 0x20 bytes
struct FstObjectInfo {
    BYTE ObjectType;  // eObjectType
    AEDynamicLight *ObjectLight;
    FVector RelativeLocation;
    FRotator RelativeRotation;
};

// Echelon.EPlayerController.stCameraInfo: 0x14 bytes
struct FstCameraInfo {
    AActor *Owner;
    INT iPriority;
    FLOAT FOV;
    INT RendMap;
    BYTE eView;  // ePlayerView
};

// Echelon.EPlayerController.NearestTrace: 0x14 bytes
struct FNearestTrace {
    AActor *FromNPC;
    AActor *TargetNPC;
    AActor *HitTarget;
    FLOAT TimedAccum;
    FLOAT TimeUntilNextRay;
};

// Echelon.EPlayerController: 0x94c bytes
class AEPlayerController : public APlayerController {
public:
    TArrayNoInit<FstObjectInfo> ObjectInfos;
    AEPawn *EPawn;
    AEchelonGameInfo *eGame;
    UEEEV *EEV;
    BYTE eEEVFrom;  // eEEVFromState
    BYTE eCurrentGUIType;  // eObjectType
    AEGameplayObject *HighResHacking;
    AEGameplayObject *HighResLockpick;
    AEGameplayObject *HighResKeypad;
    AEGameplayObject *HighResElevator;
    AEGameplayObject *HighResDetonator;
    AEGameplayObject *HighResCryoTank;
    AEGameplayObject *HighResMissileHead;
    AEGameplayObject *HighResCrane;
    AEGameplayObject *HandCuffs;
    FRotator rot_startDirection;
    FRotator rot_endDirection;
    FLOAT rot_force;
    FVector vPushingDir;
    INT iCurSubState;
    AActor *GrabThruActor;
    AActor *GrabThruActor2;
    AESoftBodyActor *touchedSB;
    BYTE m_eActiveView;  // ePlayerView
    UESList *ProfileList;
    FStringNoInit CurrentGoal;
    FStringNoInit CurrentGoalSection;
    FStringNoInit CurrentGoalKey;
    FStringNoInit CurrentGoalPackage;
    TArrayNoInit<INT> m_arrMenus;
    DWORD bInTransition : 1;
    DWORD bInProMove : 1;
    DWORD bNoProMove : 1;
    DWORD bPeeking : 1;
    DWORD bInGrabPut : 1;
    DWORD bProKill : 1;
    DWORD bGenericAttack : 1;
    DWORD bWasLeftHand : 1;
    DWORD bIsCollidingAWall : 1;
    DWORD bPendingCamera : 1;
    DWORD bMemorablyInvincible : 1;
    DWORD bFlipKnife : 1;
    DWORD bInGunTransition : 1;
    DWORD bDrawWeapon : 1;
    DWORD bDrawKnife : 1;
    DWORD bLeftHandness : 1;
    DWORD bThrowLob : 1;
    DWORD bStripped : 1;
    DWORD bIgnoreSwitchAnims : 1;
    DWORD m_HOHAimUpsideDown : 1;
    DWORD m_LedgeTurnRight : 1;
    DWORD m_GECanGoLeft : 1;
    DWORD m_GECanGoRight : 1;
    DWORD m_GECanGoForward : 1;
    DWORD m_GECanGoBackward : 1;
    DWORD m_GEgoingUp : 1;
    DWORD m_GEgoingDown : 1;
    DWORD m_GECanSlide : 1;
    DWORD m_GECanGetOut : 1;
    DWORD m_GECanHoist : 1;
    DWORD m_LedgeElongated : 1;
    DWORD m_PipeInFeet : 1;
    DWORD m_GrabTargeting : 1;
    DWORD bInterruptedInteraction : 1;
    DWORD m_didSpecialTrans : 1;
    DWORD m_SMInTrans : 1;
    DWORD m_CrStart : 1;
    DWORD m_SkipHasFloor : 1;
    DWORD m_SkipOn : 1;
    DWORD m_holdingBreath : 1;
    DWORD m_rollScope : 1;
    DWORD m_rollGetUp : 1;
    DWORD m_rollCrouch : 1;
    DWORD bThrowTargeting : 1;
    DWORD bHideSam : 1;
    DWORD bNoLedgePush : 1;
    DWORD bCrouchInteruptible : 1;
    DWORD bSlideOpenCarry : 1;
    DWORD RapelRewindUp : 1;
    DWORD bDebugNavPoints : 1;
    DWORD bDebugInput : 1;
    DWORD bDebugStealth : 1;
    DWORD bInvincible : 1;
    DWORD m_Start180_ForceTurnNoInterrupt : 1;
    DWORD bInCinematic : 1;
    DWORD m_useTarget : 1;
    DWORD bShowController : 1;
    DWORD bIsPlaying : 1;
    DWORD bQuickLoad : 1;
    DWORD m_UseNewThrow : 1;
    DWORD CanBeGameOver : 1;
    DWORD bAltComReady : 1;
    BYTE eTransition;  // ePawnTransition
    UESList *GoalList;
    AEWeapon *MainGun;
    AEWeapon *HandGun;
    AEWeapon *ActiveGun;
    AEWeapon *AnimatedGun;
    AEKnife *Knife;
    AEInventoryItem *OpticCable;
    AEGoggle *Goggle;
    FLOAT GunUpTimer;
    FLOAT VelocityAvg[10];
    INT VelCurIdx;
    AEInteractObject *ProInteract;
    USound *BeepComm;
    INT iStopInputStack;
    DWORD bMustZoomIn : 1;
    DWORD bMustZoomOut : 1;
    FLOAT fRepeatFireTick;
    UEMissionManager *MISSION;
    FVector RapelNear;
    FVector RapelNormal;
    FVector RopeTarget;
    FVector RopeFloatVertLocation;
    BYTE RappelRopeMode;  // eRopeMode
    DWORD bResetRopeTarget : 1;
    BYTE bScope;
    BYTE bInteraction;
    BYTE bJump;
    BYTE bJumpHold;
    BYTE bAnalogLeft;
    BYTE bStrafeLeft;
    BYTE bStrafeRight;
    BYTE bDPadUp;
    BYTE bDPadDown;
    BYTE bDPadLeft;
    BYTE bDPadRight;
    BYTE bRightButtonDown;
    AERopeActor *RapelRope;
    AEPawn *m_AttackTarget;
    AActor *m_targetObject;
    AActor *m_LookInterestObject;
    FVector m_WallHitNormal;
    FVector m_EnterDir;
    FVector m_tmpDirection;
    INT RapelRopeType;
    FLOAT prevWalkingRatio;
    FName SpecialWaitAnim;
    FName JumpLabel;
    FName JumpLabelPrivate;
    FLOAT m_LPStartTime;
    FLOAT m_LastLedgeFenceTime;
    FLOAT m_LastHOHTime;
    FLOAT m_LastNLPipeTime;
    FLOAT m_LastZipLineTime;
    FLOAT m_SMTemp;
    FLOAT m_HoistDeltaTime;
    FLOAT m_HoistingDelta;
    FLOAT m_HoistingBlend;
    FName m_HoistSt;
    FName m_HoistStB;
    FName m_HoistCr;
    FLOAT m_RapelEdgeZ;
    FVector m_HoistStOffset;
    FVector m_HoistCrOffset;
    FVector m_NewFloor;
    FVector m_ThrowSpeed;
    FLOAT m_ThrowLobExtra;
    FVector m_ThrowMinSpeed;
    FVector m_ThrowMidSpeed;
    FVector m_ThrowMaxSpeed;
    FLOAT m_ThrowVarSpeed;
    FVector m_FallGrabDir;
    FLOAT m_Elongation;
    FLOAT m_SplitBlend;
    FLOAT m_GenericFrame;
    INT m_PType;
    FVector m_HoistAnimOffset;
    FName m_HoistingAnim;
    FName m_HoistingAnimB;
    AEVolume *CurrentVolume;
    AEPattern *CurrentPattern;
    FLOAT m_speedSmallStep;
    FLOAT m_speedSmallStepCr;
    FLOAT m_speedFadeSmallStepToWalk;
    FLOAT m_speedWalk;
    FLOAT m_speedRun;
    FLOAT m_speedWalkCr;
    FLOAT m_speedRunCr;
    FLOAT m_speedActionWalk;
    FLOAT m_speedActionRun;
    FLOAT m_speedActionWalkCr;
    FLOAT m_speedActionRunCr;
    FLOAT m_speedWalkFP;
    FLOAT m_speedWalkFPCr;
    FLOAT m_speedWalkSniping;
    FLOAT m_speedFence;
    FLOAT m_speedGrab;
    FLOAT m_speedGrabFP;
    FLOAT m_speedCarry;
    FLOAT m_turnMul;
    FLOAT m_Start180_ToWalkTween;
    FLOAT m_Start180_AnimAlphaRate;
    FLOAT m_Start180_AnimRate;
    FLOAT m_Start180_AnimTweenFromWait;
    FLOAT m_Start180_AnimTween;
    FLOAT m_Start180_PawnRotationSpeed;
    FLOAT m_Start180_PawnRotationEndDegree;
    FLOAT m_Start180_TweenFromBrake;
    FLOAT m_End180_AnimRate;
    FLOAT m_End180_AnimTween;
    FLOAT m_End180_AnimTweenPushing;
    FLOAT m_End180_NoReturnFramePct;
    FLOAT m_End180_AlphaToWalk;
    FLOAT m_BrakeTurn_AnimRate;
    FLOAT m_BrakeTurn_AnimTween;
    FLOAT m_BrakeTurn_AnimAlphaRate;
    FLOAT m_BrakeTurn_Timer;
    FLOAT m_BrakeTurn_AlphaToTurn;
    FLOAT m_CTE_MaxDistToLookAt;
    FLOAT m_CTE_DistToGCTE;
    FLOAT m_CTE_DistToICTE;
    FLOAT m_CTE_DistToTCTE;
    FLOAT m_towardAngle;
    AEPlayerCam *m_camera;
    FLOAT m_lastRotationTick;
    FLOAT m_lastLocationTick;
    FVector m_targetLocation;
    AActor *m_targetActor;
    FRotator hoistTargetRot;
    FRotator backupRotation;
    INT backupZoneNum;
    FVector m_LookAtDirState;
    BYTE m_LookatCurState;
    BYTE m_LookatDesiredState;
    BYTE lookatcounter;
    BYTE m_LookAtSubState;
    FLOAT m_LookAtSubStateCount;
    TArrayNoInit<FstCameraInfo> CamControllers;
    TArrayNoInit<FNearestTrace> NearTraces;
    FVector SmellArray[20];
    INT CurrentSmellIndex;
    FLOAT LastSmellUpdate;
    BYTE LastFenceType;  // ESurfaceType
    AEPlayerInfo *playerInfo;
    AEPlayerInfo *bkplayerInfo;
    FLOAT ElapsedActionTime;
    INT iGameOverMsg;
    INT iCheatMask;
    FLOAT VentHeights[3];
    AEWeapon *ShetMp7;
    AEWeapon *ShetEagle;
    AEGameplayObject *OtomoKnife;

    virtual ~AEPlayerController() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x2cd5a0
    virtual void PostBeginPlay();  // 81: 0x2cf950
    virtual void VirtualSlot166(INT, INT, INT);  // 166: 0x2d0a80
    virtual void VirtualSlot167(INT);  // 167: 0x2c1f40
    virtual void VirtualSlot174(INT, INT);  // 174: 0x2bcc30
    virtual void VirtualSlot176(INT, INT);  // 176: 0x2cecb0
    virtual void VirtualSlot177(INT);  // 177: 0x2cee00
    virtual void VirtualSlot178();  // 178: 0x2bcc00
    virtual void VirtualSlot180();  // 180: 0x2bcc10
    virtual void VirtualSlot181(INT);  // 181: 0x2bcc20
    virtual void VirtualSlot182();  // 182: 0x2bc2d0
    virtual void VirtualSlot183();  // 183: 0x2bc280
    virtual void VirtualSlot184(INT, INT, INT);  // 184: 0x2bcdc0
    virtual void VirtualSlot185(INT, INT);  // 185: 0x2bccd0

    void execChooseAttachTag(FFrame &Stack, void *const Result);
    void execManagePawnLookAt(FFrame &Stack, void *const Result);
    void execRefreshHumanIK(FFrame &Stack, void *const Result);
    void execGetRelativeLocation(FFrame &Stack, void *const Result);
    void execNotifyInterestObject(FFrame &Stack, void *const Result);
    void execNotifyMenu(FFrame &Stack, void *const Result);
    void execCheckNearestNPCDist(FFrame &Stack, void *const Result);
    void execGetDegreeAngleYaw(FFrame &Stack, void *const Result);
    void execComputeDoorAnim(FFrame &Stack, void *const Result);
    void execPlayDoorAnim(FFrame &Stack, void *const Result);
    void execCanGetOutTopPipe(FFrame &Stack, void *const Result);
    void execTryHoisting(FFrame &Stack, void *const Result);
    void execIsPushingTowardBack(FFrame &Stack, void *const Result);
    void execIsPushingTowardFront(FFrame &Stack, void *const Result);
    void execIsPushingToward(FFrame &Stack, void *const Result);
    void execCalculateThrow(FFrame &Stack, void *const Result);
    void execValidateSTWPeek(FFrame &Stack, void *const Result);
    void execValidateSTW(FFrame &Stack, void *const Result);
    void execArrivalTimeApprox(FFrame &Stack, void *const Result);
    void execCheckLedgeTrans(FFrame &Stack, void *const Result);
    void execPlayCarryDoors(FFrame &Stack, void *const Result);
    void execPlayOnGroundSniping(FFrame &Stack, void *const Result);
    void execPlayOnGround(FFrame &Stack, void *const Result);
    void execCanFitNarrowGap(FFrame &Stack, void *const Result);
    void execGetCameraMode(FFrame &Stack, void *const Result);
    void execGetCameraFOV(FFrame &Stack, void *const Result);
    void execAddDocument(FFrame &Stack, void *const Result);
    void execAddNote(FFrame &Stack, void *const Result);
    void execPopCamera(FFrame &Stack, void *const Result);
    void execSetCameraMode(FFrame &Stack, void *const Result);
    void execSetCameraFOV(FFrame &Stack, void *const Result);
    void execResetAllRumble(FFrame &Stack, void *const Result);
    void execAdjustHandItem(FFrame &Stack, void *const Result);
    void execCheckNGCrouchExit(FFrame &Stack, void *const Result);
    void execClearLandWarriorView(FFrame &Stack, void *const Result);
    void execSendLandWarriorView(FFrame &Stack, void *const Result);
    void execIsPendingOperation(FFrame &Stack, void *const Result);
    void execIsStreaming(FFrame &Stack, void *const Result);
    void execIsInMainMenu(FFrame &Stack, void *const Result);
    void execUpdatePlayerList(FFrame &Stack, void *const Result);
    void execCheckNarrowGapExit(FFrame &Stack, void *const Result);
    void execCalculatePipeDestination(FFrame &Stack, void *const Result);
    void execCalculateLadderDestination(FFrame &Stack, void *const Result);
    void execShouldReleaseNPC(FFrame &Stack, void *const Result);
    void execCanGetOutTopLadder(FFrame &Stack, void *const Result);
    void execCheckFallGrab(FFrame &Stack, void *const Result);
    void execListItemsNative(FFrame &Stack, void *const Result);
    void execGetPushingDir(FFrame &Stack, void *const Result);
    void execGetPushingForce(FFrame &Stack, void *const Result);
    void execIsPushingFull(FFrame &Stack, void *const Result);
    void execIsPushingGentle(FFrame &Stack, void *const Result);
    void execIsPushing(FFrame &Stack, void *const Result);
    void execCheckAttack(FFrame &Stack, void *const Result);
    void execDuckRelease(FFrame &Stack, void *const Result);
    void execCheckPreHoist(FFrame &Stack, void *const Result);
    void execCheckJumpStance(FFrame &Stack, void *const Result);
    void execCheckSideToWall(FFrame &Stack, void *const Result);
    void execTryJump(FFrame &Stack, void *const Result);
    void execKillPawnSpeed(FFrame &Stack, void *const Result);
    void execGEOUnCrouch(FFrame &Stack, void *const Result);
    void execFlipCameraLocalTarget(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x2bc100
    void UpdateLookAtState();
    // 0x2bc200
    void LookAtState2();
    // 0x2bca30
    UBOOL CanStandAt(const FVector &Place, const FVector &StandExtent, const FVector &Extent);
    // 0x2bd960
    UBOOL IsPushingToward(const FVector &dir, FLOAT Angle);
    // 0x2bee20
    UBOOL CheckAttackSpace(const FVector &Front, const FVector &Right);
    // 0x2bfb30
    UBOOL ValidateSTWPeek(const FVector &destPos, const FRotator &destRot, BYTE Side, UBOOL
        bUnknown);
    // 0x2bfef0
    UBOOL ValidateSTW(const FVector &destPos, const FRotator &destRot, BYTE Side);
    // 0x2c0230
    UBOOL IsWallInDirection(const FVector &Offset, const FVector &Extent);
    // 0x2c1530
    void LookAtState4();
    // 0x2c1690
    void LookAtState5();
    // 0x2c1990
    void LookAtDefault(INT &inMode);
    // 0x2c28e0
    UBOOL CanHoistAt(const FVector &locationEnd, const FRotator &orientationEnd, const FVector
        &offsetCrouch);
    // 0x2c33a0
    void GetRelativeLocation(const FVector &Direction, const FRotator &InRotation, INT &relLocation,
        FLOAT &CosAngle);
    // 0x2c4250
    void GetClosestFoldPoint(const FVector &Location, const FRotator &Rotation, FVector &foldPoint,
        UBOOL bUnknown);
    // 0x2cae80
    void LookAtState1();
    // 0x2cf5c0
    FstCameraInfo *AddCamera(AActor *Owner);
    // 0x2d2550
    AEPawn *CheckNearestNPCDist(FLOAT &Distance, INT Flags, FLOAT MaxRadius, FLOAT AngleDegree);

    // Events that the scripts define.
    void eventPerformCoopAction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PerformCoopAction), 0);
    }
    void eventNotifyAction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_NotifyAction), 0);
    }
    UBOOL eventCanAccessQuick()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_CanAccessQuick), &Parms);
        return Parms.ReturnValue;
    }
    void eventReturnFromInteraction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ReturnFromInteraction), 0);
    }
    void eventReduceCameraSpeed(FLOAT &turnMul)
    {
        struct {
            FLOAT turnMul;
        } Parms;
        Parms.turnMul = turnMul;
        ProcessEvent(FindFunctionChecked(ECHELON_ReduceCameraSpeed), &Parms);
        turnMul = Parms.turnMul;
    }
    void eventNoGE()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_NoGE), 0);
    }
    void eventNotifySwitchItem(AEInventoryItem *NewItem)
    {
        struct {
            AEInventoryItem *NewItem;
        } Parms;
        Parms.NewItem = NewItem;
        ProcessEvent(FindFunctionChecked(ECHELON_NotifySwitchItem), &Parms);
    }
    UBOOL eventPipe(FVector locationEnd, FRotator orientationEnd)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        ProcessEvent(FindFunctionChecked(ECHELON_Pipe), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventHandOverHand(FVector locationEnd, FRotator orientationEnd)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        ProcessEvent(FindFunctionChecked(ECHELON_HandOverHand), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventNarrowLadder(FVector locationEnd, FRotator orientationEnd, INT NLType)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            INT NLType;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        Parms.NLType = NLType;
        ProcessEvent(FindFunctionChecked(ECHELON_NarrowLadder), &Parms);
        return Parms.ReturnValue;
    }
    void eventCheckRepeatFire(FLOAT fDeltaSeconds)
    {
        struct {
            FLOAT fDeltaSeconds;
        } Parms;
        Parms.fDeltaSeconds = fDeltaSeconds;
        ProcessEvent(FindFunctionChecked(ECHELON_CheckRepeatFire), &Parms);
    }
    UBOOL eventLedge(FVector locationEnd, FRotator orientationEnd, INT LType)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            INT LType;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        Parms.LType = LType;
        ProcessEvent(FindFunctionChecked(ECHELON_Ledge), &Parms);
        return Parms.ReturnValue;
    }
    void eventQuitComputer()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_QuitComputer), 0);
    }
    UBOOL eventZipLine(FVector locationEnd, FRotator orientationEnd, INT ZLType)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            INT ZLType;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        Parms.ZLType = ZLType;
        ProcessEvent(FindFunctionChecked(ECHELON_ZipLine), &Parms);
        return Parms.ReturnValue;
    }
    void eventEndMission(UBOOL bMissionComplete, INT iFailureType)
    {
        struct {
            UBOOL bMissionComplete;
            INT iFailureType;
        } Parms;
        Parms.bMissionComplete = bMissionComplete;
        Parms.iFailureType = iFailureType;
        ProcessEvent(FindFunctionChecked(ECHELON_EndMission), &Parms);
    }
    UBOOL eventPoutre(FVector locationEnd, FRotator orientationEnd, INT PType)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            INT PType;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        Parms.PType = PType;
        ProcessEvent(FindFunctionChecked(ECHELON_Poutre), &Parms);
        return Parms.ReturnValue;
    }
    void eventNotifyAltFiring()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_NotifyAltFiring), 0);
    }
    void eventPipeVToPipeH(FLOAT locationEndZ)
    {
        struct {
            FLOAT locationEndZ;
        } Parms;
        Parms.locationEndZ = locationEndZ;
        ProcessEvent(FindFunctionChecked(ECHELON_PipeVToPipeH), &Parms);
    }
    UBOOL eventNarrowGap(FVector locationEnd, FRotator orientationEnd)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        ProcessEvent(FindFunctionChecked(ECHELON_NarrowGap), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventFeetLedge(FVector locationEnd, FRotator orientationEnd)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        ProcessEvent(FindFunctionChecked(ECHELON_FeetLedge), &Parms);
        return Parms.ReturnValue;
    }
    void eventEnableViewSharingInteraction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_EnableViewSharingInteraction), 0);
    }
    UBOOL eventTopPipe(FVector locationEnd, FRotator orientationEnd)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        ProcessEvent(FindFunctionChecked(ECHELON_TopPipe), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventPerformWalkCoopAction()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_PerformWalkCoopAction), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventTopNarrowLadder(FVector locationEnd, FRotator orientationEnd)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        ProcessEvent(FindFunctionChecked(ECHELON_TopNarrowLadder), &Parms);
        return Parms.ReturnValue;
    }
    void eventRemoveViewSharingInteraction()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_RemoveViewSharingInteraction), 0);
    }
    UBOOL eventFinishDoorOpening(INT O)
    {
        struct {
            INT O;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.O = O;
        ProcessEvent(FindFunctionChecked(ECHELON_FinishDoorOpening), &Parms);
        return Parms.ReturnValue;
    }
    void eventPipeHToPipeV()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PipeHToPipeV), 0);
    }
    void eventLedgeToLadder()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_LedgeToLadder), 0);
    }
    void eventNotifySwitchObject(AActor *SwitchObject)
    {
        struct {
            AActor *SwitchObject;
        } Parms;
        Parms.SwitchObject = SwitchObject;
        ProcessEvent(FindFunctionChecked(ECHELON_NotifySwitchObject), &Parms);
    }
    UBOOL eventEscapeView()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_EscapeView), &Parms);
        return Parms.ReturnValue;
    }
    void eventShakeNpc()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ShakeNpc), 0);
    }
    UBOOL eventWaistLedge(FVector locationEnd, FRotator orientationEnd)
    {
        struct {
            FVector locationEnd;
            FRotator orientationEnd;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.locationEnd = locationEnd;
        Parms.orientationEnd = orientationEnd;
        ProcessEvent(FindFunctionChecked(ECHELON_WaistLedge), &Parms);
        return Parms.ReturnValue;
    }
    void eventResetFOV()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ResetFOV), 0);
    }
    void eventPlayAltComMove(UBOOL forward, UBOOL back, UBOOL Left, UBOOL Right, UBOOL raise, UBOOL lower, UBOOL Stop)
    {
        struct {
            UBOOL forward;
            UBOOL back;
            UBOOL Left;
            UBOOL Right;
            UBOOL raise;
            UBOOL lower;
            UBOOL Stop;
        } Parms;
        Parms.forward = forward;
        Parms.back = back;
        Parms.Left = Left;
        Parms.Right = Right;
        Parms.raise = raise;
        Parms.lower = lower;
        Parms.Stop = Stop;
        ProcessEvent(FindFunctionChecked(ECHELON_PlayAltComMove), &Parms);
    }
    void eventAltComCancel(UBOOL bPlaySound)
    {
        struct {
            UBOOL bPlaySound;
        } Parms;
        Parms.bPlaySound = bPlaySound;
        ProcessEvent(FindFunctionChecked(ECHELON_AltComCancel), &Parms);
    }
    void eventAltComReady(UBOOL bPlaySound)
    {
        struct {
            UBOOL bPlaySound;
        } Parms;
        Parms.bPlaySound = bPlaySound;
        ProcessEvent(FindFunctionChecked(ECHELON_AltComReady), &Parms);
    }
    void eventActorGotoState(AActor *A, FName newStateName, FName newLabelName, FName newJumpLabelName)
    {
        struct {
            AActor *A;
            FName newStateName;
            FName newLabelName;
            FName newJumpLabelName;
        } Parms;
        Parms.A = A;
        Parms.newStateName = newStateName;
        Parms.newLabelName = newLabelName;
        Parms.newJumpLabelName = newJumpLabelName;
        ProcessEvent(FindFunctionChecked(ECHELON_ActorGotoState), &Parms);
    }
    void eventSelectWeapon(UBOOL bForceHandGun, UBOOL bChangeToNone)
    {
        struct {
            UBOOL bForceHandGun;
            UBOOL bChangeToNone;
        } Parms;
        Parms.bForceHandGun = bForceHandGun;
        Parms.bChangeToNone = bChangeToNone;
        ProcessEvent(FindFunctionChecked(ECHELON_SelectWeapon), &Parms);
    }
    UBOOL eventIsActiveView(BYTE eNextPlayerView)
    {
        struct {
            BYTE eNextPlayerView;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.eNextPlayerView = eNextPlayerView;
        ProcessEvent(FindFunctionChecked(ECHELON_IsActiveView), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventChangeView(BYTE eNextPlayerView)
    {
        struct {
            BYTE eNextPlayerView;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.eNextPlayerView = eNextPlayerView;
        ProcessEvent(FindFunctionChecked(ECHELON_ChangeView), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventPauseGameNotSound(UBOOL bPause)
    {
        struct {
            UBOOL bPause;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.bPause = bPause;
        ProcessEvent(FindFunctionChecked(ECHELON_PauseGameNotSound), &Parms);
        return Parms.ReturnValue;
    }
    void eventAddMultiMapInformation()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_AddMultiMapInformation), 0);
    }
    UBOOL eventRestoreView(BYTE eFROMPlayerView)
    {
        struct {
            BYTE eFROMPlayerView;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.eFROMPlayerView = eFROMPlayerView;
        ProcessEvent(FindFunctionChecked(ECHELON_RestoreView), &Parms);
        return Parms.ReturnValue;
    }
    FVector eventGetFireStart()
    {
        struct {
            FVector ReturnValue;
        } Parms;
        Parms.ReturnValue = FVector(0, 0, 0);
        ProcessEvent(FindFunctionChecked(ECHELON_GetFireStart), &Parms);
        return Parms.ReturnValue;
    }
    void eventAttachObject(AEGameplayObject *Obj, FName AttachTag, INT inDummyAttachIndex, INT in_channel, FName DASource, FName DATarget, FName DATransition, FVector DATransitionRelPos, FRotator DATransitionRelRot)
    {
        struct {
            AEGameplayObject *Obj;
            FName AttachTag;
            INT inDummyAttachIndex;
            INT in_channel;
            FName DASource;
            FName DATarget;
            FName DATransition;
            FVector DATransitionRelPos;
            FRotator DATransitionRelRot;
        } Parms;
        Parms.Obj = Obj;
        Parms.AttachTag = AttachTag;
        Parms.inDummyAttachIndex = inDummyAttachIndex;
        Parms.in_channel = in_channel;
        Parms.DASource = DASource;
        Parms.DATarget = DATarget;
        Parms.DATransition = DATransition;
        Parms.DATransitionRelPos = DATransitionRelPos;
        Parms.DATransitionRelRot = DATransitionRelRot;
        ProcessEvent(FindFunctionChecked(ECHELON_AttachObject), &Parms);
    }
    void eventChangeHandObject(AEGameplayObject *Obj, UBOOL bSheathItem)
    {
        struct {
            AEGameplayObject *Obj;
            UBOOL bSheathItem;
        } Parms;
        Parms.Obj = Obj;
        Parms.bSheathItem = bSheathItem;
        ProcessEvent(FindFunctionChecked(ECHELON_ChangeHandObject), &Parms);
    }
    void eventGoggleDown()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_GoggleDown), 0);
    }
    void eventGoggleUp()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_GoggleUp), 0);
    }
    UBOOL eventSwitchAttachment()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_SwitchAttachment), &Parms);
        return Parms.ReturnValue;
    }
    void eventDumpDebug()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_DumpDebug), 0);
    }
    void eventOnInventoryChanged()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_OnInventoryChanged), 0);
    }
    void eventPlayAltComGo()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PlayAltComGo), 0);
    }
    void eventPlayAltComReadyAnswer()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PlayAltComReadyAnswer), 0);
    }
    void eventPlayAltComReadyQuestion()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PlayAltComReadyQuestion), 0);
    }
    void eventStartInitialPattern()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_StartInitialPattern), 0);
    }
    void eventResetButtonEvents()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ResetButtonEvents), 0);
    }
    void eventPC_ClearLandWarriorView()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PC_ClearLandWarriorView), 0);
    }
    void eventPC_SendLandWarriorView()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PC_SendLandWarriorView), 0);
    }

    // The object that the player handles from close by, made of a class when there is none. Both names are invented.
    AEGameplayObject *GetHandledObject(const eObjectType &Type, UClass *Class);       // 0x2cc290
    void AdjustHandItem();
    void ShowHandledObject(const eObjectType &Type, UBOOL bShow, UBOOL bKeepView);    // 0x2c3290

    UBOOL IsPushingHarderThan(FLOAT Force);                                     // 0x2bc080
    AActor *TraceBetweenPawns(APawn *From, APawn *To, INT TraceType);           // 0x2bcb30
    UBOOL IsUsingHighResObject();                                               // 0x2bce00
    UBOOL AbortHacking(AEGameplayObject *Object);                               // 0x2bce90
    void ReleaseInput();                                                        // 0x2bd1b0
    void StopInput();                                                           // 0x2bd180; the name is invented
    FVector GetPushingDir();                                                    // 0x2bd920
    void SetObjectLights(const UBOOL &bOn, const eObjectType &Type, AEGameplayObject *Object);  // 0x2be050
    FstCameraInfo *FindCamera(AActor *Owner);                                   // 0x2c3110
    void ApplyTopCamera();                                                      // 0x2c3140
    void PopCamera(AActor *Owner);                                              // 0x2cef80
    FstObjectInfo *AddObjectInfo(const eObjectType &ObjectType);                // 0x2cf300
    void WriteProfile(FOutputDevice &Ar);                                       // 0x2cd910
    void ReadProfile(const TCHAR *Text);                                        // 0x2ce1c0
    void SetCameraMode(AActor *Owner, const INT &NewRendMap);                   // 0x2cf700
    void SetCameraView(AActor *Owner, const BYTE &eView);                       // 0x2cf740
    void SetCameraFOV(AActor *Owner, const FLOAT &FOV);                         // 0x2cf780

    DECLARE_LAZY_CLASS_IN(AEPlayerController, L"Echelon")
};

#endif // CAMPAIGN_GAME_PLAYER_ECHELON_PLAYER_CONTROLLER_H
