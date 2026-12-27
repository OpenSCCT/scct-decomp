// controller.h -- AController and APlayerController
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// AnimationFinished, CheckHearSound, IsLocalPlayerController, AbandonMove, CheckEnemyVisible,
// CanHearSound, TryFenceTop.
#ifndef VERSUS_ACTOR_CONTROLLER_H
#define VERSUS_ACTOR_CONTROLLER_H

#include "actor.h"
#include "../core/string_no_init.h"

class AGameReplicationInfo;
class AHUD;
class AMover;
class APlayerReplicationInfo;
class APlayerStart;
class ASBasePawn;
class ASecurity;
class FGeometricElement;
class UCheatManager;
class UPlayer;
class UPlayerInput;

// Engine.Controller, 0x3c4 bytes
class AController : public AActor {
public:
    AController();
    virtual ~AController();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void FinishAnim();
    virtual UBOOL AnimationFinished(INT Channel);
    virtual void CheckHearSound(AActor *SoundMaker, INT Id, USound *Sound,
        const FVector &Parameters, FLOAT Radius, UBOOL bAttenuate, UBOOL bUnused);
    virtual AActor *GetViewTarget();
    virtual UBOOL IsLocalPlayerController();
    virtual UBOOL WantsLedgeCheck();
    virtual UBOOL AbandonMove();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL LineOfSightTo(AActor *Other, INT bUseLOSFlag = 0);
    INT SeePawn(APawn *Other, UBOOL bMaySkipChecks = 1);
    void CheckEnemyVisible();
    void ShowSelf();
    UBOOL CanHearSound(const FVector &HearSource, AActor *SoundMaker, FLOAT Radius);
    UBOOL TryFenceTop(FGeometricElement *Fence, const FVector &Arms, FGeometricElement *Next,
        FLOAT Radius);

    // Events: each calls the script function of its name.
    void eventSeeMonster(APawn *Seen);
    void eventSeePlayer(APawn *Seen);
    void eventEnemyNotVisible();
    void eventHearNoise(FLOAT Loudness, AActor *NoiseMaker);
    UBOOL eventNotifyBump(AActor *Other);
    void eventLongFall();
    void eventAIHearSound(AActor *Actor, INT Id, USound *S, FVector SoundLocation,
        FVector Parameters, UBOOL Attenuate);
    void eventMayFall();
    UBOOL eventNotifyHitWall(FVector HitNormal, AActor *Wall);
    void eventMonitoredPawnAlert();
    void eventPawnTakeDamage(INT Damage, APawn *instigatedBy, FVector HitLocation,
        FVector Momentum, BYTE DamageType, INT PillTag, INT PercentDamageRefillable);
    UBOOL eventbIsDamageVolumeSensitive();
    void eventNoGE();
    void eventTopSynchro();
    void eventMyFalling(FLOAT TimeLeft);
    void eventDropAttack(ASBasePawn *PawnToAttack);
    void eventStickyBlast(AActor *Attached);
    UBOOL eventCanBeDropAttacked();
    void eventFellOutOfWorld();
    void eventNotifyJumpApex();
    void eventOtherTeamCantHearMe();

    // Functions that scripts call.
    void execAddController(FFrame &Stack, void *const Result);
    void execCanSee(FFrame &Stack, void *const Result);
    void execFinishRotation(FFrame &Stack, void *const Result);
    void execGetPing(FFrame &Stack, void *const Result);
    void execGotoState(FFrame &Stack, void *const Result);
    void execInLatentExecution(FFrame &Stack, void *const Result);
    void execLineOfSightTo(FFrame &Stack, void *const Result);
    void execPickAnyTarget(FFrame &Stack, void *const Result);
    void execPickTarget(FFrame &Stack, void *const Result);
    void execPollFinishRotation(FFrame &Stack, void *const Result);
    void execPollWaitForLanding(FFrame &Stack, void *const Result);
    void execRemoveController(FFrame &Stack, void *const Result);
    void execStopWaiting(FFrame &Stack, void *const Result);
    void execWaitForLanding(FFrame &Stack, void *const Result);

