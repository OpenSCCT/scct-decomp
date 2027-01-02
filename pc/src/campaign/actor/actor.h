// actor.h -- AActor, the base class of everything that stands in a level
#ifndef CAMPAIGN_ACTOR_ACTOR_H
#define CAMPAIGN_ACTOR_ACTOR_H

#include "../core/containers.h"
#include "../engine/url.h"
#include "../object/object_enums.h"
#include "../object/object.h"
#include "../math/lin_interpol.h"
#include "../level/level_tick.h"
#include "../engine/event_names.h"
#include "../script/script_frame.h"

class AActor;
class AController;
struct FCheckResult;
class AEAIZone;
class AEInfoPoint;
class AEInteractObject;
class ALevelInfo;
class ALight;
class ANavMeshActor;
class APawn;
class APhysicsVolume;
class APlayerController;
class AVolume;
class AZoneInfo;
class CAdClientTargetInterface;
class UActorChannel;
class UAnimInfo;
class UClass;
class UConvexVolume;
class UEHkObject;
class ULevel;
class UMaterial;
class UMesh;
class UMeshInstance;
class UModel;
class UPackageMap;
class UPrimitive;
class UProjectorRenderInfo;
class URotationComponent;
class USound;
class UStaticMesh;
class UStaticMeshInstance;
class UTexture;
class UWeather;
class UWindMaker;
class hkContactPointAddedEvent;
struct FPropertyRetirement;
struct FWeatherState;
struct FZoneBits;

// Enumerations and structures of Engine.Actor, with the names of the script packages.
enum EDamageType {
    DM_None,
    DM_Electrostatic,
    DM_Ambient,
    DM_Fire,
    DM_Electrocution,
    DM_Knock,
    DM_Gas,
    DM_Stun,
    DM_Crush,
    DM_Knife,
    DM_GasStickyCam,
};

enum EColFlag {
    ECF_None,
    ECF_Detect,
    ECF_DetectCP,
    ECF_Block,
    ECF_BlockCP,
};

enum ESoundSlot {
    SLOT_SFX,
    SLOT_Barks,
    SLOT_Voice,
    SLOT_Interface,
    SLOT_Music,
    SLOT_Ambient,
    SLOT_VoiceHQ,
    SLOT_40Amb,
    SLOT_SFXNoOcc,
    SLOT_BarksSync,
};

enum EPhysics {
    PHYS_None,
    PHYS_Walking,
    PHYS_Falling,
    PHYS_Flying,
    PHYS_Rotating,
    PHYS_MovingBrush,
    PHYS_Trailer,
    PHYS_RootMotion,
    PHYS_Linear,
    PHYS_Fence,
    PHYS_Havok,
    PHYS_HavokRagdoll,
};

enum ETraceType {
    ETT_None,
    ETT_AsPlayer,
    ETT_AsNPC,
    ETT_AsProj,
    ETT_AsVision,
    ETT_AsEEV,
    ETT_AsNPCandPlayer,
};

enum EDrawType {
    DT_None,
    DT_Sprite,
    DT_Mesh,
    DT_Brush,
    DT_RopeSprite,
    DT_VerticalSprite,
    DT_Terraform,
    DT_SpriteAnimOnce,
    DT_StaticMesh,
    DT_DrawType,
    DT_Particle,
    DT_AntiPortal,
    DT_Rain,
};

enum ELightingSet {
    LGS_Other,
    LGS_Characters,
    LGS_Particles,
};

enum EObjectState {
    EObjectState_default,
    EObjectState_off,
    EObjectState_damaged,
};

enum ERenderStyle {
    STY_None,
    STY_Normal,
    STY_Masked,
    STY_Translucent,
    STY_Modulated,
    STY_Alpha,
    STY_Particle,
};

enum ETriggingType {
    TriggerAfterOpening,
    TriggerAfterClosing,
};

enum VisibilityRating {
    VIS_Invisible,
    VIS_Barely,
    VIS_Partially,
    VIS_Mostly,
    VIS_Fully,
};

enum eReactionAnimGroup {
    REACT_None,
    REACT_CuriousNoise,
    REACT_AlarmingNoise,
    REACT_DistantThreat,
    REACT_ImmediateThreat,
    REACT_CuriousObject,
    REACT_MovingObject,
    REACT_BrokenObject,
    REACT_SeeUnknownPerson,
    REACT_SeeBody,
    REACT_SeeGrenade,
    REACT_SeeWallMine,
    REACT_SeeLightsOut,
    REACT_Blinded,
    REACT_SearchFailed,
    REACT_SeeInterrogation,
    REACT_Surprised,
    REACT_AboutToDie,
    REACT_TempA,
    REACT_TempB,
    REACT_TempC,
    REACT_TempD,
};

enum eFishEyeType {
    eFishEyeType_Optic,
    eFishEyeType_Cam,
    eFishEyeType_NV,
    eFishEyeType_None,
};

enum eOpenDoorType {
    ODT_Normal,
    ODT_Side,
    ODT_Cautious,
    ODT_Kick,
};

enum EVolumeSize {
    EVS_Normal,
    EVS_Small,
    EVS_Tiny,
};

enum ePickLockQuadrant {
    PL_UpLeft,
    PL_UpRight,
    PL_DownLeft,
    PL_DownRight,
    PL_None,
};

enum eBulletType {
    BU_Standard,
    BU_Sniper,
    BU_Shotgun,
    BU_Shocker,
};

enum eInstigType {
    ITYPE_NoRestriction,
    ITYPE_Player,
    ITYPE_NPC,
    ITYPE_Pawn,
};

enum eGOMsgEvent {
    GOEV_Trigger,
    GOEV_TakeDamage,
    GOEV_Destructed,
    GOEV_Malfunction,
    GOEV_OBSOLETEDistantTrigger,
    GOEV_HackFailed,
    GOEV_HackSuccess,
    GOEV_Detection,
    GOEV_EEVScan,
    GOEV_EEVLaserDesignation,
    GOEV_EEVLaserMic,
    GOEV_EEVInterrupted,
    GOEV_Exit,
    GOEV_Enter,
    GOEV_EEVActionStart,
};

enum ERenderPriority {
    RP_LOW,
    RP_01,
    RP_02,
    RP_03,
    RP_04,
    RP_05,
    RP_06,
    RP_07,
    RP_MID,
    RP_09,
    RP_10,
    RP_11,
    RP_12,
    RP_13,
    RP_14,
    RP_15,
    RP_HIGH,
};

enum EColType {
    CT_None,
    CT_VisualMesh,
    CT_CollMesh,
    CT_VisualCollPrim,
    CT_BlockAll,
    CT_SeeTruBreakable,
    CT_SeeTruUnBreakable,
    CT_Touchable,
};

enum EValidToActorReturn {
    EVAR_True,
    EVAR_False,
    EVAR_Pending,
};

enum eFurnitureKind {
    FK_None,
    FK_Chair,
    FK_Bed,
};

enum eScannedActorType {
    SCAN_PlayerAndChangedPawns,
    SCAN_ChangedActors,
    SCAN_ChangedActorsAndPlayers,
    SCAN_ChangedActorsAndPawns,
};

enum eEEVActions {
    eEEVActions_None,
    eEEVActions_Scan,
    eEEVActions_RemoteAccess,
    eEEVActions_DistanceHack,
    eEEVActions_LaserDesignation,
};

enum eHackLevel {
    eHACKLevel_1,
    eHACKLevel_2,
    eHACKLevel_3,
    eHACKLevel_4,
    eHACKLevel_5,
    eHACKLevel_6,
    eHACKLevel_7,
    eHACKLevel_8,
    eHACKLevel_9,
};

enum EQuickLoadType {
    EQLoad_None,
    EQLoad_Slot1,
    EQLoad_Slot2,
    EQLoad_Slot3,
    EQLoad_MapStart,
};

enum ETransitionType {
    TRAN_None,
    TRAN_Investigate,
    TRAN_Alert,
    TRAN_Surprised,
};

enum ECamMode {
    ECM_Walking,
    ECM_STWPeek,
    ECM_FirstPerson,
    ECM_FirstPersonCr,
    ECM_Grab,
    ECM_GrabFP,
    ECM_Carry,
    ECM_CarryCr,
    ECM_Throw,
    ECM_ThrowCr,
    ECM_Sniping,
    ECM_EEV,
    ECM_HSphere,
    ECM_FSphere,
    ECM_HOH,
    ECM_HOHFU,
    ECM_HOHFP,
    ECM_Rapel,
    ECM_RapelFP,
    ECM_DoorPeekRight,
    ECM_DoorPeekLeft,
    ECM_SplitJump,
    ECM_SplitJumpFP,
    ECM_Vent,
    ECM_VentEEV,
    ECM_Dead,
    ECM_HOHFUFP,
    ECM_TeamShoulder,
    ECM_HangOver,
    ECM_TomoeNage,
    ECM_Shetland,
    ECM_ShetAndSam,
    ECM_SplitJumpEEV,
    ECM_TeamShoulderSniping,
};

