// versus_sbase_pawn_movement_layout.h -- actors, pawns and the skeletal mesh instance, for the
// movement animation of ASBasePawn
//
// Member names, types and offsets are those the retail script packages record for each class.
#ifndef VERSUS_SBASE_PAWN_MOVEMENT_LAYOUT_H
#define VERSUS_SBASE_PAWN_MOVEMENT_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double Value);

class UObject;
class UClass;
class UFunction;
class UProperty;
class UPackageMap;
class UActorChannel;
struct FPropertyRetirement;
enum ELevelTick { LEVELTICK_TimeOnly, LEVELTICK_ViewportsOnly, LEVELTICK_All };
class FArchive;
struct FFrame;
struct FStateFrame;
struct FRotator;
struct FPropertyRetirement;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// What the last variable expression addressed.
extern BYTE      *GPropAddr;
extern UObject   *GPropObject;
extern UProperty *GProperty;

// Hardcoded names, by their index in the name table.
enum EName {
#define REGISTER_NAME(Symbol, Index, Flags, Text) NAME_##Symbol = Index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

// An index into the global name table.
class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FVector operator-=(const FVector &V)
    {
        X -= V.X;
        Y -= V.Y;
        Z -= V.Z;
        return *this;
    }
    friend FVector operator^(const FVector &A, const FVector &B)
    {
        return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
    }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FLOAT Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }
    FLOAT Size2D() const { return (FLOAT)sqrt(X * X + Y * Y); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    UBOOL IsZero() const { return X == 0.0f && Y == 0.0f && Z == 0.0f; }
    UBOOL Normalize();
    FVector SafeNormal() const;
    FVector SafeNormalInPlace();
    FRotator Rotation();
    FVector TransformPointBy(const struct FCoords &Coords) const;
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    FVector Vector() const;
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const;
    FVector TransformFVector(const FVector &V) const;
};

struct FColor {
    BYTE B, G, R, A;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords &operator*=(const FCoords &Coords);
    FCoords operator*(const FCoords &Coords) const;
    FCoords operator*(const FRotator &R) const;
    FCoords operator/(const FRotator &R) const;
    FRotator OrthoRotation() const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;
extern const FVector &GMath_Zero;   // the zero vector
extern const FVector &GMath_UnitZ;  // straight up

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray();
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count = 1);
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Shrink(INT ElementSize);
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    ~TArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT AddItem(const T &Item)
    {
        INT NewIndex = FArray::Add(1, sizeof(T));
        (*this)(NewIndex) = Item;
        return NewIndex;
    }
    void Insert(INT Index, INT Count) { FArray::Insert(Index, Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Shrink();
};

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const FString &Other);
    FString(const TCHAR *Text);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Text);
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

// Core.Object: 0x28 bytes, 22 virtual functions
class UObject {
public:
    virtual DWORD __stdcall QueryInterface(const struct FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void IsPendingKill();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void CallFunction();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void NetDirty(UProperty *Property);

    INT          Index;
    BYTE         unk_8[0x4];
    FStateFrame *StateFrame;    // set while the object runs state code
    BYTE         unk_10[0x8];
    UObject     *Outer;
    DWORD        ObjectFlags;
    FName        Name;
    UClass      *Class;

    FName GetFName() const { return Name; }
    UClass *GetClass() const { return Class; }
    UBOOL IsA(UClass *SomeBase) const;
    UBOOL IsInState(FName StateName) const;
    UObject *FindInStateOrClass(FName InName, INT Global);
    UFunction *FindFunctionChecked(FName InName, INT Global);
    static UObject *StaticFindObject(UClass *ObjectClass, UObject *Outer, FName Package, FName Group,
                                     FName ObjectName, UBOOL ExactClass);
};

class UField : public UObject {
public:
    virtual void AddCppProperty(UProperty *Property);
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

struct FFieldHashEntry {
    UObject *Field;
    INT      Next;
};

// The fields of one structure by name.
struct FFieldHash {
    INT              HashCount;
    FFieldHashEntry *Entries;
};

class UStruct : public UField {
public:
    BYTE unk_30[0x68 - 0x30];