    FName PreviousState;
    APawn *Pawn;
    INT PlayerNum;
    FLOAT SightCounter;
    FLOAT FovAngle;
    FLOAT Handedness;
    BITFIELD bIsPlayer : 1;
    BITFIELD bGodMode : 1;
    BITFIELD bLOSflag : 1;
    BITFIELD bCanOpenDoors : 1;
    BITFIELD bCanDoSpecial : 1;
    BITFIELD bAdjusting : 1;
    BITFIELD bPreparingMove : 1;
    BITFIELD bControlAnimations : 1;
    BITFIELD bEnemyInfoValid : 1;
    BITFIELD bNotifyApex : 1;
    BITFIELD bUsePlayerHearing : 1;
    BITFIELD bJumpOverWall : 1;
    BITFIELD bEnemyAcquired : 1;
    BITFIELD bSoaking : 1;
    BITFIELD bHuntPlayer : 1;
    BITFIELD bAllowedToTranslocate : 1;
    BITFIELD bAllowedToImpactJump : 1;
    BYTE bRun;
    BYTE bFire;
    BYTE bAltFire;
    FVector AdjustLoc;
    AController *nextController;
    FLOAT Stimulus;
    FLOAT MoveTimer;
    AActor *MoveTarget;
    FVector Destination;
    AActor *Focus;
    AMover *PendingMover;
    FLOAT MinHitWall;
    INT AcquisitionYawRate;
    APawn *Enemy;
    AActor *Target;
    FVector LastSeenPos;
    FVector LastSeeingPos;
    FLOAT LastSeenTime;
    FStringNoInit VoiceType;
    FLOAT OldMessageTime;
    UClass *PlayerReplicationInfoClass;
    APlayerReplicationInfo *PlayerReplicationInfo;
    UClass *PawnClass;
    UClass *PreviousPawnClass;
    FLOAT GroundPitchTime;
    APlayerStart *StartSpot;
    FVector MonitorStartLoc;
    APawn *MonitoredPawn;
    FLOAT MonitorMaxDistSq;
    AActor *LastFailedReach;
    FLOAT FailedReachTime;
    FVector FailedReachLocation;
};