enum eLookAtType {
    LANORMAL,
    LAHOH,
    LAMULT,
    LAHOHPM,
};

enum eAimAtType {
    AAFULL,
    AAVERT,
    AAHOH,
};

enum eClimbingHand {
    CHNONE,
    CHLEFT,
    CHRIGHT,
};

enum eRateOfFireMode {
    ROF_Single,
    ROF_Burst,
    ROF_Auto,
};

enum MapCountry {
    MC_LatinAmerica,
    MC_USA,
    MC_Korea,
    MC_Japan,
};

enum EForceType {
    FT_None,
    FT_DragAlong,
};

enum ESplitterType {
    SPLIT_X,
    SPLIT_Y,
    SPLIT_Z,
};

// Engine.Actor.sAffectedActor: 0x34 bytes
struct FsAffectedActor {
    AActor *TheActor;  // 0x0
    FVector InitialLocation;  // 0x4
    FRotator InitialRotation;  // 0x10
    FVector LocationAfter;  // 0x1c
    FRotator RotationAfter;  // 0x28
};

// Engine.Actor.sDefaultBehavior: 0x24 bytes
struct FsDefaultBehavior {
    BYTE GType;  // 0x0 GoalType
    AActor *PointId;  // 0x4
    FName NameId;  // 0x8
    FName Anim;  // 0xc
    AActor *Focus;  // 0x10
    ANavMeshActor *Nav;  // 0x14
    FName SubNavMesh;  // 0x18
    DWORD bTeleport : 1;  // 0x1c
    BYTE WaitFlag;  // 0x20 MoveFlags
};

// Engine.Actor.PointRegion: 0xc bytes
struct FPointRegion {
    AZoneInfo *Zone;  // 0x0
    INT iLeaf;  // 0x4
    BYTE ZoneNumber;  // 0x8

    FPointRegion() {}
    FPointRegion(AZoneInfo *InZone, INT InLeaf, BYTE InZoneNumber)      // 0x199160
        : Zone(InZone), iLeaf(InLeaf), ZoneNumber(InZoneNumber) {}
};

// Engine.Actor.MaterTransit: 0x8 bytes
struct FMaterTransit {
    BYTE materStateTarget;  // 0x0 EMaterialState
    FLOAT Time;  // 0x4
};

// Engine.Actor.sSpecialSearchInfo: 0x8 bytes
struct FsSpecialSearchInfo {
    AEInfoPoint *aEInfoPoint;  // 0x0
    FName Animation;  // 0x4
};

// Engine.Actor.sDynamicEvent: 0x7c bytes
struct FsDynamicEvent {
    FName ID;  // 0x0
    ANavMeshActor *AffectedNavMeshActor;  // 0x4
    TArray<FsAffectedActor> AffectedActors;  // 0x8
    TArray<FName> GEtoEnable;  // 0x14
    TArray<FName> GEtoDisable;  // 0x20
    TArray<INT> TrianglesToEnable;  // 0x2c
    TArray<INT> TrianglesToDisable;  // 0x38
    TArray<INT> TrianglesToSetJump;  // 0x44
    TArray<INT> TrianglesToSetCrouch;  // 0x50
    TArray<INT> TrianglesToRemoveInfo;  // 0x5c
    TArray<INT> BorderInfo;  // 0x68
    DWORD NPCSpecialCover : 1;  // 0x74
    DWORD UsePhysic : 1;
    DWORD bDone : 1;
    FLOAT LinearDelta;  // 0x78
};

// Engine.Actor.OrientedBox: 0x24 bytes
struct FOrientedBox {
    FVector Pos;  // 0x0
    FRotator Rot;  // 0xc
    FVector Size;  // 0x18
};

// Engine.Actor.stPatternEvent: 0x14 bytes
struct FstPatternEvent {
    BYTE EventType;  // 0x0 eGOMsgEvent
    FName PatternID;  // 0x4
    FName PatternLabel;  // 0x8
    BYTE InstigatorType;  // 0xc eInstigType
    DWORD SendJustOnce : 1;  // 0x10
};

// Engine.Actor.stAmmoPool: 0x10 bytes
struct FstAmmoPool {
    INT ClipAmmo;  // 0x0
    INT ClipCapacity;  // 0x4
    INT TotalAmmo;  // 0x8
    BYTE BulletType;  // 0xc eBulletType
};

// Engine.Actor.stPickLockInfo: 0x14 bytes
struct FstPickLockInfo {
    BYTE Combinaison[6];  // 0x0 ePickLockQuadrant
    FLOAT TimePerQuadrant;  // 0x8
    INT TiltPerQuadrant;  // 0xc
    FLOAT MoveThreshold;  // 0x10
};

// Engine.Actor.ECamParam: 0x70 bytes
struct FECamParam {
    FVector offset[3];  // 0x0
    FLOAT Distance[3];  // 0x24
    INT minYaw;  // 0x30
    INT maxYaw;  // 0x34
    INT minPitch;  // 0x38
    INT maxPitch;  // 0x3c
    FLOAT Damping;  // 0x40
    FLOAT interSpeed;  // 0x44
    FLOAT collInterSpeed;  // 0x48
    FLOAT targetXYSpeed;  // 0x4c
    FLOAT targetZSpeed;  // 0x50
    FLOAT twigX;  // 0x54
    FLOAT twigY;  // 0x58
    FLOAT twigZ;  // 0x5c
    FLOAT biasCut;  // 0x60
    FLOAT biasSlope;  // 0x64
    FLOAT offsetSpeed;  // 0x68
    DWORD useAngles : 1;  // 0x6c
    DWORD alignPawn : 1;
    DWORD usePitchCurve : 1;
    DWORD useCollTarget : 1;
    DWORD useCylColl : 1;
    DWORD useColl : 1;
    DWORD useVertTwig : 1;
    DWORD useHoriTwig : 1;
    DWORD useCamFlag : 1;
};

// Engine.Actor.EAIEvent: 0x94 bytes
struct FEAIEvent {
    BYTE EventType;  // 0x0 AIEventType
    FName Label;  // 0x4
    FVector EventLocation;  // 0x8
    FVector EventLocationB;  // 0x14
    FVector EventNormal;  // 0x20
    FVector EventGenericUsage;  // 0x2c
    AActor *EventTarget;  // 0x38
    AActor *EventActor;  // 0x3c
    AActor *EventActorB;  // 0x40
    BYTE EventBroadcastType;  // 0x44 BroadCastType
    FLOAT ReceivedTime;  // 0x48
    AController *Instigator;  // 0x4c
    DWORD bFollowSearch : 1;  // 0x50
    DWORD bJogSearch : 1;
    DWORD bValue : 1;
    DWORD bValueB : 1;
    INT iValue;  // 0x54
    INT iValueB;  // 0x58
    BYTE eValue;  // 0x5c AIEventType
    DWORD bLocationFound : 1;  // 0x60
    DWORD bShouldNotMakeReaction : 1;
    FLOAT fValue;  // 0x64
    FName StateName;  // 0x68
    DWORD bOrganic : 1;  // 0x6c
    INT Zone;  // 0x70
    INT BehaviorID;  // 0x74
    INT OwnerID;  // 0x78
    DWORD bFinished : 1;  // 0x7c
    DWORD bFinishedBecauseCleanUp : 1;
    AActor *Follower;  // 0x80
    BYTE EventTypeB;  // 0x84 AIEventType
    DWORD bChangedActor : 1;  // 0x88
    DWORD bNotifyStepChanged : 1;
    INT StressStep;  // 0x8c
    FLOAT TimeSinceLastOrganicEvent;  // 0x90
};