    UStruct *GetSuperStruct() const { return (UStruct *)SuperField; }
};

class UState : public UStruct {
public:
    BYTE       unk_68[0x80 - 0x68];
    FFieldHash FieldHash;
};

enum { CLASS_NativeReplication = 0x800, CLASS_IsAUFunction = 0x80000 };  // second name invented

class UClass : public UState {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DWORD ClassCastFlags;
    BYTE  unk_8c[0x10c - 0x8c];
    DWORD Prime;                // name invented
    DWORD PrimeProduct;           // name invented
};

class UProperty : public UField {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE  unk_30[0x56 - 0x30];
    _WORD RepIndex;
};

// The state of one executing script function.
struct FFrame {
    void    *VTable;
    UStruct *Node;              // the function or state being executed
    UObject *Object;            // the object it executes on
    BYTE    *Code;              // next bytecode to read
    BYTE    *Locals;

    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// The frame of an object that runs state code.
struct FStateFrame : public FFrame {
    BYTE    unk_14[0x4];
    UState *StateNode;
};

// Object, if it is of class T or of a class made from it.
template<class T> inline T *Cast(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == &T::PrivateStaticClass)
                return (T *)Object;
    return 0;
}

class AActor;
class AController;
class AEffects;
class AEmitter;
class AGameInfo;
class AGameReplicationInfo;
class AHUD;
class AInfo;
class AInventory;
class ALevelInfo;
class ALight;
class AMover;
class APawn;
class APlayerController;
class APlayerReplicationInfo;
class APlayerStart;
class AReplicationInfo;
class ASBasePawn;
class ASBasicGamePlayObject;
class ASBombTargetInteraction;
class ASBombTargetObjectiveTrigger;
class ASCamNetwork;
class ASComputerInteraction;
class ASCoronaLight;
class ASDisk;
class ASFlag;
class ASGPOControl;
class ASGadBomb;
class ASGadMultiMinesLauncher;
class ASGadTorche;
class ASGadTorcheLaser;
class ASGadget;
class ASGamePlayObject;
class ASGoggle;
class ASGoggleBeam;
class ASImpactManager;
class ASInteractObject;
class ASInteractionManager;
class ASLaserBeam;
class ASLogManager;
class ASObjective;
class ASObjectiveTrigger;
class ASOrientableObject;
class ASPAWNDEFENSE;
class ASPickupInteraction;
class ASPlayerCam;
class ASPlayerController;
class ASRJ45Checker;
class ASSavedMove;
class ASStickyCam;
class ASTriggerLight;
class ASWeapon;
class ASWeaponDefenseDummy;
class ASecurity;
class AShadowProjector;
class ASkyZoneInfo;
class ATeamInfo;
class AZoneInfo;
class UActorChannel;
class UCheatManager;
class UConvexVolume;
class UEchelonLightingMaterial;
class UI3DL2Listener;
class ULevel;
class ULevelSummary;
class UMaterial;
class UMesh;
class UMeshInstance;
class UModel;
class UNetConnection;
class UObjectPool;
class UParticleEmitter;
class UPlayer;
class UPlayerInput;
class UPrimitive;
class USXBoxLiveRef;
class USound;
class UStaticMesh;
class UStaticMeshInstance;
class UTexture;

struct FStaticMeshProjectorRenderInfoPtr {
    INT Ptr;
};

struct FSpawnInfo {
    UClass *SpawnClass;
    INT MinPercent;
    INT MaxPercent;
    UParticleEmitter *SpawnParticle;
    BITFIELD Scaled : 1;
    AActor *SpawnedActor;
};

struct FSnapCameraStruct {
    FVector Position;
    FVector RotationRow0;
    FVector RotationRow1;
    FVector RotationRow2;
    INT FOV;
    FLOAT TargetDistance;
};

struct FSnapCameraFloorStruct {
    FLOAT FloorZ;
    UTexture *FloorMapTexture;
};

struct FProjectorRenderInfoPtr {
    INT Ptr;
};

struct FPointRegion {
    AZoneInfo *Zone;
    INT iLeaf;
    BYTE ZoneNumber;
};

struct FLightRenderDataPtr {
    INT Ptr;
};

struct ECamParam {
    FVector offset[4];
    FLOAT Distance[4];
    INT minYaw;
    INT maxYaw;
    INT minPitch;
    INT maxPitch;
    FLOAT Damping;
    FLOAT interSpeed;
    FLOAT collInterSpeed;
    FLOAT collCBInterSpeed;
    FLOAT targetXYSpeed;
    FLOAT targetZSpeed;
    FLOAT twigX;
    FLOAT twigZ;
    FLOAT biasCut;
    FLOAT biasSlope;
    FLOAT offsetSpeed;
    INT useAngles;
    INT alignPawn;
    INT usePitchCurve;
    INT useCollTarget;
    INT useCylColl;
    INT useColl;
    INT useTwig;
};

struct FDamagedMesh {
    UStaticMesh *StaticMesh;
    INT Percent;
    BITFIELD bDisableCollision : 1;
    UMaterial *Skin;
    FName Event;
    BYTE EventType;
};

struct FDamageInfos {
    BYTE DamageType;
    INT Damage;
    INT PillTag;
    INT Time;
};

struct FCompressedPosition {
    FVector Location;
    FRotator Rotation;
    FVector Velocity;
};

struct FBox {
    FVector Min;
    FVector Max;
};

struct FBigServerMoveStruct {
    FLOAT MSATime;
    FLOAT TimeStamp;
    INT View;
    INT Val0;
    INT Val1;
    INT iDiversInfos;
    FVector InAccel;
    FVector ClientLoc;
    FVector Vel;
    FVector ZipP1;
    FVector DifZipP2;
    FVector vect3;
    FVector vectUnit;
};

struct FBatchReference {
    INT BatchIndex;
    INT ElementIndex;
};

struct FAnimRep {
    FName AnimSequence;
    BYTE AnimLoop;
    BYTE AnimRate;
    BYTE AnimFrame;
    BYTE TweenRate;
};

struct FActorRenderDataPtr {
    INT Ptr;
};

struct FActorNetChannel {
    UNetConnection *ActorConnection;
    UActorChannel *NetChannel;
};

// Engine.Actor: 0x2f8 bytes
class AActor : public UObject {
public:
    void UnkFunc_109b04d0(INT First, INT Last, FLOAT Step);     // fades channels out
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    ULevel *GetLevel() const { return XLevel; }
    FRotator GetViewRotation();
    void SetDrawScale3D(FVector NewScale3D);
    UBOOL IsOwnedBy(const AActor *Other) const
    {
        for (const AActor *Arg = this; Arg; Arg = Arg->Owner)
            if (Arg == Other)
                return 1;
        return 0;
    }
    struct FCheckResult TraceBone(FVector TraceEnd, FVector TraceStart, bool bTraceActors,
                                  bool bGetMaterial);

