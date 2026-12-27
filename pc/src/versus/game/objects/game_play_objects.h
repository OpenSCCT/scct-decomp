// game_play_objects.h -- the objects of a map that take part in the match
// Member names, types and offsets are those of the script packages. So are the class sizes.
#ifndef VERSUS_GAME_OBJECTS_GAME_PLAY_OBJECTS_H
#define VERSUS_GAME_OBJECTS_GAME_PLAY_OBJECTS_H

#include "../../actor/actor.h"
#include "../../core/string_no_init.h"

class AEmitter;
class ASBasePawn;
class ASGPOControl;
class ASInteractObject;
class ASLaserBeam;
class ASMalfunctionEmitter;
class ASPAWNDEFENSE;
class ASPickupInteraction;
class ASPlayerController;
class ASProjoLight;
class ASTriggerLight;
class UParticleEmitter;
class UTexScaler;

// SBase.SBasicGamePlayObject, 0x344 bytes
class ASBasicGamePlayObject : public AActor {
public:
    virtual ~ASBasicGamePlayObject();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    UBOOL eventAcceptStickableGPO();
    void eventRemoveFromHud();
    void eventAddOnHud();

    FName ChaffLockPreviousState;
    BYTE UsableBy;
    ASInteractObject *InteractionObj;
    UClass *InteractionClass;
    FStringNoInit sDescriptionText;
    BYTE TriggerMethode;
    ASGPOControl *ERControl;
    USound *DestroySound;
    USound *TakeDamageSound;
    FLOAT fInteractionRadius;
    FLOAT fInteractionHeight;
    INT HitPoints;
    INT iPriority;
    INT iAttenteAvantActivation;
    INT iAttenteAvantDesactivation;
    INT StickyNeutralizationTime;
    BITFIELD bStickyDamageIsLikeChaff : 1;
    BITFIELD bDamageable : 1;
    BITFIELD bInitialyUsable : 1;
    BITFIELD bTriggerOnceOnly : 1;
    BITFIELD bInteractInFront : 1;
    BITFIELD bCanBeChaffed : 1;
    BITFIELD bSecondaryObjective : 1;
};

// SBase.SAmmoStock, 0x344 bytes
class ASAmmoStock : public ASBasicGamePlayObject {
public:
    virtual ~ASAmmoStock();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SCamera, 0x3c0 bytes
class ASCamera : public ASBasicGamePlayObject {
public:
    virtual ~ASCamera();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL CheckPresence();

    // Functions that scripts call.
    void execCheckPresence(FFrame &Stack, void *const Result);

    FVector DetectedLocation;
    FRotator CameraDesiredRotation;
    FRotator InitialRotation;
    FLOAT fCheckPeriode;
    FLOAT WallSupportHeatIntensity;
    FLOAT VisibilityConeAngle;
    FLOAT VisibilityMaxDistance;
    FLOAT DetectionDelay;
    FLOAT VisibilityConeAngleCos;
    FLOAT fDetectionTime;
    AActor *AlertOnEventFrom;
    UStaticMesh *WallSupportStaticmesh;
    ASBasicGamePlayObject *WallSupport;
    USound *CamDzzz;
    USound *CamBipbip;
    APawn *DetectedPawn;
    UMaterial *LightRed;
    UMaterial *LightGreen;
    UMaterial *LightOff;
    AEmitter *MalfunctionEmitter;
    INT PatrolDirection;
    INT PatrolAngle;
    INT RotationVelocity;
    BYTE LightState;
    BYTE LocalLightState;
    BITFIELD bAutoWallSupport : 1;
    BITFIELD bSomethingIsDetected : 1;
    BITFIELD bHighVisibilityRange : 1;
};

// SBase.SFlaque, 0x348 bytes
class ASFlaque : public ASBasicGamePlayObject {
public:
    virtual ~ASFlaque();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT variation;
};

// SBase.SGamePlayObject.SpawnInfo
struct FSpawnInfo {
    UClass *SpawnClass;
    INT MinPercent;
    INT MaxPercent;
    UParticleEmitter *SpawnParticle;
    BITFIELD Scaled : 1;
    AActor *SpawnedActor;
};

// SBase.SGamePlayObject.DamagedMesh
struct FDamagedMesh {
    UStaticMesh *StaticMesh;
    INT Percent;
    BITFIELD bDisableCollision : 1;
    UMaterial *Skin;
    FName Event;
    BYTE EventType;
};

// SBase.SGamePlayObject, 0x3c4 bytes
class ASGamePlayObject : public ASBasicGamePlayObject {
public:
    virtual ~ASGamePlayObject();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void CallScriptFunc(UObject *Object, FName FunctionName, void *Parms);
    void ProcessDamage(INT Damage);