// Engine.Actor: 0x2b4 bytes, 166 virtual functions. The members have the names and offsets of the script packages.
// The numbers beside the virtual functions are their slots. Their names come from the C++ blocks of the packages:
// the classes that declare a function are the classes whose tables replace its slot.
class AActor : public UObject {
public:
    DWORD bStatic : 1;  // 0x28
    DWORD bAnimFinished : 1;
    DWORD bDeleteMe : 1;
    DWORD bIsLight : 1;
    DWORD bIsOceanWaterInfo : 1;
    DWORD bTicked : 1;
    DWORD bDynamicLight : 1;
    DWORD bTimerLoop : 1;
    DWORD bAlwaysTick : 1;
    DWORD bStasis : 1;
    DWORD bEnableRendering : 1;
    DWORD bNotAffectingZoning : 1;
    DWORD bTrailerSameRotation : 1;
    DWORD bTrailerPrePivot : 1;
    DWORD bBSPGeometry : 1;
    DWORD bDisableSpecularLighting : 1;
    DWORD bEnabledForStreaming : 1;
    DWORD bRemote : 1;
    DWORD bIsAffectedActor : 1;
    DWORD IsMasking : 1;
    DWORD PlayMasking : 1;
    DWORD bInAmbientRange : 1;
    DWORD bUseVertexLighting : 1;
    DWORD bIsInRain : 1;
    DWORD bHasOpaqueRenderPass : 1;
    DWORD bHasTransparentRenderPass : 1;
    DWORD bHasGlowRenderPass : 1;
    DWORD bAttachViaSkel : 1;
    DWORD bHurtEntry : 1;
    DWORD bTravel : 1;
    DWORD bPendingDelete : 1;
    DWORD bNoCollidePawn : 1;
    DWORD bNoCollideMover : 1;  // 0x2c
    DWORD bLightCachingValid : 1;
    DWORD bIsSoftBody : 1;
    DWORD bIsRope : 1;
    DWORD bIsPawn : 1;
    DWORD bIsPlayerPawn : 1;
    DWORD bIsNPCPawn : 1;
    DWORD bIsMover : 1;
    DWORD bIsTrapMover : 1;
    DWORD bIsVolume : 1;
    DWORD bIsPhysicsVolume : 1;
    DWORD bIsSpecialVolume : 1;
    DWORD bIsNavPoint : 1;
    DWORD bIsNavMesh : 1;
    DWORD bIsEchelonLight : 1;
    DWORD bIsGamePlayObject : 1;
    DWORD bIsProjectile : 1;
    DWORD bIsCollisionMesh : 1;
    DWORD bIsDoor : 1;
    DWORD bIsNPCGrabInteract : 1;
    DWORD bIsEInfoPoint : 1;
    DWORD bRenderLast : 1;
    DWORD bLuminosityCalculated : 1;
    DWORD bDontAddChangedActor : 1;
    DWORD bInterpolating : 1;
    DWORD bJustTeleported : 1;
    DWORD bSelected : 1;
    DWORD bEdSelectedInLight : 1;
    DWORD bEdSnap : 1;
    DWORD bTempEditor : 1;
    DWORD bPathTemp : 1;
    DWORD bScriptInitialized : 1;
    DWORD bRenderAtEndOfFrame : 1;  // 0x30
    DWORD bRenderViewport : 1;
    DWORD bLightChanged : 1;
    DWORD bForceDynamicVertexLights : 1;
    DWORD bCollideWhenPlacing : 1;
    DWORD bMovable : 1;
    DWORD bEnablePunchThroughDecals : 1;
    DWORD bHidden : 1;
    DWORD bNoDelete : 1;
    DWORD bIgnoreStasis : 1;
    DWORD bIsSpecial : 1;
    DWORD bForceOwnZoneVisibility : 1;
    DWORD bDisableEnvironment : 1;
    DWORD bDisableSpecular : 1;
    DWORD bHiddenEd : 1;
    DWORD bHiddenEdGroup : 1;
    DWORD bDirectional : 1;
    DWORD bEdShouldSnap : 1;
    DWORD bDynamicAvoidance : 1;
    DWORD bDestroyStickyCam : 1;
    DWORD bNoSideToWall : 1;
    DWORD bCollides : 1;
    DWORD bMoveAsProj : 1;
    DWORD bMoveAsPlayerPawn : 1;
    DWORD bMoveAsNPCPawn : 1;
    DWORD bUseCollision : 1;
    DWORD bUseSimpleCol : 1;
    DWORD bCollideSB : 1;
    DWORD bClimbable : 1;
    DWORD bNoCamInterpol : 1;
    DWORD bDontBlockGrabInteract : 1;
    DWORD bIgnoreEncroach : 1;
    DWORD bJustInGlow : 1;  // 0x34
    DWORD bGlowDisplay : 1;
    DWORD bInvalidateLightCachingIfMoved : 1;
    DWORD bSpecialLit : 1;
    DWORD bIsStreamable : 1;
    DWORD bDynSkinOverwrite : 1;
    DWORD bSideFadeEffect : 1;
    DWORD bUsePhysic : 1;
    DWORD bBounce : 1;
    DWORD m_bPlayIfSameZone : 1;
    DWORD bStaticMasking : 1;
    DWORD UsingOcclusion : 1;
    DWORD LowerVolumeWhenStress : 1;
    DWORD StopSoundsWhenKilled : 1;
    DWORD DynamicOccluder : 1;
    DWORD KeepSoundsWhenLoaded : 1;
    DWORD bIsLookable : 1;
    DWORD bAffectedByRain : 1;
    DWORD bFlipNormals : 1;
    DWORD bUnlit : 1;
    DWORD bShadowCaster : 1;
    DWORD bStaticPerPixelShadows : 1;
    DWORD bDontAffectEchelonLighting : 1;
    DWORD bJustVisibleNight : 1;
    DWORD bJustVisibleHeat : 1;
    TArrayNoInit<AZoneInfo *> ExtraVisibleZones;  // 0x38
    FLOAT RainTurnOffDistancePercentageFadeIn;  // 0x44
    FLOAT RainTurnOffDistance;  // 0x48
    BYTE Physics;  // 0x4c EPhysics
    BYTE DrawType;  // 0x4d EDrawType
    BYTE LightingSet;  // 0x4e ELightingSet
    BYTE MaskingIntensity;  // 0x4f ESoundMaskingIntensity
    FLOAT LastRenderTime;  // 0x50
    FName Tag;  // 0x54
    FLOAT TimerRate;  // 0x58
    FLOAT TimerCounter;  // 0x5c
    FLOAT LifeSpan;  // 0x60
    UMeshInstance *MeshInstance;  // 0x64
    UAnimInfo *AnimInfo;  // 0x68
    AActor *Owner;  // 0x6c
    FName InitialState;  // 0x70
    FName Group;  // 0x74
    ALevelInfo *Level;  // 0x78
    ULevel *XLevel;  // 0x7c
    FName Event;  // 0x80
    APawn *Instigator;  // 0x84
    USound *AmbientPlaySound;  // 0x88
    USound *AmbientStopSound;  // 0x8c
    TArrayNoInit<AZoneInfo *> m_ListOfZoneInfo;  // 0x90
    FLOAT MaskingRadiusMultiplier;  // 0x9c
    FLOAT MaskingFadeIn;  // 0xa0
    FLOAT MaskingFadeOut;  // 0xa4
    AActor *Base;  // 0xa8
    FPointRegion Region;  // 0xac
    TArrayNoInit<INT> Leaves;  // 0xb8
    FLOAT LatentFloat;  // 0xc4
    TArrayNoInit<AActor *> Touching;  // 0xc8
    AActor *Deleted;  // 0xd4
    INT CollisionTag;  // 0xd8
    INT LightingTag;  // 0xdc
    INT ActorTag;  // 0xe0
    APhysicsVolume *PhysicsVolume;  // 0xe4
    FVector Location;  // 0xe8
    FRotator Rotation;  // 0xf4
    FVector Velocity;  // 0x100
    FVector Acceleration;  // 0x10c
    FName AttachTag;  // 0x118
    TArrayNoInit<AActor *> Attached;  // 0x11c
    FVector RelativeLocation;  // 0x128
    FRotator RelativeRotation;  // 0x134
    FName AttachmentBone;  // 0x140
    INT AttachmentAnimation;  // 0x144
    INT AttachmentAnimationChannel;  // 0x148
    FName AttachmentDASource;  // 0x14c
    FName AttachmentDATarget;  // 0x150
    FName AttachmentDATransition;  // 0x154
    FVector AttachmentRelPos;  // 0x158
    FRotator AttachmentRelRot;  // 0x164
    TArrayNoInit<UProjectorRenderInfo *> Projectors;  // 0x170
    UMaterial *Texture;  // 0x17c
    BYTE ObjectState;  // 0x180 EObjectState
    BYTE AmbientGlow;  // 0x181
    BYTE prevMaterState;  // 0x182 EMaterialState
    BYTE nextMaterState;  // 0x183 EMaterialState
    UMesh *Mesh;  // 0x184
    UStaticMesh *StaticMesh;  // 0x188
    UStaticMeshInstance *StaticMeshInstance;  // 0x18c
    UModel *Brush;  // 0x190
    FLOAT DrawScale;  // 0x194
    FVector DrawScale3D;  // 0x198
    FVector PrePivot;  // 0x1a4
    TArrayNoInit<UMaterial *> Skins;  // 0x1b0
    TArrayNoInit<UMaterial *> SkinsFallback;  // 0x1bc
    UConvexVolume *AntiPortal;  // 0x1c8
    FLinInterpol materStateInterpol;  // 0x1cc
    INT nInRainCount;  // 0x1dc
    TArrayNoInit<FMaterTransit> pendingMaterTransits;  // 0x1e0
    BYTE Style;  // 0x1ec ERenderStyle
    BYTE OccluderType;  // 0x1ed ESoundOccluderType
    BYTE SurfaceType;  // 0x1ee ESurfaceType
    TArrayNoInit<AActor *> DontAffectEchelonLighting;  // 0x1f0
    INT impactID;  // 0x1fc
    FLOAT SoundRadiusSaturation;  // 0x200
    FLOAT SoundRadiusBackground;  // 0x204
    FLOAT SoundRadiusInaudible;  // 0x208
    FLOAT SoundRadiusTransitLinear;  // 0x20c
    FLOAT CurrentVolumeLevel;  // 0x210
    INT DynOccId;  // 0x214
    INT ReflectionActorTag;  // 0x218
    INT ReflectionLightingTag;  // 0x21c
    FLOAT CollisionRadius;  // 0x220
    FLOAT CollisionHeight;  // 0x224
    UStaticMesh *CollisionPrimitive;  // 0x228
    BYTE ColType;  // 0x22c EColType
    BYTE ColFlagPlayer;  // 0x22d EColFlag
    BYTE ColFlagHavok;  // 0x22e EColFlag
    BYTE ColFlagNPC;  // 0x22f EColFlag
    BYTE ColFlagProj;  // 0x230 EColFlag
    BYTE ColFlagCamera;  // 0x231 EColFlag
    BYTE ColFlagNPCShot;  // 0x232 EColFlag
    BYTE ColFlagNPCVision;  // 0x233 EColFlag
    BYTE ColFlagEEV;  // 0x234 EColFlag
    BYTE ChangeType;  // 0x235 AIEventType
    BYTE RenderPriority;  // 0x236 ERenderPriority
    TArrayNoInit<INT> LightZones;  // 0x238
    FLOAT HeatOpacity;  // 0x244
    FLOAT HeatRadius;  // 0x248
    FLOAT HeatIntensity;  // 0x24c
    UWindMaker *Wind;  // 0x250
    FVector LastPointCalculated;  // 0x254
    FLOAT LastValueCalculated;  // 0x260
    FLOAT LuminosityFactor;  // 0x264
    FLOAT AmbientPlayRadius;  // 0x268
    FLOAT AmbientStopRadius;  // 0x26c
    AActor *nextChangedActor;  // 0x270
    TArrayNoInit<AActor *> AknowledgedChangedActors;  // 0x274
    UClass *InteractionClass;  // 0x280 class<Engine.EInteractObject>
    AEInteractObject *Interaction;  // 0x284
    URotationComponent *RotationComponent;  // 0x288
    FLOAT Mass;  // 0x28c
    FVector ColLocation;  // 0x290
    FRotator ColRotation;  // 0x29c
    UEHkObject *HavokData;  // 0x2a8
    DWORD bForceLightList : 1;  // 0x2ac
    INT iNoiseMotion;  // 0x2b0