    virtual void VirtualSlot22();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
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
    virtual void PlayAnim(INT Channel, FName Sequence, FLOAT Rate = 1.0f, FLOAT TweenTime = 0.1f,
                          UBOOL bLoop = 0, UBOOL bBackwards = 0, UBOOL bContinueAtFrame = 0,
                          INT Extra = 0);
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
    UStaticMesh *StaticMesh;
    AActor *Owner;
    AActor *Base;
    FActorNetChannel ActorNetChannels[4];
    FActorRenderDataPtr ActorRenderData;
    FLightRenderDataPtr LightRenderData;
    INT RenderRevision;
    TArray<FBatchReference> StaticSectionBatches;
    UEchelonLightingMaterial *EchelonLightMaterial;
    FLOAT NearPlaneRatio;
    FLOAT EchelonRange;
    FLOAT SpotHeight;
    FLOAT SpotWidth;
    FLOAT EchelonBias;
    FLOAT EchelonNormalInfluence;
    INT perspectiveViewSlideBack;
    UStaticMesh *LightBeamMesh;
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
    APawn *Instigator;
    USound *AmbientSound;
    INT m_AmbientSoundRequest;
    ALevelInfo *Level;
    ULevel *XLevel;
    FLOAT LifeSpan;
    FPointRegion Region;
    FLOAT TimerRate;
    UMesh *Mesh;
    FLOAT LastRenderTime;
    TArray<INT> Leaves;
    FLOAT TimerCounter;
    UMeshInstance *MeshInstance;
    FLOAT LODBias;
    TArray<AActor *> Touching;
    TArray<INT> OctreeNodes;
    AActor *Deleted;
    FLOAT LatentFloat;
    INT CollisionTag;
    INT JoinedTag;
    TArray<AActor *> Attached;
    TArray<FProjectorRenderInfoPtr> Projectors;
    TArray<FStaticMeshProjectorRenderInfoPtr> StaticMeshProjectors;
    UMaterial *Texture;
    UStaticMeshInstance *StaticMeshInstance;
    UStaticMeshInstance *StaticMeshInstanceOnPSX2;
    UStaticMeshInstance *StaticMeshInstanceOnXBOX;
    UModel *Brush;
    FLOAT DrawScale;
    TArray<UMaterial *> Skins;
    UMaterial *RepSkin;
    UConvexVolume *AntiPortal;
    FLOAT CullDistance;
    FLOAT ScaleGlow;
    TArray<AActor *> IgnoredEchelonLights;
    FLOAT CollisionRadius;
    FLOAT CollisionHeight;
    FLOAT SoundRadius;
    FLOAT TransientSoundVolume;
    FLOAT TransientSoundRadius;
    FLOAT Mass;
    FRotator RotationRate;
    FRotator DesiredRotation;
    AActor *PendingTouch;
    FLOAT ForceRadius;
    FLOAT ForceScale;
    UClass *MessageClass;
    FAnimRep SimAnim;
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

// Engine.Pawn: 0x4b0 bytes
class APawn : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    virtual void VirtualSlot83();

