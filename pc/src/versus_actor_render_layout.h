// versus_actor_render_layout.h -- the engine classes that the level renderer reads: actors, lights,
// scene nodes and the per-frame render state. Member names come from the script packages where the
// class is a script class; the native structures are named from the allocation and symbol evidence
// of versus_dynamic_light.h and versus_level_render_state.h.
#ifndef VERSUS_ACTOR_RENDER_LAYOUT_H
#define VERSUS_ACTOR_RENDER_LAYOUT_H

#include "versus_mem_stack.h"
#include "versus_scene_list.h"

typedef unsigned __int64 QWORD;
typedef unsigned short _WORD;

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fabs(double);
extern "C" double __cdecl atan2(double, double);
extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base, unsigned int Num, unsigned int Width,
    int(__cdecl *Compare)(const void *, const void *));
#pragma intrinsic(sqrt, fabs, atan2)

enum { INDEX_NONE = -1 };

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Square(const T A) { return A * A; }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }

struct FName {
    INT Index;
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FVector SafeNormal();
};

extern const FVector *GMath_Zero;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane &operator=(const FPlane &P)
    {
        X = P.X;
        Y = P.Y;
        Z = P.Z;
        W = P.W;
        return *this;
    }
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

struct FVector4 : public FPlane {
    FVector4() {}
    FVector4(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FPlane(InX, InY, InZ, InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FVector4 TransformFVector4(const FVector4 &P) const;
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
    FSphere TransformBy(const FMatrix &M) const;
};

struct FBox {
    FVector Min, Max;
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
};

// The cache of variable-size blocks that the render data lives in.
class FMemCache {
public:
    enum { COST_INFINITE = 0x1000000 };

    struct FCacheItem {
        QWORD Id;
        BYTE *Data;
        _WORD Time;
        BYTE Segment;
        BYTE Extra;
        INT Cost;
        FCacheItem *LinearNext;
        FCacheItem *LinearPrev;
        FCacheItem *HashNext;

        void Unlock() { Cost -= COST_INFINITE; }
    };

    BYTE *Get(QWORD Id, FCacheItem *&Item, INT Alignment);
    BYTE *Create(QWORD Id, FCacheItem *&Item, INT CreateSize, INT Alignment, INT SafetyPad);

    INT Initialized;
    INT Time;
    QWORD MruId;
    FCacheItem *MruItem;
    BYTE unk_14[0x10];
    FCacheItem *HashItems[16384];
};
extern FMemCache GCache;

inline QWORD MakeCacheID(DWORD Base, DWORD Index) { return (QWORD)Index * 256 + Base; }

class UClass;
class AActor;
class ALevelInfo;
class ULevel;
class FDynamicLight;

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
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

    INT Index;
    BYTE unk_8[0x14];
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;

    static TArray<UObject *> GObjObjects;

    UClass *GetClass() const { return Class; }
    static UObject *GetIndexedObject(INT Index)
    {
        if (Index >= 0 && Index < GObjObjects.Num())
            return GObjObjects(Index);
        return 0;
    }
    UBOOL IsA(const UClass *Base) const;
    UBOOL MightBeA(const UClass *Base) const;
    UBOOL IsProductOf(const UClass *Base) const;    // 0x92b40, the same test out of line
};

class UClass : public UObject {
public:
    UClass *SuperField;
    BYTE unk_2c[0x10c - 0x2c];
    DWORD unk_10c;
    DWORD unk_110;
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField) {
        if (TempClass == Base)
            return 1;
    }
    return 0;
}

// Quick test before the walk over the super classes: two numbers of the class objects.
inline UBOOL UObject::MightBeA(const UClass *Base) const
{
    if (!Base || Class == Base)
        return 1;
    return Class->unk_110 % Base->unk_10c == 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : 0;
}

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);
};

class UMeshInstance : public UPrimitive {
public:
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
    virtual FMatrix MeshToWorld();
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;

    FCoords GetBoneCoords(DWORD BoneIndex, DWORD unk);
};

class UMesh : public UPrimitive {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
};

struct FPointRegion {
    class AZoneInfo *Zone;
    INT iLeaf;
    BYTE ZoneNumber;
};

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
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
    virtual UPrimitive *GetPrimitive();

    AActor *GetLightingActor();
    FDynamicLight *GetLightRenderData();
    void SetDrawScale(FLOAT NewScale);
    FMatrix &LocalToWorld(FMatrix &Result) const;
    ULevel *GetLevel() const { return XLevel; }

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
    BYTE unk_10c[0x20]; // ActorNetChannels
    struct FDynamicActor *ActorRenderData;
    class FDynamicLight *LightRenderData;
    INT RenderRevision;
    TArray<DWORD> StaticSectionBatches;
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
    class FConvexVolume *FrustumPointer;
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
    TArray<class FOctreeNode *> OctreeNodes;
    class AActor *Deleted;
    FLOAT LatentFloat;
    INT CollisionTag;
    INT JoinedTag;
    TArray<class AActor *> Attached;
    TArray<class FProjectorRenderInfo *> Projectors;
    TArray<class FStaticMeshProjectorRenderInfo *> StaticMeshProjectors;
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
    BYTE unk_2a8[0x8]; // SimAnim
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

enum EDrawType {
    DT_Mesh = 2,
    DT_StaticMesh = 8
};
enum ELightEffect {
    LE_Sunlight = 19,
    LE_ESpotShadow = 22
};

class UShadowBitmapMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
    INT USize;
    INT VSize;
    BYTE unk_54[0x64 - 0x54];
    INT TextureInterfaces[2];
    AActor *ShadowActor;
    FVector LightDirection;
    FLOAT LightDistance;
    FLOAT LightFOV;
    BITFIELD Dirty : 1;
    BITFIELD Invalid : 1;
    BITFIELD bBlobShadow : 1;
    FLOAT CullDistance;
    BYTE ShadowDarkness;
};

class AProjector : public AActor {
public:
    BYTE unk_2f8[0x478 - 0x2f8];
    BITFIELD bProjectBSP : 1;
    BITFIELD bProjectTerrain : 1;
    BITFIELD bProjectStaticMesh : 1;
    BITFIELD bProjectParticles : 1;
    BITFIELD bProjectActor : 1;
};

class AShadowProjector : public AProjector {
public:
    AActor *ShadowActor;
    FVector LightDirection;
    FLOAT LightDistance;
    BITFIELD RootMotion : 1;
    BITFIELD bBlobShadow : 1;
    BITFIELD bShadowActive : 1;
    BITFIELD bAdaptFOV : 1;
    UShadowBitmapMaterial *ShadowTexture;
};

class APawn : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE unk_2f8[0x460 - 0x2f8];
    AShadowProjector *Shadow;
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x4fc - 0x2f8];
    INT RendMap;
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x3a8 - 0x2f8];
    FLOAT ShadowDarknessScale;
    FLOAT TimeDilation;
    FLOAT TimeSeconds;
};

class FCollisionOctreeA {
public:
    void __stdcall RemoveActor(AActor *Actor);
    void AddActor(AActor *Actor);
};

class UViewport : public UObject {
public:
    BYTE unk_28[8];
    APlayerController *Actor;
    BYTE unk_34[0x130 - 0x34];
    DOUBLE CurrentTime;
    BYTE unk_138[0x148 - 0x138];
    BYTE NextStencilBit;
    BYTE unk_149[3];
    UBOOL Precaching;
    BYTE unk_150[4];
    UBOOL bHitTesting;
};

struct FCheckResult {
    BYTE unk_0[0x40];
};

class UModel;

class ULevel : public UObject {
public:
    BYTE unk_28[4];
    TArray<AActor *> Actors;
    BYTE unk_38[0xf0 - 0x38];
    class UEngine *Engine;
    BYTE unk_f4[0x13c - 0xf4];
    UModel *Model;
    BYTE unk_140[0x3a48 - 0x140];
    FCollisionOctreeA *Hash;

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    class AZoneInfo *GetZoneActor(INT iZone) const;
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
        const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

inline void AActor::SetDrawScale(FLOAT NewScale)
{
    if (bCollideActors && GetLevel()->Hash)
        GetLevel()->Hash->RemoveActor(this);
    DrawScale = NewScale;
    if (bCollideActors && GetLevel()->Hash)
        GetLevel()->Hash->AddActor(this);
    bNetDirty = 1;
}

class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual class FMirrorSceneNode *AsMirrorSceneNode();
    virtual void VirtualSlot8();

    UViewport *Viewport;
    class FRenderTarget *RenderTarget;
    FSceneNode *Parent;
    INT Recursion;
    FMatrix WorldToCamera;
    FMatrix CameraToWorld;
    FMatrix CameraToScreen;
    FMatrix ScreenToCamera;
    FMatrix WorldToScreen;
    FMatrix ScreenToWorld;
    FVector ViewOrigin;
    FVector CameraX;
    FVector CameraY;
    FLOAT Determinant;
};

class FLevelSceneNode : public FSceneNode {
public:
    ULevel *Level;
    UModel *Model;
    AActor *ViewActor;
    INT ViewZone;
    INT InvisibleZone;
    DWORD StencilRef;
    struct FLevelRenderState *RenderState;
};

// The render data of a light, kept at AActor::LightRenderData.
class FDynamicLight {
public:
    AActor *Actor;
    INT Revision;
    FPlane Color;
    FVector Position;
    FVector Direction;
    FLOAT Radius;
    BITFIELD unk_34_b0 : 7;
    BITFIELD bFrustumTested : 1;
    BITFIELD bInFrustum : 1;
    INT SortKey;
    FLOAT Alpha;
};

struct FDynamicLightList {
    FDynamicLight *Light;
    FDynamicLightList *Next;

    FDynamicLightList(FDynamicLight *InLight, FDynamicLightList *InNext)
        : Light(InLight), Next(InNext) {}
};

// The render data of an actor, kept at AActor::ActorRenderData.
struct FDynamicActor {
    AActor *Actor;
    INT Revision;
    FLOAT Determinant;
    INT VisibilityTag;
    BYTE unk_10[0x90 - 0x10];
    FBox BoundingBox;
    FSphere BoundingSphere;
    BYTE unk_b8[4];
    UBOOL bTranslucent;
    BYTE unk_c0[4];
    UBOOL unk_c4;
    UBOOL bLightFriendly;
    BYTE unk_cc[0xe8 - 0xcc];
    FDynamicLightList *Lights;
    FDynamicLightList *EchelonLights;
    FDynamicLightList *HeatLights;
    TList<class FProjectorRenderInfo *> *Projectors;
};

#endif