    virtual ~AActor();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);  // 24
    virtual void GetPrevAttachTag(FName &PrevAttachName, FLOAT &PrevAttachAlpha,
        FLOAT &Speed);  // 25
    virtual void SetPrevAttachAlpha(FLOAT NewAttachAlpha);    // 26
    virtual void BackupAttachBone();                          // 27
    virtual void NoiseMotion(FLOAT DeltaSeconds);             // 28
    virtual void VirtualSlot29();                             // 29
    virtual void PlayOwnedSound(USound *Sound, BYTE Slot);    // 30, execPlaySound; the name is invented
    virtual UBOOL HavokInitActor(UBOOL forceEditor = 0);      // 31
    virtual void VirtualSlot32();                             // 32
    virtual void VirtualSlot33(INT, INT, INT);                // 33
    virtual void VirtualSlot34();                             // 34
    virtual void HavokQuitActor();                            // 35
    virtual void VirtualSlot36();                             // 36
    virtual void HavokListenerActivation();                   // 37
    virtual void HavokListenerDeactivation();                 // 38
    virtual void HavokListenerContactAdded(hkContactPointAddedEvent &event);  // 39
    virtual void VirtualSlot40(INT);                          // 40
    virtual void VirtualSlot41(INT);                          // 41
    virtual INT IsBlockedBy(const AActor *Other, DWORD TraceFlags) const;  // 42
    virtual AActor *GetZone();                                // 43
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44
    virtual void PostEditMove();                              // 45
    virtual void PostEditLoad();                              // 46
    virtual void VirtualSlot47();                             // 47
    virtual void VirtualSlot48();                             // 48
    virtual void PreBuild();                                  // 49
    virtual void PostBuild();                                 // 50
    virtual void Spawned();                                   // 51
    virtual ALight **GetPerPixelLightList(bool bForceGetList = false);  // 52
    virtual FLOAT GetEnvironmentBrightness() const;           // 53
    virtual FLOAT GetHDRBrightness() const;                   // 54
    virtual bool IsPerPixelLightDisable();                    // 55
    virtual UMaterial *GetSkin(INT Index);                    // 56
    virtual FCoords ToWorld() const;                          // 57: 0x2b0c0
    virtual FCoords ToLocal() const;                          // 58: 0x2b650
    virtual FMatrix LocalToWorld() const;                     // 59: 0x2bcd0
    virtual FMatrix WorldToLocal() const;                     // 60: 0x2c2e0
    virtual void PostScriptDestroyed();                       // 61
    virtual UPrimitive *ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags,
        UBOOL &bProjHit);  // 62
    virtual UPrimitive *GetPrimitive(UBOOL StaticMeshCylinder = 0);  // 63
    virtual void NotifyBump(AActor *Other, INT Pill);         // 64
    virtual void SetBase(AActor *NewBase, FVector NewFloor = FVector(0, 0, 1),
        INT bNotifyActor = 1);  // 65
    virtual void VirtualSlot66(INT);                          // 66
    virtual void VirtualSlot67(INT, INT);                     // 67
    virtual void VirtualSlot68(INT);                          // 68
    virtual void VirtualSlot69(INT);                          // 69
    virtual void VirtualSlot70();                             // 70
    virtual void VirtualSlot71();                             // 71
    virtual UBOOL AnimationFinished(INT Channel);             // 72, execPollFinishAnim; the name is invented
    virtual UBOOL CheckOwnerUpdated();                        // 73
    virtual void VirtualSlot74(INT);                          // 74
    virtual void VirtualSlot75();                             // 75
    virtual void VirtualSlot76();                             // 76
    // Told the axes that the base gives the actor before it is moved there.
    virtual void VirtualSlot77(const FVector &OldLocation, const FCoords &NewCoords);  // 77
    // Finds the zone and the physics volume that the actor is in; bTest leaves out the events. The names of this one
    // and the next are those of Versus.
    virtual void SetZone(UBOOL bTest, UBOOL bForceRefresh);   // 78
    // Enters the volumes of a list that hold the actor. 0x198f90
    virtual void SetVolumes(const TArray<AVolume *> &Volumes);  // 79
    virtual void PreBeginPlay();                              // 80
    virtual void PostBeginPlay();                             // 81
    virtual void SetPhysics(BYTE newPhysics, AActor *NewFloor = 0, FVector NewFloorNormal = FVector(0, 0, 1),
        UBOOL SimulateWalking = 1);  // 82
    virtual void performPhysics(FLOAT DeltaSeconds);          // 83
    virtual void VirtualSlot84();                             // 84
    virtual void processHitWall(FVector HitNormal, AActor *HitActor);  // 85
    virtual void processLanded(FVector HitNormal, AActor *HitActor, FLOAT remainingTime,
        INT Iterations);  // 86
    // One function for each kind of physics. Their names are those of Versus, that of slot 89 is a guess.
    virtual void physFalling(FLOAT DeltaTime, INT Iterations);  // 87: 0x18e310
    virtual void physRootMotion(FLOAT DeltaTime);             // 88: 0x192b90
    virtual void physHavok(FLOAT DeltaTime);                  // 89
    virtual FRotator FindSlopeRotation(FVector FloorNormal, FRotator NewRotation);  // 90
    // Called for a wall that a smooth move ran into. The name is invented.
    virtual void HitWallWhileSliding(FVector HitNormal, AActor *HitActor);  // 91: 0x18f840
    // Moves over a small step or along what is in the way. The name is that of Versus.
    virtual void StepUp(FVector GravDir, FVector DesiredDir, FVector Delta, FCheckResult &Hit);  // 92: 0x18cb20
    virtual void VirtualSlot93(INT);                          // 93
    virtual void VirtualSlot94();                             // 94
    virtual void VirtualSlot95();                             // 95
    virtual void SetAIZone(AEAIZone *aEAIZone);               // 96
    virtual UBOOL IsMyAIZoneDisabled(APawn *NPC);                          // 97
    virtual void RemoveSubNavMeshReferences(ANavMeshActor *NavMeshActor,
        FName SubNavMeshID);  // 98
    virtual void VirtualSlot99();                             // 99
    virtual void ReplaceActorWithNewActor(AActor *Actor, AActor *NewActor);  // 100
    virtual void VirtualSlot101();                            // 101
    virtual FVector GetChangedActorLocation(APawn *aAPawn);   // 102
    virtual void PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, INT Option4, INT Option5,
        INT Option6, INT Option7);  // 103
    virtual void AnimBlendToAlpha(INT Channel, FLOAT DestAlpha, FLOAT TweenTime);  // 104
    virtual void CheckForErrors();                            // 105
    virtual void SelectLinked(TArray<AActor *> &LinkedActors);  // 106
    virtual UBOOL HasPatternInfo(const FString &id);          // 107
    virtual void VirtualSlot108();                            // 108
    virtual void VirtualSlot109();                            // 109
    virtual void VirtualSlot110(FLOAT DeltaTime);             // 110, called by AEAIManager::Tick 0x2e25d0
    virtual void VirtualSlot111();                            // 111
    virtual void VirtualSlot112();                            // 112
    virtual UBOOL hasAltEnvironmentMap() const;               // 113
    virtual UTexture *getAltEnvironmentMap();                 // 114
    virtual void VirtualSlot115(INT);                         // 115
    virtual void VirtualSlot116(INT, INT, INT, INT, INT, INT, INT);  // 116
    virtual void SynchAnim(INT Channel, FName Sequence, FLOAT TweenTime, UBOOL bLoop, INT TargetChannel,
        FLOAT BlendAlpha, FName BoneName, UBOOL bBackward, UBOOL bContinueAtFrame, UBOOL bForceMatchFrame,
        UBOOL bBlendFollowsTween);  // 117
    virtual void FadeAnim(INT Channel, INT TargetChannel, FLOAT BlendAlpha, FLOAT FadeOutTime,
        UBOOL ReplaceIfSame);  // 118
    virtual void RemoveChangedActor(UBOOL Option);  // 119
    virtual void LinkedChangedActor(TArray<AActor *> &LinkedChangedActor,
        UBOOL bRemovingFromList = 0);  // 120
    virtual void VirtualSlot121(INT, INT, INT);               // 121
    virtual FLOAT GetActorLuminosity(UBOOL bCalculateAllPointsNow = 0);  // 122
    virtual UBOOL CheckVisibilityCone(FVector &Point);        // 123
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);  // 124
    virtual UBOOL SeePoint(FVector &Point, AActor *TargetActor);  // 125
    virtual void SetActorLightInformation(TArray<AActor *> &ActorLights,
        FColor &AmbientColor);  // 126
    virtual void AIEventCallBack(const FEAIEvent &pAEAIEvent);                         // 127
    virtual eFurnitureKind GetFurnitureKind();                // 128
    virtual UBOOL IsDeskChair();                              // 129
    virtual void GetEnterSides(UBOOL &_bEnterRight, UBOOL &_bEnterLeft);  // 130
    virtual void VirtualSlot131(INT);                         // 131
    // The natives of the same names widen their byte before the call.
    virtual void MakeNoise(FLOAT Radius, INT nType, const FVector &NoiseLoc, AActor *NoiseMaker,
        const FVector &Direction, AActor *NoiseSource, UBOOL Option);  // 132
    virtual void VirtualSlot133();                            // 133
    virtual void StopAllSoundsActor(UBOOL bExceptAmbient, FLOAT Fade, INT FadeType);  // 134
    virtual void VirtualSlot135();                            // 135
    virtual FLOAT GetOpeningFactor(UBOOL DontCheckOther = 0);  // 136
    virtual void VirtualSlot137();                            // 137
    virtual BYTE isStaticEmissive();                          // 138
    virtual BYTE getEEVFlags();                               // 139
    virtual BYTE getInvStatic();                              // 140
    virtual void EEVed(const eEEVActions &action, APlayerController *epc);  // 141
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits = 0);  // 142
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &smeshes,
        const FZoneBits *_zonebits = 0);  // 143
    virtual void VirtualSlot144();                            // 144
    virtual void ApplyDamageImpulse(BYTE DamageType, INT PillIndex, const FVector &Impulse,
        const FVector &Center, UBOOL HighImpact = 0, UBOOL SemiHighImpact = 0);  // 145
    virtual void RemoveDamageImpulse();  // 146
    virtual void VirtualSlot147(INT, INT, INT);               // 147
    virtual void ApplyWeather(FWeatherState *_ws);            // 148
    virtual void TickWeather(FLOAT _dt, FWeatherState *_ws);  // 149
    virtual void TouchRain(UWeather *poWeather = 0);          // 150
    virtual void UnTouchRain(UWeather *poWeather = 0);        // 151
    virtual UBOOL IsRainingActor();                           // 152
    virtual UBOOL IsRainingOn(AActor *other);                 // 154
    virtual UBOOL IsRainingOn(FVector &_loc);                 // 153
    virtual void GetRainAttenuation(AActor *other, FLOAT *_attenuate, FLOAT *_transit = 0);  // 155
    virtual void PushMaterialState();                         // 156
    virtual void PopMaterialState();                          // 157
    virtual void VirtualSlot158();                            // 158
    virtual CAdClientTargetInterface *GetAdSpot();            // 159
    virtual void SetAdSpot(const CAdClientTargetInterface *spotPtr);  // 160
    virtual bool IsPublicityTarget();                         // 161
    virtual bool HasAdvertisement();                          // 162
    virtual void GetDefaultPubTextureName(const TCHAR *&textureName);  // 163
    virtual void GetPublicityTargetName(const TCHAR *&targetName);  // 164
    virtual void AdvertisementDestroyed();                    // 165

    ALevelInfo *GetLevelInfo() const { return Level; }
    AActor *FindActorByTag(FName InTag);    // 0x182ab0; the name is invented
    ULevel *GetLevel() const { return XLevel; }
    // Whether the actor is TestOwner or belongs to it through any number of owners. The name is that of Versus.
    UBOOL IsOwnedBy(const AActor *TestOwner) const
    {
        for (const AActor *Arg = this; Arg; Arg = Arg->Owner)
            if (Arg == TestOwner)
                return 1;
        return 0;
    }
    // Whether the actor lies in a zone, or in none but the level itself. The name is that of Versus.
    UBOOL IsInZone(const AZoneInfo *Other) const
    {
        return (const void *)Region.Zone != Level ? Region.Zone == Other : 1;
    }
    // What execToLocal and execToLocalDir compute.
    FVector ToLocal(const FVector &Point) const;              // 0xccb10
    FVector ToLocalDir(const FVector &Direction) const;       // 0x8e620

    // Functions that scripts call. A number is the index of the function in the script code.
    void execGetAnimParams(FFrame &Stack, void *const Result);
    void execSetDrawType(FFrame &Stack, void *const Result);
    // What a waiting state asks once a frame. The names follow the natives that start to wait.
    void execPollFinishSequence(FFrame &Stack, void *const Result);  // 0x179f90
    void execPollSleep(FFrame &Stack, void *const Result);  // 0x179fa0
    void execPollFinishAnim(FFrame &Stack, void *const Result);  // 0x179fe0
    void execPollFinishInterpolation(FFrame &Stack, void *const Result);  // 0x17a010
    void execSetDrawScale(FFrame &Stack, void *const Result);
    void execConsoleCommand(FFrame &Stack, void *const Result);
    void execMakeNoise(FFrame &Stack, void *const Result);  // 512
    void execFastPointCheck(FFrame &Stack, void *const Result);  // 1105
    void execTraceBone(FFrame &Stack, void *const Result);  // 1107
    void execFastTraceBsp(FFrame &Stack, void *const Result);  // 1240
    void execSynchAnim(FFrame &Stack, void *const Result);  // 1513
    void execGetAnimNumFrame(FFrame &Stack, void *const Result);  // 3456
    void execGetAnimTime(FFrame &Stack, void *const Result);  // 1507
    void execGetBoundingBox(FFrame &Stack, void *const Result);  // 1405
    void execGetBoneLocation(FFrame &Stack, void *const Result);  // 1234
    void execGetVectorFrom(FFrame &Stack, void *const Result);  // 1233
    void execSetCollisionPrim(FFrame &Stack, void *const Result);  // 1232
    void execSetStaticMesh(FFrame &Stack, void *const Result);  // 1231
    void execInterpolateRotator(FFrame &Stack, void *const Result);  // 1125
    void execInterpolateRotatorValue(FFrame &Stack, void *const Result);  // 1501
    void execMultiply_ColorFloat(FFrame &Stack, void *const Result);  // 552
    void execAdd_ColorColor(FFrame &Stack, void *const Result);  // 551
    void execMultiply_FloatColor(FFrame &Stack, void *const Result);  // 550
    void execSubtract_ColorColor(FFrame &Stack, void *const Result);  // 549
    void execCollidingActors(FFrame &Stack, void *const Result);  // 321
    void execVisibleCollidingActors(FFrame &Stack, void *const Result);  // 312
    void execVisibleActors(FFrame &Stack, void *const Result);  // 311
    void execRadiusActors(FFrame &Stack, void *const Result);  // 310
    void execTouchingActors(FFrame &Stack, void *const Result);  // 307
    void execBasedActors(FFrame &Stack, void *const Result);  // 306
    void execChildActors(FFrame &Stack, void *const Result);  // 305
    void execDynamicActors(FFrame &Stack, void *const Result);  // 313
    void execAllActors(FFrame &Stack, void *const Result);  // 304
    void execIsRainingOnActor(FFrame &Stack, void *const Result);  // 3083
    void execIsRainingOnLocation(FFrame &Stack, void *const Result);  // 3082
    void execCheckForConversationInterruption(FFrame &Stack, void *const Result);  // 1668
    void execGetdBValueFromIntensity(FFrame &Stack, void *const Result);  // 1632
    void execAdd_dBInfo_ToSound(FFrame &Stack, void *const Result);  // 1629
    void execChangeSoundVolume(FFrame &Stack, void *const Result);  // 1627
    void execStartFadeOut(FFrame &Stack, void *const Result);  // 1625
    void execSetLaserMicSession(FFrame &Stack, void *const Result);  // 1622
    void execResumeSound(FFrame &Stack, void *const Result);  // 1619
    void execPauseSound(FFrame &Stack, void *const Result);  // 1618
    void execDistancePointToLine(FFrame &Stack, void *const Result);  // 1616
    void execSetDASkinGlowIntensity(FFrame &Stack, void *const Result);  // 2120
    void execToLocalDir(FFrame &Stack, void *const Result);  // 1133
    void execToLocal(FFrame &Stack, void *const Result);  // 1132
    void execToWorldDir(FFrame &Stack, void *const Result);  // 1131
    void execToWorld(FFrame &Stack, void *const Result);  // 1130
    void execStopSound(FFrame &Stack, void *const Result);  // 1602
    void execSetReverbEffect(FFrame &Stack, void *const Result);  // 1610
    void execAddSoundRequest(FFrame &Stack, void *const Result);  // 1609
    void execStopAllSoundsType(FFrame &Stack, void *const Result);  // 1688
    void execStopAllSoundsActor(FFrame &Stack, void *const Result);  // 1614
    void execStopAllVoicesActor(FFrame &Stack, void *const Result);  // 1607
    void execIsPlayingAnyActor(FFrame &Stack, void *const Result);  // 1603
    void execIsPlaying(FFrame &Stack, void *const Result);  // 1601
    void execGetVolumeLineValue(FFrame &Stack, void *const Result);  // 1606
    void execSetVolumeLineValue(FFrame &Stack, void *const Result);  // 1605
    void execGetSoundPosition(FFrame &Stack, void *const Result);  // 1604
    void execGetSoundDuration(FFrame &Stack, void *const Result);  // 1600
    void execPlaySound(FFrame &Stack, void *const Result);  // 264
    void execSetTimer(FFrame &Stack, void *const Result);  // 280
    void execSpawn(FFrame &Stack, void *const Result);  // 278
    void execFindSlopeRotation(FFrame &Stack, void *const Result);  // 1229
    void execFastTrace(FFrame &Stack, void *const Result);  // 548
    void execTrace(FFrame &Stack, void *const Result);  // 277
    void execGetCurrentMapName(FFrame &Stack, void *const Result);  // 1419
    void execSetPhysics(FFrame &Stack, void *const Result);  // 3970
    void execAnimIsInGroup(FFrame &Stack, void *const Result);
    void execGetAnimCurFrame(FFrame &Stack, void *const Result);  // 1555
    void execLockBone(FFrame &Stack, void *const Result);  // 1705
    void execSetBoneRotation(FFrame &Stack, void *const Result);
    void execSetBoneLocation(FFrame &Stack, void *const Result);
    void execSetBoneDirection(FFrame &Stack, void *const Result);
    void execSetBoneScale(FFrame &Stack, void *const Result);
    void execLockRootTrack(FFrame &Stack, void *const Result);
    void execDetachFromBone(FFrame &Stack, void *const Result);
    void execAttachToBone(FFrame &Stack, void *const Result);
    void execClearDummyAttach(FFrame &Stack, void *const Result);  // 3972
    void execGetBoneRotation(FFrame &Stack, void *const Result);
    void execSetIKFade(FFrame &Stack, void *const Result);
    void execGetBoneCoords(FFrame &Stack, void *const Result);
    void execAnimBlendToAlpha(FFrame &Stack, void *const Result);
    void execAnimBlendParams(FFrame &Stack, void *const Result);
    void execLinkSkelAnim(FFrame &Stack, void *const Result);
    void execSetMesh(FFrame &Stack, void *const Result);
    void execBitOp(FFrame &Stack, void *const Result);  // 2514
    void execEnableChannelNotify(FFrame &Stack, void *const Result);
    void execIsSequenceInCurrentAnim(FFrame &Stack, void *const Result);  // 1540
    void execSetAnimRate(FFrame &Stack, void *const Result);  // 1160
    void execForceBackward(FFrame &Stack, void *const Result);  // 1218
    void execForceFrame(FFrame &Stack, void *const Result);  // 1168
    void execSetAnimFrame(FFrame &Stack, void *const Result);  // 1550
    void execPauseAnim(FFrame &Stack, void *const Result);  // 1110
    void execIsAnimBackward(FFrame &Stack, void *const Result);  // 1260
    void execIsTweening(FFrame &Stack, void *const Result);
    void execHasAnim(FFrame &Stack, void *const Result);  // 263
    void execFinishAnim(FFrame &Stack, void *const Result);  // 261
    void execIsAnimating(FFrame &Stack, void *const Result);  // 282
    void execTweenAnim(FFrame &Stack, void *const Result);  // 294
    void execLoopAnim(FFrame &Stack, void *const Result);  // 260
    void execPlayAnim(FFrame &Stack, void *const Result);  // 259
    void execSetOwner(FFrame &Stack, void *const Result);  // 272
    void execSetBase(FFrame &Stack, void *const Result);  // 298
    void execAutonomousPhysics(FFrame &Stack, void *const Result);  // 3971
    void execMoveSmooth(FFrame &Stack, void *const Result);  // 3969
    void execSetRelativeLocation(FFrame &Stack, void *const Result);
    void execSetRelativeRotation(FFrame &Stack, void *const Result);
    void execSetRotation(FFrame &Stack, void *const Result);  // 299
    void execSetLocation(FFrame &Stack, void *const Result);  // 267
    void execMove(FFrame &Stack, void *const Result);  // 266
    void execSetDrawScale3D(FFrame &Stack, void *const Result);
    void execSetCollisionSize(FFrame &Stack, void *const Result);  // 283
    void execSetCollision(FFrame &Stack, void *const Result);  // 262
    void execBreakPoint(FFrame &Stack, void *const Result);  // 2228
    void execSleep(FFrame &Stack, void *const Result);  // 256
    void execError(FFrame &Stack, void *const Result);  // 233
    void execApplyDamageImpulse(FFrame &Stack, void *const Result);  // 1190
    void execScreenLog(FFrame &Stack, void *const Result);  // 1180
    void execFadeAnim(FFrame &Stack, void *const Result);  // 1516
    void execRemoveDamageImpulse(FFrame &Stack, void *const Result);  // 1193
    void execFinishSequence(FFrame &Stack, void *const Result);  // 1371
    void execFindBase(FFrame &Stack, void *const Result);  // 1144
    void execStopAnimating(FFrame &Stack, void *const Result);
    void execGetNotifyChannel(FFrame &Stack, void *const Result);
    void execBackupAttachBone(FFrame &Stack, void *const Result);  // 1199
    void execFinishInterpolation(FFrame &Stack, void *const Result);  // 301
    void execDestroy(FFrame &Stack, void *const Result);  // 279
    void execStopAllSounds(FFrame &Stack, void *const Result);  // 1608
    void execVerifyOcclusion(FFrame &Stack, void *const Result);  // 1611
    void execFlushRequests(FFrame &Stack, void *const Result);  // 1624
    void execIsGameOver(FFrame &Stack, void *const Result);  // 1626
    void execNotifyAudioEndConversation(FFrame &Stack, void *const Result);  // 1690
    void execIsAConversationPlaying(FFrame &Stack, void *const Result);  // 1691
    void execAddMaskingFadeOut(FFrame &Stack, void *const Result);  // 1698
    void execIsOnline(FFrame &Stack, void *const Result);  // 1657
    void execIsOffline(FFrame &Stack, void *const Result);  // 1658
    void execCheckForConversationContinuation(FFrame &Stack, void *const Result);  // 1975
    void execPlayerCanSeeMe(FFrame &Stack, void *const Result);  // 532
    void execStopSleep(FFrame &Stack, void *const Result);  // 1406
    void execAddChangedActor(FFrame &Stack, void *const Result);  // 1514
    void execRemoveChangedActor(FFrame &Stack, void *const Result);  // 1515

    // Events that the scripts define.
    void eventPostBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_PostBeginPlay), 0);
    }
    void eventTrigger(AActor *Other, APawn *EventInstigator, FName EventID)
    {
        if (IsProbing(NAME_Trigger)) {
            struct {
                AActor *Other;
                APawn *EventInstigator;
                FName EventID;
            } Parms;
            Parms.Other = Other;
            Parms.EventInstigator = EventInstigator;
            Parms.EventID = EventID;
            ProcessEvent(FindFunctionChecked(ENGINE_Trigger), &Parms);
        }
    }
    void eventTouch(AActor *Other)
    {
        if (IsProbing(NAME_Touch)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_Touch), &Parms);
        }
    }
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
    void eventUnTouch(AActor *Other)
    {
        if (IsProbing(NAME_UnTouch)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_UnTouch), &Parms);
        }
    }
    void eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation, FVector HitNormal, FVector Momentum, BYTE DamageType, INT PillTag)
    {
        struct {
            INT Damage;
            APawn *EventInstigator;
            FVector HitLocation;
            FVector HitNormal;
            FVector Momentum;
            BYTE DamageType;
            INT PillTag;
        } Parms;
        Parms.Damage = Damage;
        Parms.EventInstigator = EventInstigator;
        Parms.HitLocation = HitLocation;
        Parms.HitNormal = HitNormal;
        Parms.Momentum = Momentum;
        Parms.DamageType = DamageType;
        Parms.PillTag = PillTag;
        ProcessEvent(FindFunctionChecked(ENGINE_TakeDamage), &Parms);
    }
    void eventUnTrigger(AActor *Other, APawn *EventInstigator)
    {
        if (IsProbing(NAME_UnTrigger)) {
            struct {
                AActor *Other;
                APawn *EventInstigator;
            } Parms;
            Parms.Other = Other;
            Parms.EventInstigator = EventInstigator;
            ProcessEvent(FindFunctionChecked(ENGINE_UnTrigger), &Parms);
        }
    }
    void eventTimer()
    {
        if (IsProbing(NAME_Timer)) {
            ProcessEvent(FindFunctionChecked(ENGINE_Timer), 0);
        }
    }
    UBOOL eventEncroachingOn(AActor *Other)
    {
        struct {
            AActor *Other;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        if (IsProbing(NAME_EncroachingOn)) {
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_EncroachingOn), &Parms);
        }
        return Parms.ReturnValue;
    }
    void eventBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_BeginPlay), 0);
    }
    void eventAttach(AActor *Other)
    {
        if (IsProbing(NAME_Attach)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_Attach), &Parms);
        }
    }
    void eventTick(FLOAT DeltaTime)
    {
        if (IsProbing(NAME_Tick)) {
            struct {
                FLOAT DeltaTime;
            } Parms;
            Parms.DeltaTime = DeltaTime;
            ProcessEvent(FindFunctionChecked(ENGINE_Tick), &Parms);
        }
    }
    void eventBeginEvent()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_BeginEvent), 0);
    }
    void eventEndEvent()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_EndEvent), 0);
    }
    void eventFalling()
    {
        if (IsProbing(NAME_Falling)) {
            ProcessEvent(FindFunctionChecked(ENGINE_Falling), 0);
        }
    }
    void eventBump(AActor *Other, INT Pill)
    {
        if (IsProbing(NAME_Bump)) {
            struct {
                AActor *Other;
                INT Pill;
            } Parms;
            Parms.Other = Other;
            Parms.Pill = Pill;
            ProcessEvent(FindFunctionChecked(ENGINE_Bump), &Parms);
        }
    }
    void eventBaseChange()
    {
        if (IsProbing(NAME_BaseChange)) {
            ProcessEvent(FindFunctionChecked(ENGINE_BaseChange), 0);
        }
    }
    void eventDetach(AActor *Other)
    {
        if (IsProbing(NAME_Detach)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_Detach), &Parms);
        }
    }
    BYTE eventVisibilityTableLookup(FLOAT BaseVisibility)
    {
        struct {
            FLOAT BaseVisibility;
            BYTE ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.BaseVisibility = BaseVisibility;
        ProcessEvent(FindFunctionChecked(ENGINE_VisibilityTableLookup), &Parms);
        return Parms.ReturnValue;
    }
    void eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator, FName EventID)
    {
        struct {
            FName EventName;
            AActor *Other;
            APawn *EventInstigator;
            FName EventID;
        } Parms;
        Parms.EventName = EventName;
        Parms.Other = Other;
        Parms.EventInstigator = EventInstigator;
        Parms.EventID = EventID;
        ProcessEvent(FindFunctionChecked(ENGINE_TriggerEvent), &Parms);
    }
    void eventAnimEnd(INT Channel)
    {
        if (IsProbing(NAME_AnimEnd)) {
            struct {
                INT Channel;
            } Parms;
            Parms.Channel = Channel;
            ProcessEvent(FindFunctionChecked(ENGINE_AnimEnd), &Parms);
        }
    }
    void eventGainedChild(AActor *Other)
    {
        if (IsProbing(NAME_GainedChild)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_GainedChild), &Parms);
        }
    }
    void eventLostChild(AActor *Other)
    {
        if (IsProbing(NAME_LostChild)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_LostChild), &Parms);
        }
    }
    void eventHitFakeBackDrop()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_HitFakeBackDrop), 0);
    }
    void eventHitWall(FVector HitNormal, AActor *HitWall)
    {
        if (IsProbing(NAME_HitWall)) {
            struct {
                FVector HitNormal;
                AActor *HitWall;
            } Parms;
            Parms.HitNormal = HitNormal;
            Parms.HitWall = HitWall;
            ProcessEvent(FindFunctionChecked(ENGINE_HitWall), &Parms);
        }
    }
    void eventLanded(FVector HitNormal)
    {
        if (IsProbing(NAME_Landed)) {
            struct {
                FVector HitNormal;
            } Parms;
            Parms.HitNormal = HitNormal;
            ProcessEvent(FindFunctionChecked(ENGINE_Landed), &Parms);
        }
    }
    void eventZoneChange(AZoneInfo *NewZone)
    {
        struct {
            AZoneInfo *NewZone;
        } Parms;
        Parms.NewZone = NewZone;
        ProcessEvent(FindFunctionChecked(ENGINE_ZoneChange), &Parms);
    }
    void eventPhysicsVolumeChange(APhysicsVolume *NewVolume)
    {
        if (IsProbing(NAME_PhysicsVolumeChange)) {
            struct {
                APhysicsVolume *NewVolume;
            } Parms;
            Parms.NewVolume = NewVolume;
            ProcessEvent(FindFunctionChecked(ENGINE_PhysicsVolumeChange), &Parms);
        }
    }
    void eventEncroachedBy(AActor *Other)
    {
        if (IsProbing(NAME_EncroachedBy)) {
            struct {
                AActor *Other;
            } Parms;
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_EncroachedBy), &Parms);
        }
    }
    void eventEndedRotation()
    {
        if (IsProbing(NAME_EndedRotation)) {
            ProcessEvent(FindFunctionChecked(ENGINE_EndedRotation), 0);
        }
    }
    void eventFellOutOfWorld()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_FellOutOfWorld), 0);
    }
    void eventSetInitialState()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_SetInitialState), 0);
    }
    void eventSetDefaults()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_SetDefaults), 0);
    }
    void eventAttachedMoved()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_AttachedMoved), 0);
    }

    // Plays a sound at the actor.
    UBOOL PlayActorSound(USound *Sound, BYTE Slot, FLOAT Fade, INT FadeType, FLOAT dbValue, UBOOL Mask);
    // The world place of a place that is given in the actor's own axes.
    FVector ToWorld(const FVector &Local) const;                            // 0x2ece0
    FVector ToWorldDir(const FVector &Local) const;                         // 0xa48b0
    UBOOL SetRotation(const FRotator &NewRotation);                         // 0x903e0
    UBOOL SetLocation(const FVector &NewLocation, UBOOL bNoCheck = 0);      // 0x90230
    // Where the actor stands in the axes of its base.
    UBOOL SetRelativeLocation(const FVector &NewLocation);                  // 0x90270
    UBOOL SetRelativeRotation(const FRotator &NewRotation);                 // 0x90480
    // What a box hits first on its way, with the kind of trace (ETraceType) that decides what counts.
    AActor *TraceCheck(FVector &HitLocation, FVector &HitNormal, const FVector &TraceEnd, const FVector &TraceStart,
        const FVector &Extent = GDefaultVector, UMaterial **Material = 0, INT TraceType = ETT_AsPlayer,
        UBOOL bNoPawn = 0, UPrimitive **Primitive = 0, INT Mode = 0);       // 0x17c5e0
    // What TraceCheck calls for the modes 1 and 2. The name is invented.
    AActor *TraceMode(INT Mode, FVector &HitLocation, FVector &HitNormal, const FVector &TraceEnd, const FVector &TraceStart,
        const FVector &Extent, UMaterial **Material, INT TraceType, UBOOL bNoPawn, UPrimitive **Primitive);  // 0xb30e0
    UBOOL FastTraceCheck(const FVector &TraceEnd, const FVector &TraceStart, const FVector &Extent, INT TraceType,
        UBOOL bNoPawn);                                                     // 0x17c770
    AActor *TraceBoneCheck(FName &HitBone, FVector &HitLocation, FVector &HitNormal, const FVector &TraceEnd,
        const FVector &TraceStart, UMaterial **Material = 0, UBOOL bGameplayColl = 0,
        UBOOL bAsPawn = 0);                                                 // 0x183f00
    // The names of the next three are invented after the natives and functions with the same work.
    UBOOL HasAnim(FName Sequence);                                          // 0x1829f0
    void GetBonePosition(FName BoneName, FVector &OutPosition, UBOOL bUpdate);  // 0x183b90
    void GetBoneCoords(FName BoneName, FCoords &OutCoords, UBOOL bUpdate);  // 0x183c30
    // Whether the actor is a mover or a door. The names of the next functions are invented.
    UBOOL IsMovingBrush() const { return StaticMesh && (bIsMover || bIsDoor); }     // 0x193860
    // Whether the actor pushes others out of its way when it moves.
    UBOOL IsEncroacher() const                                              // 0x193890
    {
        return bUseCollision && (IsMovingBrush() || (Physics == PHYS_Havok && StaticMesh));
    }
    // Whether the actor or one that it stands on is a moving brush. The name is invented.
    UBOOL IsOnMovingBrush() const                                           // 0x1938d0
    {
        for (const AActor *Test = this; Test; Test = Test->Base)
            if (Test->IsMovingBrush())
                return 1;
        return 0;
    }
    // Whether the actor is Other or stands on it, with any number of actors between them. The names from here on are
    // those of Versus.
    UBOOL IsBasedOn(const AActor *Other) const                              // 0x182270
    {
        for (const AActor *Test = this; Test; Test = Test->Base)
            if (Test == Other)
                return 1;
        return 0;
    }
    // Whether both stand on the same actor.
    UBOOL IsJoinedTo(const AActor *Other) const;                            // 0x8e050
    UBOOL IsBrush() const;                                                  // 0x97f40
    UBOOL IsVolumeBrush() const;                                            // 0x98be0
    UBOOL IsOverlapping(AActor *Other, FCheckResult *Hit);                  // 0x991a0
    UBOOL MoveSmooth(FVector Delta);
    void BeginTouch(AActor *Other);                                         // 0x92b30
    // Tells both of two actors that they touch no more. The names of the next functions are invented.
    void EndTouch(AActor *Other, UBOOL bNoNotifySelf);                      // 0x92b60
    void RemoveFromLeaves();                                                // 0x92c20
    void UpdateLeafZones(const TArray<INT> &OldZones);                      // 0x92d60
    void SetScriptDefaults();                                               // 0x90b80
    void ClearRenderData();                                                 // 0x93770
    void FindBase();                                                        // 0x18ace0
    INT fixedTurn(INT Current, INT Desired, INT DeltaRate);                 // 0x18b020
    void physicsRotation(FLOAT DeltaTime);                                  // 0x18b6c0
    void physTrailer(FLOAT DeltaTime);                                      // 0x1928f0
    void SlideAlongWalls(const FVector &DesiredDir, FVector &Delta, const FVector &HitNormal,
                         const FVector &OldHitNormal, FLOAT HitTime);       // 0xb0560
    void UpdateRelativeRotation();                                          // 0x90020
    void SetOwner(AActor *NewOwner);                                        // 0x90140
    UBOOL DetachFromBone(AActor *Attachment);                               // 0x17c440
    FLOAT GetAnimNumFrame(FName Sequence);
    // The box around the collision cylinder. The name is that of Versus.
    FVector GetCylinderExtent() const { return FVector(CollisionRadius, CollisionRadius, CollisionHeight); }  // 0x725a0
    UBOOL IsAnimating(INT Channel);                                         // 0x8dbc0
    FLOAT GetAnimTime(FName Sequence);                                      // 0x181c20
    void StopRigidBody();                                                   // 0x107970, the name is invented
    // The next three have the names of the natives that call them. The draw type comes as a full word.
    void SetDrawType(INT NewDrawType);                                      // 0x95b00
    void SetDrawScale(FLOAT NewScale);                                      // 0x95ab0
    void SetDrawScale3D(FVector NewScale3D);                                // 0x95b50
    void SetIKFade(FLOAT Option1, FLOAT Option2);                           // 0x183dc0
    void SetStaticMesh(UStaticMesh *NewStaticMesh);                         // 0x186090
    void SetCollisionPrim(UStaticMesh *NewPrimitive);                       // 0x186110
    void SetCollision(UBOOL NewUseCollision);                               // 0x95870
    void SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight, UBOOL Option);  // 0x95a00
    // Binds an actor to a bone of this one.                                 0x17c090
    UBOOL AttachToBone(AActor *Attachment, const FName &BoneName, INT DummyAttachIndex = -1, INT Channel = 0,
        FName DASource = NAME_None, FName DATarget = NAME_None, FName DATransition = NAME_None,
        FVector DATransitionRelPos = GDefaultVector, FRotator DATransitionRelRot = FRotator(0, 0, 0));
    void AddChangedActor(AIEventType Type);                                        // 0x181ff0
    void SetDASkinGlowIntensity(BYTE A, BYTE R, BYTE G, BYTE B);                   // 0x184ca0
    // A direction somewhere in a cone around RotationDir.
    FVector GetVectorFrom(const FRotator &RotationDir, const INT &ConeAngle);   // 0x183a10
    void GetBoneLocation(FName BoneName, FVector &OutLocation, UBOOL Option);  // 0x183ac0
    // Whether a box at a place touches nothing. The name is that of the native.
    UBOOL FastPointCheck(const FVector &Center, const FVector &Extent, INT TraceType, UBOOL bNoPawn);  // 0x184160

    DECLARE_LAZY_CLASS_IN(AActor, L"Engine")
};

#endif // CAMPAIGN_ACTOR_ACTOR_H