    FVector ConstantAcceleration;
    FVector Floor;
    FVector noise1spot;
    FVector noise2spot;
    FVector WalkBob;
    FVector TakeHitLocation;
    FVector TearOffMomentum;
    FVector OldAcceleration;
    FCompressedPosition PawnPosition;
    FVector vLocationBeforeRM;
    INT rRotBeforeRM;
    AController *Controller;
    FLOAT NetRelevancyTime;
    APlayerController *LastRealViewer;
    AActor *LastViewer;
    FLOAT DesiredSpeed;
    FLOAT MaxDesiredSpeed;
    FLOAT HearingThreshold;
    FLOAT Alertness;
    FLOAT SightRadius;
    FLOAT PeripheralVision;
    FLOAT SkillModifier;
    FLOAT AvgPhysicsTime;
    FLOAT MeleeRange;
    APlayerStart *Anchor;
    FLOAT UncrouchTime;
    FLOAT SPawnTime;
    FLOAT GroundSpeed;
    FLOAT AirSpeed;
    FLOAT LadderSpeed;
    FLOAT AccelRate;
    FLOAT JumpZ;
    FLOAT AirControl;
    FLOAT WalkingPct;
    FLOAT CrouchedPct;
    FLOAT GrabbingPct;
    FLOAT MaxFallSpeed;
    FLOAT BaseEyeHeight;
    FLOAT EyeHeight;
    FLOAT SplashTime;
    FLOAT CrouchHeight;
    FLOAT CrouchRadius;
    FLOAT OldZ;
    INT Health;
    FLOAT LastPainTime;
    FLOAT noise1time;
    APawn *noise1other;
    FLOAT noise1loudness;
    FLOAT noise2time;
    APawn *noise2other;
    FLOAT noise2loudness;
    FLOAT LastPainSound;
    FLOAT Bob;
    FLOAT LandBob;
    FLOAT AppliedBob;
    FLOAT bobtime;
    FLOAT SoundDampening;
    FLOAT DamageScaling;
    TArray<INT> BoneMirrors;
    FString MenuName;
    AShadowProjector *Shadow;
    UClass *BloodEffect;
    UClass *LowGoreBlood;
    APlayerReplicationInfo *PlayerReplicationInfo;
    APlayerStart *LastStartSpot;
    FLOAT LastStartTime;
    FLOAT OldRotYaw;
    FLOAT BaseMovementRate;
    FLOAT BlendChangeTime;
    FLOAT MovementBlendStartTime;
    FLOAT ForwardStrafeBias;
    FLOAT BackwardStrafeBias;
    FString OwnerName;
    FName AnimAction;
    BYTE EMFChannel;
    BYTE FlashCount;
    BYTE Visibility;
    BYTE SelfIllumFactor;
    BYTE ReducedDamageType;
    BYTE HitDamageType;
    BYTE OldPhysics;
    BITFIELD initSlowReplication : 1;
    BITFIELD bJustLanded : 1;
    BITFIELD bIsWalking : 1;
    BITFIELD bWarping : 1;
    BITFIELD bWantsToCrouch : 1;
    BITFIELD bIsCrouched : 1;
    BITFIELD bTryToUncrouch : 1;
    BITFIELD bCanCrouch : 1;
    BITFIELD bCrawler : 1;
    BITFIELD bReducedSpeed : 1;
    BITFIELD bJumpCapable : 1;
    BITFIELD bCanJump : 1;
    BITFIELD bCanWalk : 1;
    BITFIELD bCanFly : 1;
    BITFIELD bCanStrafe : 1;
    BITFIELD bAvoidLedges : 1;
    BITFIELD bStopAtLedges : 1;
    BITFIELD bNoJumpAdjust : 1;
    BITFIELD bCountJumps : 1;
    BITFIELD bSimulateGravity : 1;
    BITFIELD bUpdateEyeheight : 1;
    BITFIELD bIgnoreForces : 1;
    BITFIELD bNoVelocityUpdate : 1;
    BITFIELD bCanWalkOffLedges : 1;
    BITFIELD bCanBeBaseForPawns : 1;
    BITFIELD bClientCollision : 1;
    BITFIELD bSimGravityDisabled : 1;
    BITFIELD bDirectHitWall : 1;
    BITFIELD bThumped : 1;
    BITFIELD bInvulnerableBody : 1;
    BITFIELD bAutoActivate : 1;
    BITFIELD bCanPickupInventory : 1;
    BITFIELD bUpdatingDisplay : 1;
    BITFIELD bAmbientCreature : 1;
    BITFIELD bLOSHearing : 1;
    BITFIELD bSameZoneHearing : 1;
    BITFIELD bAdjacentZoneHearing : 1;
    BITFIELD bMuffledHearing : 1;
    BITFIELD bAroundCornerHearing : 1;
    BITFIELD bDontPossess : 1;
    BITFIELD bAutoFire : 1;
    BITFIELD bRollToDesired : 1;
    BITFIELD bCachedRelevant : 1;
    BITFIELD bUseCompressedPosition : 1;
    BITFIELD bWeaponBob : 1;
    BITFIELD bSpecialCalcView : 1;
    BITFIELD bNoWeaponFiring : 1;
    BITFIELD bIsTyping : 1;
    BITFIELD bPhysicsAnimUpdate : 1;
    BITFIELD bWasCrouched : 1;
    BITFIELD bWasWalking : 1;
    BITFIELD bWasOnGround : 1;
    BITFIELD bInitializeAnimation : 1;
    BITFIELD bPlayedDeath : 1;
    BITFIELD bIgnoreOwnEchelonLights : 1;
};

// SBase.SBasePawn: 0xb60 bytes
class ASBasePawn : public APawn {
public:
    DECLARE_NATIVE(execLookAt)
    DECLARE_NATIVE(execAimAt)
    void LookAt(INT Type, const FVector &ViewDir, const FVector &OriginalDir, FLOAT MinHoriAngle,
             FLOAT MaxHoriAngle, FLOAT MinVertAngle, FLOAT MaxVertAngle);
    void AimAt(INT Type, const FVector &ViewDir, const FVector &OriginalDir, FLOAT MinHoriAngle,
            FLOAT MaxHoriAngle, FLOAT MinVertAngle, FLOAT MaxVertAngle);
    void AnimateHanging(FLOAT DeltaTime, FLOAT Horizontal, FLOAT Vertical);     // name invented
    void AnimateAgainstWall(FLOAT DeltaTime);   // name invented
    void AnimateClimbing(FLOAT DeltaTime);      // name invented
    void AnimateGrabbed(FLOAT DeltaTime);       // name invented
    // The original is virtual (slot 83). Here its address is taken for the link instead.
    void UpdateMovementAnimation(FLOAT DeltaTime);
    void StepAlongLedge(const FVector &Delta, FCheckResult &Hit);     // name invented

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FVector vGrabOffset;
    FVector vMoveAfterRM;
    FVector vSpeedAfterRM;
    FVector m_prevPos;
    USound *SoundStopSpeedPipe;
    FVector m_NormalArmsZone;
    FVector m_LedgeGrabArmsZone;
    FVector m_HandOverHandArmsZone;
    FVector m_NarrowLadderArmsZone;
    FVector m_PipeArmsZone;
    FVector m_ZipLineArmsZone;
    FVector m_FenceArmsZone;
    FVector m_NormalFeetZone;
    FVector m_CrouchedFeetZone;
    FVector m_CurrentArmsZone;
    FVector m_CurrentFeetZone;
    FVector m_geoNormal;
    FVector ZipP1;
    FVector ZipP2;
    FVector LastZipP;
    FVector NewZipP1;
    FVector NewZipP2;
    FVector vVandammePos;
    FVector vWallJumpDir;
    FVector vBackFeetNormal;
    FVector ReceivedVelocity;
    FVector ErrorDistance;
    FVector NormErrDist;
    FVector vDeltaMove;
    AActor *UsedObject;
    AActor *PreviousUsedObject;
    FRotator ReceivedRotation;
    FLOAT fSmoothTime;
    FLOAT fDistantTurnRate;
    UMaterial *MAT_SelfIlluminated;
    AEmitter *FlicFloc;
    ASBasePawn *m_InteractionTarget;
    ASBasePawn *m_AttackTarget;
    ASBasePawn *m_AttackedBy;
    ASBasePawn *m_PawnNoMoreGrabbed;
    ASBasePawn *m_PawnToTerminate;
    INT iLastWakeTime;
    FLOAT fPhysReposLinearSpeed;
    INT rRotAfterRM;
    INT SpecialYaw;
    FLOAT FootStepsVolume;
    FLOAT LocalFootStepsVolume;
    FLOAT Shock_FreezeDuration;
    FLOAT Shock_Duration[15];
    FLOAT Shock_AmplitudeCoeff;
    FLOAT Shock_SpeedCoeffWhenFreezeStop;
    FLOAT Shock_HeadShotHudSfxDuration;
    AActor *Shock_SfxActors[7];
    ASGamePlayObject *HandItem;
    ASFlag *CarriedFlag;
    TArray<ASDisk *> Disks;
    FLOAT PhosphoSkinTime;
    INT iLastWalkTime;
    FLOAT ZCDecal[16];
    BYTE IK_Type;
    BYTE IK_Type_Previous;
    BYTE IK_Type_LastTick;
    BYTE IK_TypeBeforeDamage;
    BYTE StrkType;
    INT sAction;
    INT AllActions[6];
    INT iNbAction;
    INT iNbActionInTable;
    INT iNbActionForDistantClient;
    INT iNbActionsSent;
    FLOAT fTimeOfLastActionChange;
    FLOAT fRepTimeOfLastActionChange;
    FLOAT fOldTimeOfLastActionChange;
    FLOAT fBlendCoeffRunAnim;
    FLOAT fBlendCoeffWalkAnim;
    BYTE iNbAmmoToReload;
    FLOAT JumpZ_SHL;
    FLOAT JumpX_SHL;
    FLOAT LowLimitForSlowCrouchOnly;
    FLOAT HighLimitForFastCrouchOnly;
    FLOAT LowLimitForWalkOnly;
    FLOAT HighLimitForRunOnly;
    FName AWaitCrIn0;
    FName AWaitCrOut0;
    FName AWaitCr0;
    FName AWalkCrFd0;
    FName AJoggCrFd0;
    FName AWalkCrRt0;
    FName AWalkCrTurnRt0;
    FName AWaitCrIn2;
    FName AWaitCrOut2;
    FName AWaitCr2;
    FName AWalkCrFd2;
    FName AJoggCrFd2;
    FName AWalkCrRt2;
    FName AWalkCrTurnRt2;
    FName ADamageStChestBack0;
    FName ADamageStChestForward0;
    FName ADamageStChestLeft0;
    FName ADamageStChestRight0;
    FName ADamageStArmRight0;
    FName ADamageStArmLeft0;
    FName ADamageStLegLeft0;
    FName ADamageStLegRight0;
    FName ADamageStElectric0;
    FName ADamageStChestBack2;
    FName ADamageStChestForward2;
    FName ADamageStChestLeft2;
    FName ADamageStChestRight2;
    FName ADamageStArmRight2;
    FName ADamageStArmLeft2;
    FName ADamageStLegLeft2;
    FName ADamageStLegRight2;
    FName ADamageStElectric2;
    FName ADamageCrChestBack0;
    FName ADamageCrChestForward0;
    FName ADamageCrChestLeft0;
    FName ADamageCrChestRight0;
    FName ADamageCrArmRight0;
    FName ADamageCrArmLeft0;
    FName ADamageCrLegLeft0;
    FName ADamageCrLegRight0;
    FName ADamageCrElectric0;
    FName ADamageCrChestBack2;
    FName ADamageCrChestForward2;
    FName ADamageCrChestLeft2;
    FName ADamageCrChestRight2;
    FName ADamageCrArmRight2;
    FName ADamageCrArmLeft2;
    FName ADamageCrLegLeft2;
    FName ADamageCrLegRight2;
    FName ADamageCrElectric2;
    FName ADrawCrouch2H;
    FName AUnDrawCrouch2H;
    FName ADrawStand2H;
    FName AUnDrawStand2H;
    FName AWaitSt0;
    FName AWalkStFd0;
    FName AWalkStRt0;
    FName AWalkStTurnRt0;
    FName AWaitSt2;
    FName AWalkStFd2;
    FName AWalkStRt2;
    FName AWalkStLt2;
    FName AWalkStTurnRt2;
    FName AJumpForwardR;
    FName AJumpForwardL;
    FName AJumpStart;
    FName AFall;
    FName AFall2H;
    FName AFallFree;
    FName AFallQuiet;
    FName ALandHi;
    FName ALandLow;
    FName ALandQuiet;
    FName ALandHi2H;
    FName ALandLow2H;
    FName ALandQuiet2H;
    FName ARunStFd2;
    FName ARunStFd0;
    FName ADeathStForward;
    FName ADeathStBack;
    FName ADeathStLeft;
    FName ADeathStRight;
    FName ADeathStDown;
    FName ADeathCrForward;
    FName ADeathCrBack;
    FName ADeathCrLeft;
    FName ADeathCrRight;
    FName ADeathCrDown;
    FName ADeathStForward2H;
    FName ADeathStBack2H;
    FName ADeathStLeft2H;
    FName ADeathStRight2H;
    FName ADeathStDown2H;
    FName ADeathCrForward2H;
    FName ADeathCrBack2H;
    FName ADeathCrLeft2H;
    FName ADeathCrRight2H;
    FName ADeathCrDown2H;
    FName AWakeStForward;
    FName AWakeStBack;
    FName AWakeStLeft;
    FName AWakeStRight;
    FName AWakeStDown;
    FName AWakeCrForward;
    FName AWakeCrBack;
    FName AWakeCrLeft;
    FName AWakeCrRight;
    FName AWakeCrDown;
    FName AWakeStForward2H;
    FName AWakeStBack2H;
    FName AWakeStLeft2H;
    FName AWakeStRight2H;
    FName AWakeStDown2H;
    FName AWakeCrForward2H;
    FName AWakeCrBack2H;
    FName AWakeCrLeft2H;
    FName AWakeCrRight2H;
    FName AWakeCrDown2H;
    FLOAT DamageLookupTable[15];
    FLOAT DamageSnipeLookupTable[15];
    FLOAT Fell_MinHeightForDmg;
    FLOAT Fell_MaxHeightForDmg;
    FLOAT Fell_MaxHeightForBigLand;
    FLOAT FootDirtyness;
    FLOAT DecreaseFootDirtyness;
    FColor StepColor;
    FName RightAnim;
    FName ForwardAnim;
    FName RunAnim;
    FName TurnAnim;
    FName CopyForwardAnim;
    FName CopyRightAnim;
    FName CopyRunAnim;
    FName LeftAnim;
    FLOAT RunningSpeed;
    FLOAT GrabbingSpeed;
    FLOAT fWalkSpeedLimit;
    FLOAT fRunSpeedLimit;
    ASGoggleBeam *GoggleBeam;
    FLOAT m_NormalArmsRadius;
    FLOAT m_LedgeGrabArmsRadius;
    FLOAT m_HandOverHandArmsRadius;
    FLOAT m_NarrowLadderArmsRadius;
    FLOAT m_PipeArmsRadius;
    FLOAT m_ZipLineArmsRadius;
    FLOAT m_FenceArmsRadius;
    FLOAT m_NormalFeetRadius;
    FLOAT m_CrouchedFeetRadius;
    FLOAT m_CurrentArmsRadius;
    FLOAT m_CurrentFeetRadius;
    INT nJumpNumber;
    FLOAT fBlendTimeWithC0;
    INT ChannelForBlendWithC0;
    FLOAT fLastRootMotionTimeCalled;
    INT iYawPitchFromView;
    INT iDesiredYawPitch;
    INT iSavedDesiredYawPitch;
    INT iReceivedDesiredYawPitch;
    INT iSmoothDifYaw;
    INT iLockRootMotionType;
    FLOAT ZipHeight;
    FLOAT Pipe4Height;
    FLOAT Pipe4DecalCol;
    FLOAT fOldFrame;
    FLOAT InRainHeatIntensity;
    FLOAT HeatTransitionTime;
    ASWeapon *MyWeapon;
    ASGadget *MyGadget;
    ASGadget *PadUpGadget;
    ASGadget *SelectedGadget;
    AActor *CurrentRainVolume;
    INT iMyPitch;
    INT ClientSmoothFlags;
    FLOAT fTimeSpy;
    FLOAT TimeSpyBullet;
    FLOAT iTeamSpying;
    FLOAT fTimeOfFeetLedge;
    BYTE RootMotionAdditionnalPhysics;
    BYTE TypeLedge;
    BYTE ZoneConfig;
    BYTE ZoneConfigForClient;
    BYTE WeaponLoaded;
    BYTE DesiredGlassEffect;
    FLOAT SlopeGlassEffect;
    FLOAT BGlassEffect;
    FLOAT GlassEffectEnergyUsePerTick;
    FLOAT PerturbationDuration;
    FLOAT PerturbationStartTime;
    FLOAT PerturbationValue;
    FLOAT PerturbationDefaultValue;
    INT CeilingDustMinSpeed;
    BYTE PipHFire;
    BYTE BTW;
    BYTE OldBTW;
    BYTE SPawnType;
    FLOAT TimerLog;
    ASBasePawn *PoisonnedBy;
    BITFIELD bKeepLocalVandammePos : 1;
    BITFIELD bGasMask : 1;
    BITFIELD bPoisonned : 1;
    BITFIELD bStillGrabbed : 1;
    BITFIELD bNoReposAtEnd : 1;
    BITFIELD bInternalChangePhysics : 1;
    FLOAT fPoisonned_HealthLostPerSecond;
    FLOAT bHealthDecrease;
    BITFIELD bReadyForShortLadder : 1;
    BITFIELD bReadyForHoistClimb : 1;
    BITFIELD bCanBeGrabbed : 1;
    BITFIELD bForceSpied : 1;
    BITFIELD bQuickGadgetHasBegun : 1;
    BITFIELD replicateGadgets : 1;
    BITFIELD bStickyShocking : 1;
    BITFIELD bGogglesUp : 1;
    BITFIELD bUsingCamNetwork : 1;
    BITFIELD bCanBeTerminated : 1;
    BITFIELD bStickyShockedInTheHead : 1;
    BITFIELD bReverseRM : 1;
    BITFIELD bUseAdditionnalPhysicsForRepos : 1;
    BITFIELD bServerControlsRepos : 1;
    BITFIELD bLyingOnGround : 1;
    BITFIELD bNoRunAnimation : 1;
    BITFIELD bActionsSendByServerMove : 1;
    BITFIELD bActionsHasBeenSentByServerMove : 1;
    BITFIELD bActionsSendWithVelocity : 1;
    BITFIELD bIsRolling : 1;
    BITFIELD bIsZipSpeed : 1;
    BITFIELD bSleeping : 1;
    BITFIELD bIsPipe4Decal : 1;
    BITFIELD bIsLeftPart : 1;
    BITFIELD bIsStopped : 1;
    BITFIELD bCanStop : 1;
    BITFIELD bBeginSpecial12Anim : 1;
    BITFIELD bInvertNextLeftPart : 1;
    BITFIELD bControlArmForVandamme : 1;
    BITFIELD bWeaponTransit : 1;
    BITFIELD bNoInterpoleSimulatedRotation : 1;
    BITFIELD bDidWeTurnABone : 1;
    BITFIELD bSpyBulletOn : 1;
    BITFIELD bDetectedByHBS : 1;
    BITFIELD bBinocularsOn : 1;
    BITFIELD bWet : 1;
    BITFIELD bStickySkinned : 1;
    INT aGadgetType[4];
    INT aNbChargesGad0;
    INT aNbChargesGad1;
    INT aNbChargesGad2;
    INT aNbChargesGad3;
    INT aNbChargesGad_Mate_A0;
    INT aNbChargesGad_Mate_A1;
    INT aNbChargesGad_Mate_A2;
    INT aNbChargesGad_Mate_A3;
    INT aIDGad_Mate_A0;
    INT aIDGad_Mate_A1;
    INT aIDGad_Mate_A2;
    INT aIDGad_Mate_A3;
    ASBasePawn *aBackPackOwner_A;
    INT aNbChargesGad_Mate_B0;
    INT aNbChargesGad_Mate_B1;
    INT aNbChargesGad_Mate_B2;
    INT aNbChargesGad_Mate_B3;
    INT aIDGad_Mate_B0;
    INT aIDGad_Mate_B1;
    INT aIDGad_Mate_B2;
    INT aIDGad_Mate_B3;
    ASBasePawn *aBackPackOwner_B;
};

// Engine.Info: 0x2f8 bytes
enum EPhysics {
    PHYS_Walking = 1, PHYS_Falling = 2, PHYS_RootMotion = 5, PHYS_OnPipe = 6, PHYS_Linear = 7,
    PHYS_OnVerticalPlane = 8, PHYS_Ledge = 9, PHYS_Vandamme = 10, PHYS_Repositionnal = 11,
    PHYS_FollowParent = 12, PHYS_OnLadder = 13, PHYS_OnPipeH = 14
};
enum ENetRole { ROLE_SimulatedProxy = 2 };
enum PawnType { SPAWNOFFENSE, SPAWNDEFENSE };
enum IK_Type_ { IKT_PIPH = 4, IKT_JCVD = 5 };
enum PipHFire_ { PipH4 = 2, PipH2 = 3 };

class AInfo : public AActor {
public:
};

// Engine.ZoneInfo: 0x340 bytes
class AZoneInfo : public AInfo {
public:
    ASkyZoneInfo *SkyZone;
    ASkyZoneInfo *ForcedSkyZone;
    FName ZoneTag;
    FString LocationName;
    BITFIELD bDistanceFog : 1;
    BITFIELD bClearToFogColor : 1;
    FColor m_RefAmbientColor;
    BYTE AmbientBrightness;
    BYTE AmbientHue;
    BYTE AmbientSaturation;
    FColor DistanceFogColor;
    FLOAT DistanceFogStart;
    FLOAT DistanceFogEnd;
    FLOAT DistanceFogBlendTime;
    UI3DL2Listener *ZoneEffect;
    BITFIELD bLonelyZone : 1;
    TArray<AZoneInfo *> ManualExcludes;
};

// Engine.LevelInfo: 0x55c bytes
class ALevelInfo : public AZoneInfo {
public:
    void FindLocalPlayerController();
    APlayerController *GetLocalPlayerController()
    {
        if (!LocalPlayerController)
            FindLocalPlayerController();
        return LocalPlayerController;
    }

