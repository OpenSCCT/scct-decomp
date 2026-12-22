// versus_actor_script_classes.h -- the engine actor classes with every script member named.
//
// Member names, types and offsets come from the retail script packages; the slots are the ones the
// retail virtual function tables hold. unk_ ranges have no script declaration.
#ifndef VERSUS_ACTOR_SCRIPT_CLASSES_H
#define VERSUS_ACTOR_SCRIPT_CLASSES_H

#include "versus_build.h"
#include "unreal_types.h"
#include "unreal_math.h"
#include "unreal_containers.h"

enum EName {
#define REGISTER_NAME(symbol, index, flags, text) NAME_##symbol = index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

class FName {
public:
    INT Index;
    FName() {}
    FName(EName Name) : Index(Name) {}
    INT GetIndex() const { return Index; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

struct FBox {
    FVector Min;
    FVector Max;
};

struct FMatrix {
    FLOAT M[4][4];
};

struct FPointRegion {
    class AZoneInfo *Zone;
    INT iLeaf;
    INT ZoneNumber;
};

class FArchive;
class FOutputDevice;
class UClass;
class UFunction;
class UProperty;
class UPackageMap;
class UActorChannel;
struct FFrame;
struct FGuid;
struct FPropertyRetirement;

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

#pragma pack(push, 4)
struct FStateFrame {
    BYTE unk_0[0x1c];
    unsigned __int64 ProbeMask;
};
#pragma pack(pop)

// Core.Object: 0x28 bytes
class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, FName Package,
                                     FName Group, FName ObjectName, UBOOL ExactClass);
    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);
    UBOOL IsA(UClass *SomeBase) const;
    UBOOL IsProbing(FName ProbeName) const
    {
        return ProbeName.GetIndex() < 300 || ProbeName.GetIndex() >= 364 || !StateFrame
            || (StateFrame->ProbeMask
                & ((unsigned __int64)1 << (ProbeName.GetIndex() - 300)));
    }

    INT Index;
    UObject *HashNext;
    FStateFrame *StateFrame;
    BYTE unk_10[8];
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};

class UField : public UObject {
public:
    virtual ~UField();
    virtual void AddCppProperty(UProperty *Property);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

// Core.Class: 0x114 bytes
class UClass : public UField {
public:
    BYTE unk_30[0xac - 0x30];
    TArray<BYTE> Defaults;
    BYTE unk_b8[0x114 - 0xb8];
};

#include "versus_property.h"

// Engine.Actor: 0x2f8 bytes, 78 virtual functions
class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();