// Engine.PlayerController, 0x604 bytes
class APlayerController : public AController {
public:
    static void InternalConstructor(void *Mem);
    virtual ~APlayerController();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PostScriptDestroyed();
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);
    virtual void CheckHearSound(AActor *SoundMaker, INT Id, USound *Sound,
        const FVector &Parameters, FLOAT Radius, UBOOL bAttenuate, UBOOL bUnused);
    virtual AActor *GetViewTarget();
    virtual UBOOL IsLocalPlayerController();
    virtual UBOOL WantsLedgeCheck();
    virtual UBOOL AbandonMove();
    virtual void PlayerCalcView(AActor *&ViewActor, FVector &CameraLocation,
        FRotator &CameraRotation, UBOOL bUpdate);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void SetViewTarget(AActor *NewViewTarget);
    FString GetPlayerNetworkAddress();

    // Events: each calls the script function of its name.
    void eventClientMessage(const FString &S, FName Type = NAME_None);
    void eventClientSetViewTarget(AActor *A);
    void eventPlayerTick(FLOAT DeltaTime);
    void eventPunkBusterCheckPlayer(const FString &_globalId);
    void eventClientHearSound(AActor *Actor, INT Id, USound *S, FVector SoundLocation,
        FVector Parameters, UBOOL Attenuate, INT BoneIdx);
    void eventClientSetGameVoiceChatQuality(BYTE _quality);
    void eventInitInputSystem();
    UBOOL eventIsSpectating();
    void eventPlayerIsChatting();
    void eventPreClientTravel();
    void eventServerChangeVoiceChatter(APlayerController *Player, UBOOL Add);
    void eventServerGetVoiceChatters(APlayerController *Player);
    void eventServerSetVoiceChatQuality(BYTE _quality);

    // Functions that scripts call.
    void execAmIMutedForVoiceChatter(FFrame &Stack, void *const Result);
    void execChangeVoiceChatter(FFrame &Stack, void *const Result);
    void execClientHearSound(FFrame &Stack, void *const Result);
    void execClientTravel(FFrame &Stack, void *const Result);
    void execClientValidate(FFrame &Stack, void *const Result);
    void execConsoleCommand(FFrame &Stack, void *const Result);
    void execCopyToClipboard(FFrame &Stack, void *const Result);
    void execDisconnect(FFrame &Stack, void *const Result);
    void execEnterVoiceChat(FFrame &Stack, void *const Result);
    void execExit(FFrame &Stack, void *const Result);
    void execFindStairRotation(FFrame &Stack, void *const Result);
    void execGetEntryLevel(FFrame &Stack, void *const Result);
    void execGetPBConnectStatus(FFrame &Stack, void *const Result);
    void execGetPlayerNetworkAddress(FFrame &Stack, void *const Result);
    void execGetServerNetworkAddress(FFrame &Stack, void *const Result);
    void execGetVoiceMask(FFrame &Stack, void *const Result);
    void execGetVoiceToSpeakersState(FFrame &Stack, void *const Result);
    void execLeaveVoiceChat(FFrame &Stack, void *const Result);
    void execMuteMeForVoiceChatter(FFrame &Stack, void *const Result);
    void execMuteVoiceChatter(FFrame &Stack, void *const Result);
    void execNativeGlobalPlayerCalcView(FFrame &Stack, void *const Result);
    void execOutputVoiceToSpeakers(FFrame &Stack, void *const Result);
    void execPasteFromClipboard(FFrame &Stack, void *const Result);
    void execServerValidationResponse(FFrame &Stack, void *const Result);
    void execSetViewTarget(FFrame &Stack, void *const Result);
    void execSetVoiceChatQuality(FFrame &Stack, void *const Result);
    void execSetVoiceChatterId(FFrame &Stack, void *const Result);
    void execSetVoiceLoopBack(FFrame &Stack, void *const Result);
    void execSetVoiceMask(FFrame &Stack, void *const Result);
    void execStartFadeEffect(FFrame &Stack, void *const Result);
    void execUpdateURL(FFrame &Stack, void *const Result);
    void execresetConnectionPing(FFrame &Stack, void *const Result);

    FMatrix RenderWorldToCamera;
    FVector FixedLocation;
    FVector FlashScale;
    FVector FlashFog;
    FColor LastDistanceFogColor;
    FLOAT LastDistanceFogStart;
    FLOAT LastDistanceFogEnd;
    FLOAT CurrentDistanceFogEnd;
    FLOAT TimeSinceLastFogChange;
    INT LastZone;
    FVector LastViewOrigin;
    FVector MaxShakeOffset;
    FVector ShakeOffsetRate;
    FVector ShakeOffset;
    FVector ShakeOffsetTime;
    FVector FailedPathStart;
    FColor ProgressColor[4];
    FRotator FixedRotation;
    UPlayer *Player;
    FLOAT MaxResponseTime;
    FLOAT WaitDelay;
    FLOAT fNormePadMove;
    FLOAT fNormePadCam;
    FLOAT fNormePadCamSmoothee;
    FLOAT fTurnValue;
    FLOAT fLookUpValue;
    FLOAT fPadXMaxLu;
    FLOAT fPadYMaxLu;
    INT iDontUpdatePadInput;
    FLOAT aBaseY;
    FLOAT aMouseX;
    FLOAT aMouseY;
    FLOAT aForward;
    FLOAT aTurn;
    FLOAT aStrafe;
    FLOAT aUp;
    FLOAT aLookUp;
    INT ShowFlags;
    INT Misc1;
    INT Misc2;
    INT RendMap;
    FLOAT OrthoZoom;
    AActor *ViewTarget;
    AController *RealViewTarget;
    FLOAT DesiredFOV;
    FLOAT DefaultFOV;
    FLOAT CrossEyedFactor;
    FLOAT SquintingFactor;
    INT DoGlow;
    FLOAT SoundWaveDistanceToCamera;
    FLOAT RemanenceBlendFactor;
    FColor FlashColor;
    AHUD *myHUD;
    USound *Song;
    FLOAT CurrentTimeStamp;
    FLOAT LastUpdateTime;
    FLOAT ServerTimeStamp;
    FLOAT TimeMargin;
    FLOAT ClientUpdateTime;
    FLOAT MaxTimeMargin;
    FStringNoInit ProgressMessage[4];
    FLOAT ProgressTimeOut;
    FStringNoInit ViewingFrom;
    FStringNoInit OwnCamera;
    AGameReplicationInfo *GameReplicationInfo;
    FLOAT MaxShakeRoll;
    FLOAT ShakeRollRate;
    FLOAT ShakeRollTime;
    INT EnemyTurnSpeed;
    INT GroundPitch;
    UCheatManager *CheatManager;
    UClass *CheatClass;
    UPlayerInput *PlayerInput;
    UClass *InputClass;
    ASecurity *PlayerSecurity;
    FLOAT ForcePrecacheTime;
    FLOAT LastPingUpdate;
    FLOAT fSensibiliteSouris;
    FLOAT fDateLastShootedPawn;
    AActor *VoiceChatTarget;
    TArrayNoInit<AActor *> MutedPlayers;
    BYTE BT_Left;
    BYTE BT_Right;
    BYTE BT_Up;
    BYTE BT_Down;
    BYTE BT_PrevItem;
    BYTE BT_NextItem;
    BYTE bStepOneFrame;
    BYTE DoubleClickDir;
    BYTE Transition;
    BITFIELD bBehindView : 1;
    BITFIELD bFrozen : 1;
    BITFIELD bPressedJump : 1;
    BITFIELD bDoubleJump : 1;
    BITFIELD bUpdatePosition : 1;
    BITFIELD bIsTyping : 1;
    BITFIELD bJumpStatus : 1;
    BITFIELD bUpdating : 1;
    BITFIELD bCheatFlying : 1;
    BITFIELD UseFixedVisibility : 1;
    BITFIELD bForcePrecache : 1;
    BITFIELD bCaptureRemanence : 1;
    BITFIELD bIsInInventoryMode : 1;
    BITFIELD bLoadingInProgress : 1;
    BITFIELD bIAmClient : 1;
    BITFIELD m_bPBPlayerChecked : 1;
    BITFIELD allowVoiceChat : 1;
    FStringNoInit m_szGlobalID;
    INT iPBEnabled;
    void eventRecoveredServerConnection(INT ConnectionId);          // argument name invented
};

#endif