    // Events: each calls the script function of its name.
    void eventKillDamageEmitter(INT i);
    void eventSpawnDamageEmitter(INT i);
    void eventStoppedMoving();
    void eventWaitReset();

    // Functions that scripts call.
    void execNativeHitWall(FFrame &Stack, void *const Result);
    void execProcessDamage(FFrame &Stack, void *const Result);

    ASPickupInteraction *PickupInteraction;
    UStaticMesh *TriggeredMesh;
    UStaticMesh *InitialStaticMesh;
    UMaterial *TriggeredSkin;
    UMaterial *InitialSkin;
    TArrayNoInit<FSpawnInfo> SpawnableObjects;
    TArrayNoInit<FDamagedMesh> DamagedMeshes;
    TArrayNoInit<ASTriggerLight *> ObjectLights;
    BYTE DamageActorType;
    TArrayNoInit<BYTE> TakeDamageTypes;
    TArrayNoInit<AActor *> DestroyOnEventFrom;
    USound *BounceSound;
    FName OnResetEvent;
    BYTE OnResetEventType;
    INT DamageActorRange;
    INT DamageActorPoints;
    INT PercentDamageRefillable;
    INT ResetDamageTime;
    INT ShakeRange;
    INT InitialHitPoints;
    INT OriginalColHeight;
    BITFIELD bPickable : 1;
    BITFIELD bPushable : 1;
    BITFIELD bCanDamageActor : 1;
    BITFIELD InitialBlockActors : 1;
    BITFIELD InitialBlockPlayers : 1;
    BITFIELD bAlreadyDestroyed : 1;
};

// SBase.SInterrupteur, 0x37c bytes
class ASInterrupteur : public ASBasicGamePlayObject {
public:
    virtual ~ASInterrupteur();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FRotator UseRelativeRotation;
    FVector UseRelativeLocation;
    USound *InteractionSound;
    FStringNoInit sWarnHackingText;
    INT iHackingTime;
    BITFIELD bMaintainsSwitch : 1;
    BITFIELD bInitialyActive : 1;
    INT iReusableTime;
    BITFIELD bInitialSecondaryObjective : 1;
};

// SBase.SLaserTrigger, 0x388 bytes
class ASLaserTrigger : public ASBasicGamePlayObject {
public:
    virtual ~ASLaserTrigger();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void AdjustScale(FVector LaserStart);

    // Functions that scripts call.
    void execAdjustScale(FFrame &Stack, void *const Result);
    void execCheckPresence(FFrame &Stack, void *const Result);