    FMatrix HardRelMatrix;
    FVector OctreeBoxCenter;
    FVector OctreeBoxRadii;
    FVector Location;
    FVector Velocity;
    FVector Acceleration;
    FVector RelativeLocation;
    FVector DrawScale3D;
    FVector PrePivot;
    FBox OctreeBox;
    FRotator Rotation;
    FRotator RelativeRotation;
    FLOAT LightBrightness;
    FLOAT LightRadius;
    class UStaticMesh *StaticMesh;
    class AActor *Owner;
    class AActor *Base;
    BYTE ActorNetChannels[0x20];
    BYTE ActorRenderData[0x4];
    BYTE LightRenderData[0x4];
    INT RenderRevision;
    TArray<struct FBatchReference> StaticSectionBatches;
    class UEchelonLightingMaterial *EchelonLightMaterial;
    FLOAT NearPlaneRatio;
    FLOAT EchelonRange;
    FLOAT SpotHeight;
    FLOAT SpotWidth;
    FLOAT EchelonBias;
    FLOAT EchelonNormalInfluence;
    INT perspectiveViewSlideBack;
    class UStaticMesh *LightBeamMesh;
    FLOAT LightBeamFalloffScale;
    INT FrustumPointer;
    FLOAT HeatOpacity;
    FLOAT HeatRadius;
    FLOAT HeatIntensity;
    FLOAT EMFIntensity;
    FLOAT EMFOpacity;
    INT NetTag;
    FLOAT NetUpdateTime;
    FLOAT NetUpdateFrequency;
    FLOAT NetPriority;
    class APawn *Instigator;
    class USound *AmbientSound;
    INT m_AmbientSoundRequest;
    class ALevelInfo *Level;
    class ULevel *XLevel;
    FLOAT LifeSpan;
    FPointRegion Region;
    FLOAT TimerRate;
    class UMesh *Mesh;
    FLOAT LastRenderTime;
    TArray<INT> Leaves;
    FLOAT TimerCounter;
    class UMeshInstance *MeshInstance;
    FLOAT LODBias;
    TArray<class AActor *> Touching;
    TArray<INT> OctreeNodes;
    class AActor *Deleted;
    FLOAT LatentFloat;
    INT CollisionTag;
    INT JoinedTag;
    TArray<class AActor *> Attached;
    TArray<struct FProjectorRenderInfoPtr> Projectors;
    TArray<struct FStaticMeshProjectorRenderInfoPtr> StaticMeshProjectors;
    class UMaterial *Texture;
    class UStaticMeshInstance *StaticMeshInstance;
    class UStaticMeshInstance *StaticMeshInstanceOnPSX2;
    class UStaticMeshInstance *StaticMeshInstanceOnXBOX;
    class UModel *Brush;
    FLOAT DrawScale;
    TArray<class UMaterial *> Skins;
    class UMaterial *RepSkin;
    class UConvexVolume *AntiPortal;
    FLOAT CullDistance;
    FLOAT ScaleGlow;
    TArray<class AActor *> IgnoredEchelonLights;
    FLOAT CollisionRadius;
    FLOAT CollisionHeight;
    FLOAT SoundRadius;
    FLOAT TransientSoundVolume;
    FLOAT TransientSoundRadius;
    FLOAT Mass;
    FRotator RotationRate;
    FRotator DesiredRotation;
    class AActor *PendingTouch;
    FLOAT ForceRadius;
    FLOAT ForceScale;
    class UClass *MessageClass;
    BYTE SimAnim[0x8];
    FName ForcedVisibilityZoneTag;
    FName SoundBone;
    FName AttachmentBone;
    FName Tag;
    FName Event;
    FName InitialState;
    FName Group;
    FName AttachTag;
    BYTE Platform;
    BYTE LightType;
    BYTE LightEffect;
    BYTE LightHue;
    BYTE LightSaturation;
    BYTE LightPeriod;
    BYTE LightPhase;
    BYTE LightCone;
    BYTE Physics;
    BYTE DrawType;
    BYTE ShadowZBufferWidthType;
    BYTE ShadowZBufferHeightType;
    BYTE LightBeamInitialAlpha;
    BYTE RemoteRole;
    BYTE Role;
    BYTE StaticFilterState;
    BYTE AmbientGlow;
    BYTE MaxLights;
    BYTE Style;
    BYTE SoundVolume;
    BYTE SoundPitch;
    BYTE SoundOcclusion;
    BYTE ForceType;
    BYTE GlassEffect;
    BITFIELD bMustInitNetChannels : 1;
    BITFIELD bPerPixelLight : 1;
    BITFIELD bSpecialLit : 1;
    BITFIELD bActorShadows : 1;
    BITFIELD bCorona : 1;
    BITFIELD bLightingVisibility : 1;
    BITFIELD bTorchLightHack : 1;
    BITFIELD bUseDynamicLights : 1;
    BITFIELD bLightChanged : 1;
    BITFIELD bAffectOwnZoneOnly : 1;
    BITFIELD bSideFadeEffect : 1;
    BITFIELD bStatic : 1;
    BITFIELD bHidden : 1;
    BITFIELD bHideInNormalVision : 1;
    BITFIELD bNoDelete : 1;
    BITFIELD bDeleteMe : 1;
    BITFIELD bTicked : 1;
    BITFIELD bDynamicLight : 1;
    BITFIELD bTimerLoop : 1;
    BITFIELD bOnlyOwnerSee : 1;
    BITFIELD bHighDetail : 1;
    BITFIELD bSuperHighDetail : 1;
    BITFIELD bOnlyDrawIfAttached : 1;
    BITFIELD bStasis : 1;
    BITFIELD bWorldGeometry : 1;
    BITFIELD bAcceptsProjectors : 1;
    BITFIELD bOrientOnSlope : 1;
    BITFIELD bOnlyAffectPawns : 1;
    BITFIELD bDisableSorting : 1;
    BITFIELD bIgnoreEncroachers : 1;
    BITFIELD bShowOctreeNodes : 1;
    BITFIELD bWasSNFiltered : 1;
    BITFIELD bNetTemporary : 1;
    BITFIELD bOnlyRelevantToOwner : 1;
    BITFIELD bNetDirty : 1;
    BITFIELD bAlwaysRelevant : 1;
    BITFIELD bReplicateInstigator : 1;
    BITFIELD bReplicateMovement : 1;
    BITFIELD bSkipActorPropertyReplication : 1;
    BITFIELD bUpdateSimulatedPosition : 1;
    BITFIELD bTearOff : 1;
    BITFIELD bOnlyDirtyReplication : 1;
    BITFIELD bReplicateAnimations : 1;
    BITFIELD bNetInitialRotation : 1;
    BITFIELD bCompressedPosition : 1;
    BITFIELD bAlwaysZeroBoneOffset : 1;
    BITFIELD bIsPerspective : 1;
    BITFIELD bInversZTest : 1;
    BITFIELD bEMFIsOn : 1;
    BITFIELD UsesLightBeam : 1;
    BITFIELD bHardAttach : 1;
    BITFIELD bFullVolume : 1;
    BITFIELD bBulletGoTru : 1;
    BITFIELD bIsRealFire : 1;
    BITFIELD bApplyToStaticLighting : 1;
    BITFIELD bApplyToInGameLighting : 1;
    BITFIELD bUnlit : 1;
    BITFIELD bShadowCast : 1;
    BITFIELD bBlockInGameLights : 1;
    BITFIELD bStaticLighting : 1;
    BITFIELD bUseLightingFromBase : 1;
    BITFIELD bIgnoreEchelonLighting : 1;
    BITFIELD bIgnoreDynamicEchelonLighting : 1;
    BITFIELD bHurtEntry : 1;
    BITFIELD bGameRelevant : 1;
    BITFIELD bCollideWhenPlacing : 1;
    BITFIELD bTravel : 1;
    BITFIELD bMovable : 1;
    BITFIELD bDestroyInPainVolume : 1;
    BITFIELD bShouldBaseAtStartup : 1;
    BITFIELD bPendingDelete : 1;
    BITFIELD bAnimByOwner : 1;
    BITFIELD bOwnerNoSee : 1;
    BITFIELD bCanTeleport : 1;
    BITFIELD bClientAnim : 1;
    BITFIELD bAlwaysTick : 1;
    BITFIELD bCollideActors : 1;
    BITFIELD bCollideWorld : 1;
    BITFIELD bBlockActors : 1;
    BITFIELD bBlockPlayers : 1;
    BITFIELD bTryToMoveEncroachedActor : 1;
    BITFIELD bProjTarget : 1;
    BITFIELD bBlockZeroExtentTraces : 1;
    BITFIELD bBlockNonZeroExtentTraces : 1;
    BITFIELD bAutoAlignToTerrain : 1;
    BITFIELD bUseCylinderCollision : 1;
    BITFIELD bBlockKarma : 1;
    BITFIELD bNetNotify : 1;
    BITFIELD bBlockCamera : 1;
    BITFIELD bIgnoreOutOfWorld : 1;
    BITFIELD bBounce : 1;
    BITFIELD bFixedRotationDir : 1;
    BITFIELD bRotateToDesired : 1;
    BITFIELD bInterpolating : 1;
    BITFIELD bJustTeleported : 1;
    BITFIELD bNetInitial : 1;
    BITFIELD bNetOwner : 1;
    BITFIELD bNetRelevant : 1;
    BITFIELD bNoRepMesh : 1;
    BITFIELD bHiddenEd : 1;
    BITFIELD bHiddenEdGroup : 1;
    BITFIELD bDirectional : 1;
    BITFIELD bSelected : 1;
    BITFIELD bEdShouldSnap : 1;
    BITFIELD bEdSnap : 1;
    BITFIELD bTempEditor : 1;
    BITFIELD bScriptInitialized : 1;
    BITFIELD bLockLocation : 1;
    BITFIELD bUseRootMotionAdditionnalPhysics : 1;
    BITFIELD bIsABrush : 1;
    BITFIELD bIsAMover : 1;
    BITFIELD bIsAVolume : 1;
    BITFIELD bIsAPlayerController : 1;
    BITFIELD bIsAPawn : 1;
    BITFIELD bIsAProjectile : 1;
    BITFIELD bPlanarDepthSortingWithGlass : 1;
    BITFIELD bSeeThroughInMotionVision : 1;
    BITFIELD bCoronaUsesOrientation : 1;
};