    UTexture *pNoise0Gauss;
    UTexture *pThermalTexture_A;
    UTexture *pWhiteDotTexture;
    UTexture *pOmniAtten2D;
    UTexture *pSoundVisionBackground;
    UTexture *pEMFTexture;
    UEchelonLightingMaterial *DefaultEchelonLightMaterial;
    FSnapCameraStruct SnapshotCamera;
    TArray<FSnapCameraFloorStruct> MapFloors;
    UTexture *pLinearAttenuationTexture;
    UTexture *pLateAttenuationTexture;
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
    FString Title;
    FString Author;
    FString LevelEnterText;
    FString LocalizedPkg;
    APlayerReplicationInfo *Pauser;
    INT RecommendedNumPlayers;
    ULevelSummary *Summary;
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
    BYTE DetailMode;
    FVector CameraLocationDynamic;
    FVector CameraLocationTop;
    FVector CameraLocationFront;
    FVector CameraLocationSide;
    FRotator CameraRotationDynamic;
    USound *Song;
    INT SendAtTime;
    BYTE GEActivationMask;
    BYTE MTVSlope;
    BYTE MTVOffset;
    BYTE GlowThreshold;
    FLOAT Brightness;
    UTexture *Screenshot;
    UTexture *DefaultTexture;
    UTexture *WireframeTexture;
    UTexture *WhiteSquareTexture;
    UTexture *LargeVertex;
    INT HubStackLevel;
    BYTE LevelAction;
    AGameReplicationInfo *GRI;
    BYTE NetMode;
    FString ComputerName;
    FString EngineVersion;
    FString MinNetVersion;
    FString PreCacheGame;
    AGameInfo *Game;
    FLOAT DefaultGravity;
    UTexture *BindingTex;
    UTexture *HudTex;
    UTexture *BindingTex_DEF;
    UTexture *HudTex_DEF;
    FLOAT fDeathPawnHeight;
    TArray<INT> ActionPoints;
    INT NbPointsAttack;
    INT NbPointsDefense;
    APlayerStart *NavigationPointList;
    AController *ControllerList;
    APlayerController *LocalPlayerController;
    FString NextURL;
    BITFIELD bNextItems : 1;
    FLOAT NextSwitchCountdown;
    INT waitedClients;
    UObjectPool *ObjectPool;
    TArray<UMaterial *> PrecacheMaterials;
    TArray<UStaticMesh *> PrecacheStaticMeshes;
    FLOAT m_dT;
    BITFIELD stepOneFrame : 1;
    ASImpactManager *ImpactManager;
    INT iPBEnabled;
};

// Engine.Controller: 0x3c4 bytes
class AController : public AActor {
public:
    virtual void CheckHearSound(AActor *SoundMaker, INT Id, USound *Sound,
                                const FVector &Parameters, FLOAT Radius, UBOOL bAttenuate,
                                UBOOL bUnused);
    virtual void VirtualSlot79();
    virtual UBOOL IsLocalPlayerController();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();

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
    FString VoiceType;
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

#define ZERO_ANIMATION_BLEND_TIME 10000.0f      // name invented

typedef void *HMeshAnim;

// X held between Min and Max.
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// One animation channel. The members named by offset are only copied by the code here.
struct MeshAnimChannel {
    BYTE  unk_0[0x4];
    INT   MeshAnimIndex;
    FName AnimSequence;
    FLOAT AnimRate;
    FLOAT AnimFrame;
    INT   unk_14;
    INT   unk_18;
    INT   unk_1c;
    FLOAT OrigRate;
    BYTE  unk_24[0x2c - 0x24];
    INT   unk_2c;
    INT   unk_30;
    UBOOL bNotifies;
    INT   unk_38;
    BYTE  unk_3c[0x48 - 0x3c];
    UBOOL unk_48;
    BYTE  unk_4c[0x50 - 0x4c];
    FLOAT CurrentAlpha;
    BYTE  unk_54[0x5c - 0x54];
    INT   unk_5c;
    INT   unk_60;
    BYTE  unk_64[0x74 - 0x64];
    BYTE  unk_74;
    BYTE  unk_75[0x90 - 0x75];
};

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UMeshInstance : public UObject {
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
    virtual HMeshAnim GetAnimNamed(FName Name);
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual FLOAT AnimGetFrameCount(HMeshAnim Anim);
    virtual FLOAT AnimGetRate(HMeshAnim Anim);
    virtual INT AnimGetNotifyCount(HMeshAnim Anim);
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual UBOOL VirtualSlot56(INT Channel);
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag);
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL IsValidChannel(INT Channel) { return Channel >= 0 && Channel < Channels.Num(); }