    FVector LaserEndLocation;
    UStaticMesh *LaserStaticmesh;
    ASLaserBeam *Laser;
    UTexScaler *LaserScaler;
    UMaterial *LaserSkin;
    UClass *DetectedClass;
    FLOAT fCheckFrequency;
    INT LaserLength;
    BYTE SpawnPerCent;
    BITFIELD bHideLaserInNormalVision : 1;
    FVector PrevLaserEndLocation;
    BITFIELD bLaserHidden : 1;
    BITFIELD bIsBroken : 1;
    ASMalfunctionEmitter *MalfunctionEmitter;
};

// SBase.SNoiseEmitter.EmittedSound
struct FEmittedSound {
    USound *SoundResource;
    INT Radius;
};

// SBase.SNoiseEmitter, 0x394 bytes
class ASNoiseEmitter : public ASBasicGamePlayObject {
public:
    virtual ~ASNoiseEmitter();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FEmittedSound ActionSounds[4];
    USound *WalkingSounds[3];
    ASPlayerController *Owner;
    FLOAT fSpeed;
    FLOAT fVal;
    FLOAT fNoiseCoeff;
    FLOAT fMaxDistToJam;
    INT iHackFakeDuration;
    INT iLastFakeUpdateTime;
    INT iStartedFakeTime;
    INT iTriggeredAlarmDuration;
};

// SBase.SOrientableObject, 0x3a8 bytes
class ASOrientableObject : public ASBasicGamePlayObject {
public:
    virtual ~ASOrientableObject();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FVector PitchConstraint;
    FVector YawConstraint;
    FVector RollConstraint;
    INT iReplicatedPitch;
    INT iReplicatedYaw;
    INT iPitch;
    INT iYaw;
    FLOAT LastSoundUpdate;
    USound *RotationSound;
    USound *ActivationSound;
    USound *DesactivationSound;
    USound *ZoomSoundIn;
    USound *ZoomSoundOut;
    BITFIELD bPlayRotationSound : 1;
    BITFIELD bPlayZoomInSound : 1;
    BITFIELD bPlayZoomOutSound : 1;
    FLOAT fVisionFOV;
    FLOAT fOldVisionFOV;
    FLOAT fMinFOV;
    FLOAT fMaxFOV;
    FLOAT fCoeffZoomSpeed;
};

// SBase.SProjoFixe, 0x3bc bytes
class ASProjoFixe : public ASOrientableObject {
public:
    virtual ~ASProjoFixe();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FVector CameraOffset;
    BITFIELD bInUse : 1;
    ASProjoLight *SLight;
};

// SBase.SStickyCam, 0x3c0 bytes
class ASStickyCam : public ASOrientableObject {
public:
    virtual ~ASStickyCam();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT fDateLastCheck;
    INT Smoke_NbDoses;
    FLOAT Smoke_RefillRate;
    FLOAT Smoke_ReusabilityPeriod;
    INT NextUseTime;
    USound *SpawnGasSound;
};

// SBase.SCamNetwork, 0x438 bytes
class ASCamNetwork : public ASStickyCam {
public:
    virtual ~ASCamNetwork();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execAuthorizeEnergy(FFrame &Stack, void *const Result);
    void execComputeEnergyLevel(FFrame &Stack, void *const Result);
    void execServerFire(FFrame &Stack, void *const Result);

    ASCamNetwork *NextCam;
    ASCamNetwork *PrevCam;
    FStringNoInit CamName;
    BITFIELD bFirstCam : 1;
    FStringNoInit tCamAlreadyInUse;
    ASBasePawn *aUsedByPawn;
    INT iCurrentVisionMode;
    INT iChangeToThisVisionMode;
    INT iReplicatedVisionMode;
    FLOAT ReloadTime;
    INT BaseDamage;
    FLOAT RateOfFire;
    INT EnergyNeeded;
    INT EnergyLevelMax;
    INT EnergyRefillAmount;
    FLOAT EnergyLevel;
    FLOAT EnergyRefill;
    FLOAT LastShot;
    INT MuzzleCount;
    INT MyMuzzleCount;
    USound *FireSingleShotSound;
    USound *EmptySound;
    UMaterial *mEMF;
    UMaterial *mMotion;
    UMaterial *mOn;
    UMaterial *mOff;
};

// SBase.SProjMarqueurSpy, 0x358 bytes
class ASProjMarqueurSpy : public ASBasicGamePlayObject {
public:
    virtual ~ASProjMarqueurSpy();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventRemoveActorInList(ASPAWNDEFENSE *ActorToRemove);

    INT TempsMarqueur;
    FLOAT fDetectionRadius;
    TArrayNoInit<ASPAWNDEFENSE *> DetectedActor;
};

// SBase.SSprinkler, 0x35c bytes
class ASSprinkler : public ASBasicGamePlayObject {
public:
    virtual ~ASSprinkler();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT WetVolumeZOffset;
    FLOAT WetVolumeHeight;
    FLOAT WetVolumeRadius;
    INT Duration;
    AEmitter *WaterEmitter;
    ASFlaque *Flaque;
};

// SBase.SVolumetricSensor, 0x37c bytes
class ASVolumetricSensor : public ASBasicGamePlayObject {
public:
    virtual ~ASVolumetricSensor();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventLightStateChange();

    TArrayNoInit<AVolume *> Volumes;
    INT MinDetectedVelocity;
    FLOAT DetectionDelay;
    UClass *DetectedClass;
    INT CurrentIndex;
    AActor *DetectedActor;
    UMaterial *LightRed;
    UMaterial *LightGreen;
    UMaterial *LightOff;
    ASMalfunctionEmitter *MalfunctionEmitter;
    BYTE bLightState;
    BYTE bLocalLightState;
    BITFIELD bHighVisibilityRange : 1;
};

#endif