// Engine.Controller: 0x3c4 bytes, 83 virtual functions
class AController : public AActor {
public:
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FName PreviousState;
    class APawn *Pawn;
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
    BITFIELD unk_310_b17 : 15;
    BYTE bRun;
    BYTE bFire;
    BYTE bAltFire;
    BYTE unk_317[0x1];
    FVector AdjustLoc;
    class AController *nextController;
    FLOAT Stimulus;
    FLOAT MoveTimer;
    class AActor *MoveTarget;
    FVector Destination;
    class AActor *Focus;
    class AMover *PendingMover;
    FLOAT MinHitWall;
    INT AcquisitionYawRate;
    class APawn *Enemy;
    class AActor *Target;
    FVector LastSeenPos;
    FVector LastSeeingPos;
    FLOAT LastSeenTime;
    FString VoiceType;
    FLOAT OldMessageTime;
    class UClass *PlayerReplicationInfoClass;
    class APlayerReplicationInfo *PlayerReplicationInfo;
    class UClass *PawnClass;
    class UClass *PreviousPawnClass;
    FLOAT GroundPitchTime;
    class APlayerStart *StartSpot;
    FVector MonitorStartLoc;
    class APawn *MonitoredPawn;
    FLOAT MonitorMaxDistSq;
    class AActor *LastFailedReach;
    FLOAT FailedReachTime;
    FVector FailedReachLocation;
};