    FName GetActiveSequence(INT Channel)
    {
        if (Channel < 0 || Channel >= Channels.Num())
            return NAME_None;
        return Channels(Channel).AnimSequence;
    }
    FLOAT GetBlendAlpha(INT Channel)
    {
        if (!IsValidChannel(Channel))
            return 0.0f;
        MeshAnimChannel &C = Channels(Channel);
        return C.CurrentAlpha;
    }
    FLOAT GetActiveFrame(INT Channel)
    {
        if (!IsValidChannel(Channel))
            return 0.0f;
        MeshAnimChannel &C = Channels(Channel);
        return C.AnimFrame;
    }
    void UpdateBlendAlpha(INT Channel, FLOAT Target, FLOAT Rate);
    // FAKEMATCH: the original calls UpdateBlendAlpha here as well. The link of the whole program
    // expanded some of its calls and kept others; this twin stands for the expanded ones.
    void StepBlendAlpha(INT Channel, FLOAT Target, FLOAT Rate);
    UBOOL ValidateAnimChannel(INT Channel);
    // FAKEMATCH: the original calls ValidateAnimChannel (0xb5910) here as well. The link of the
    // whole program expanded the calls of UpdateMovementAnimation and kept the others.
    UBOOL MakeAnimChannel(INT Channel)
    {
        if (Channel > 256 || Channel < 0)
            return 0;
        if (Channels.Num() <= Channel) {
            do {
                Channels.AddZeroed();
            } while (Channels.Num() <= Channel);
            Channels.Shrink();
        }
        return 1;
    }
    UBOOL __stdcall LockRootMotion(UBOOL bLock);        // the link passes both on the stack
    void SetBlendAlpha(INT Channel, FLOAT Alpha);
    void SetAnimSequence(INT Channel, FName Sequence);
    void CopyAnimation(INT SrcChannel, INT DestChannel);
    void SetAnimRate(INT Channel, FLOAT Rate);
    FLOAT GetActiveAnimRate(INT Channel);

    BYTE                    unk_28[0x100 - 0x28];
    TArray<MeshAnimChannel> Channels;
};

// USkeletalMeshInstance::StepBlendAlpha: moves the weight of a channel towards a target.
inline void USkeletalMeshInstance::StepBlendAlpha(INT Channel, FLOAT Target, FLOAT Rate)
{
    if (IsValidChannel(Channel)) {
        MeshAnimChannel &C = Channels(Channel);
        if (Abs(C.CurrentAlpha - Target) <= Rate)
            C.CurrentAlpha = Target;
        else if (Target > C.CurrentAlpha)
            C.CurrentAlpha += Rate;
        else
            C.CurrentAlpha -= Rate;
    }
}

// USkeletalMeshInstance::SetAnimRate: plays a channel at a multiple of its own rate.
inline void USkeletalMeshInstance::SetAnimRate(INT Channel, FLOAT Rate)
{
    if (IsValidChannel(Channel)) {
        MeshAnimChannel &C = Channels(Channel);
        C.AnimRate = Rate * C.OrigRate;
    }
}

#endif // VERSUS_SBASE_PAWN_MOVEMENT_LAYOUT_H