// Engine.PlayerController: 0x604 bytes
class APlayerController : public AController {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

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
    class UPlayer *Player;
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
    class AActor *ViewTarget;
    class AController *RealViewTarget;
    FLOAT DesiredFOV;
    FLOAT DefaultFOV;
    FLOAT CrossEyedFactor;
    FLOAT SquintingFactor;
    INT DoGlow;
    FLOAT SoundWaveDistanceToCamera;
    FLOAT RemanenceBlendFactor;
    FColor FlashColor;
    class AHUD *myHUD;
    class USound *Song;
    FLOAT CurrentTimeStamp;
    FLOAT LastUpdateTime;
    FLOAT ServerTimeStamp;
    FLOAT TimeMargin;
    FLOAT ClientUpdateTime;
    FLOAT MaxTimeMargin;
    FString ProgressMessage[4];
    FLOAT ProgressTimeOut;
    FString ViewingFrom;
    FString OwnCamera;
    class AGameReplicationInfo *GameReplicationInfo;
    FLOAT MaxShakeRoll;
    FLOAT ShakeRollRate;
    FLOAT ShakeRollTime;
    INT EnemyTurnSpeed;
    INT GroundPitch;
    class UCheatManager *CheatManager;
    class UClass *CheatClass;
    class UPlayerInput *PlayerInput;
    class UClass *InputClass;
    class ASecurity *PlayerSecurity;
    FLOAT ForcePrecacheTime;
    FLOAT LastPingUpdate;
    FLOAT fSensibiliteSouris;
    FLOAT fDateLastShootedPawn;
    class AActor *VoiceChatTarget;
    TArray<class AActor *> MutedPlayers;
    BYTE BT_Left;
    BYTE BT_Right;
    BYTE BT_Up;
    BYTE BT_Down;
    BYTE BT_PrevItem;
    BYTE BT_NextItem;
    BYTE bStepOneFrame;
    BYTE DoubleClickDir;
    BYTE Transition;
    BYTE unk_5ed[0x3];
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
    BITFIELD unk_5f0_b17 : 15;
    FString m_szGlobalID;
    INT iPBEnabled;
};

// Engine.Mover: 0x4e8 bytes
class AMover : public AActor {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FVector SimOldPos;
    FVector SimInterpolate;
    FVector RealPosition;
    FVector KeyPos[8];
    FVector BasePos;
    FVector OldPos;
    FVector OldPrePivot;
    FVector SavedPos;
    FRotator KeyRot[8];
    FRotator BaseRot;
    FRotator OldRot;
    FRotator SavedRot;
    FLOAT fLastTimeMoverMoves;
    BYTE MoverEncroachType;
    BYTE unk_435[0x3];
    TArray<struct FSpecialBehavior> SpecialBehaviors;
    FLOAT OriginalDelayTime;
    FLOAT OriginalDelayTimeLastKey;
    FLOAT OriginalMoveTime;
    FLOAT OriginalStayOpenTime;
    FLOAT MoveTime;
    FLOAT StayOpenTime;
    FLOAT OtherTime;
    INT EncroachDamage;
    class AActor *SavedTrigger;
    FLOAT DamageThreshold;
    INT numTriggerEvents;
    class AMover *Leader;
    class AMover *Follower;
    FLOAT DelayTime;
    FLOAT DelayTimeLastKey;
    class USound *OpeningSound;
    class USound *OpenedSound;
    class USound *ClosingSound;
    class USound *ClosedSound;
    class USound *MoveAmbientSound;
    class USound *LoopSound;
    FLOAT PhysAlpha;
    FLOAT PhysRate;
    class APlayerStart *myMarker;
    INT ClientUpdate;
    TArray<class AAntiPortalActor *> AntiPortals;
    FName AntiPortalTag;
    FName CurrentState;
    FName PlayerBumpEvent;
    FName BumpEvent;
    FName ReturnGroup;
    FName OpeningEvent;
    FName OpenedEvent;
    FName ClosingEvent;
    FName ClosedEvent;
    FName LoopEvent;
    BYTE OriginalMoverEncroachType;
    BYTE MoverGlideType;
    BYTE BumpType;
    BYTE KeyNum;
    BYTE PrevKeyNum;
    BYTE NumKeys;
    BYTE WorldRaytraceKey;
    BYTE BrushRaytraceKey;
    BITFIELD bShouldLock : 1;
    BITFIELD bAllowLock : 1;
    BITFIELD bTriggerOnceOnly : 1;
    BITFIELD bSlave : 1;
    BITFIELD bUseTriggered : 1;
    BITFIELD bDamageTriggered : 1;
    BITFIELD bDynamicLightMover : 1;
    BITFIELD bUseShortestRotation : 1;
    BITFIELD bIsLeader : 1;
    BITFIELD bOpening : 1;
    BITFIELD bDelaying : 1;
    BITFIELD bClientPause : 1;
    BITFIELD bClosed : 1;
    BITFIELD bPlayerOnly : 1;
    BITFIELD bAutoDoor : 1;
    BITFIELD bNoAIRelevance : 1;
};

// Engine.Inventory: 0x338 bytes
class AInventory : public AActor {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString ItemName;
    FString ItemLongName;
    FString MagmaIconName;
    FString ItemDescription;
    INT IconU;
    INT IconV;
    INT Charge;
    BITFIELD CanQuickLaunch : 1;
};

// Engine.Info: 0x2f8 bytes
class AInfo : public AActor {
};

// Engine.ZoneInfo: 0x340 bytes
class AZoneInfo : public AInfo {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    class ASkyZoneInfo *SkyZone;
    class ASkyZoneInfo *ForcedSkyZone;
    FName ZoneTag;
    FString LocationName;
    BITFIELD bDistanceFog : 1;
    BITFIELD bClearToFogColor : 1;
    BITFIELD unk_310_b2 : 30;
    FColor m_RefAmbientColor;
    BYTE AmbientBrightness;
    BYTE AmbientHue;
    BYTE AmbientSaturation;
    BYTE unk_31b[0x1];
    FColor DistanceFogColor;
    FLOAT DistanceFogStart;
    FLOAT DistanceFogEnd;
    FLOAT DistanceFogBlendTime;
    class UI3DL2Listener *ZoneEffect;
    BITFIELD bLonelyZone : 1;
    BITFIELD unk_330_b1 : 31;
    TArray<class AZoneInfo *> ManualExcludes;
};

// Engine.LevelInfo: 0x55c bytes
class ALevelInfo : public AZoneInfo {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    class UTexture *pNoise0Gauss;
    class UTexture *pThermalTexture_A;
    class UTexture *pWhiteDotTexture;
    class UTexture *pOmniAtten2D;
    class UTexture *pSoundVisionBackground;
    class UTexture *pEMFTexture;
    class UEchelonLightingMaterial *DefaultEchelonLightMaterial;
    BYTE SnapshotCamera[0x38];
    TArray<struct FSnapCameraFloorStruct> MapFloors;
    class UTexture *pLinearAttenuationTexture;
    class UTexture *pLateAttenuationTexture;
    FLOAT ShadowDarknessScale;
    FLOAT TimeDilation;
    FLOAT TimeSeconds;
    INT Year;
    INT Month;
    INT Day;
    INT DayOfWeek;
    INT Hour;
    INT Minute;
    INT Second;
    INT Millisecond;
    FLOAT PauseDelay;
    FLOAT DecalStayScale;
    BYTE PhysicsDetailLevel;
    BYTE unk_3dd[0x3];
    FString Title;
    FString Author;
    FString LevelEnterText;
    FString LocalizedPkg;
    class APlayerReplicationInfo *Pauser;
    INT RecommendedNumPlayers;
    class ULevelSummary *Summary;
    FString VisibleGroups;
    FString SelectedGroups;
    BITFIELD bLonePlayer : 1;
    BITFIELD bBegunPlay : 1;
    BITFIELD bPlayersOnly : 1;
    BITFIELD bDropDetail : 1;
    BITFIELD bAggressiveLOD : 1;
    BITFIELD bStartup : 1;
    BITFIELD bCapFramerate : 1;
    BITFIELD bNeverPrecache : 1;
    BITFIELD unk_434_b8 : 24;
    BYTE DetailMode;
    BYTE unk_439[0x3];
    FVector CameraLocationDynamic;
    FVector CameraLocationTop;
    FVector CameraLocationFront;
    FVector CameraLocationSide;
    FRotator CameraRotationDynamic;
    class USound *Song;
    INT SendAtTime;
    BYTE GEActivationMask;
    BYTE MTVSlope;
    BYTE MTVOffset;
    BYTE GlowThreshold;
    FLOAT Brightness;
    class UTexture *Screenshot;
    class UTexture *DefaultTexture;
    class UTexture *WireframeTexture;
    class UTexture *WhiteSquareTexture;
    class UTexture *LargeVertex;
    INT HubStackLevel;
    BYTE LevelAction;
    BYTE unk_4a1[0x3];
    class AGameReplicationInfo *GRI;
    BYTE NetMode;
    BYTE unk_4a9[0x3];
    FString ComputerName;
    FString EngineVersion;
    FString MinNetVersion;
    FString PreCacheGame;
    class AGameInfo *Game;
    FLOAT DefaultGravity;
    class UTexture *BindingTex;
    class UTexture *HudTex;
    class UTexture *BindingTex_DEF;
    class UTexture *HudTex_DEF;
    FLOAT fDeathPawnHeight;
    TArray<INT> ActionPoints;
    INT NbPointsAttack;
    INT NbPointsDefense;
    class APlayerStart *NavigationPointList;
    class AController *ControllerList;
    class APlayerController *LocalPlayerController;
    FString NextURL;
    BITFIELD bNextItems : 1;
    BITFIELD unk_524_b1 : 31;
    FLOAT NextSwitchCountdown;
    INT waitedClients;
    class UObjectPool *ObjectPool;
    TArray<class UMaterial *> PrecacheMaterials;
    TArray<class UStaticMesh *> PrecacheStaticMeshes;
    FLOAT m_dT;
    BITFIELD stepOneFrame : 1;
    BITFIELD unk_550_b1 : 31;
    class ASImpactManager *ImpactManager;
    INT iPBEnabled;
};

#endif
