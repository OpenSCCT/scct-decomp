// versus_level_tick_layout.h -- classes the level tick and the replication of actors use
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end. A virtual function is named only where it is identified,
// otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it. The network classes come from the code that uses them.
#ifndef VERSUS_LEVEL_TICK_LAYOUT_H
#define VERSUS_LEVEL_TICK_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

class UObject;
class UClass;
class UFunction;
class UProperty;
class UPackageMap;
class UActorChannel;
struct FPropertyRetirement;
enum ELevelTick { LEVELTICK_TimeOnly, LEVELTICK_ViewportsOnly, LEVELTICK_All };
class FArchive;
class UEngine;
class UNetDriver;
struct FFrame;
struct FStateFrame;
struct FRotator;
struct FPropertyRetirement;

typedef unsigned __int64 QWORD;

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
template<class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}
template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator^(const FVector &V) const
    {
        return FVector(Y * V.Z - Z * V.Y, Z * V.X - X * V.Z, X * V.Y - Y * V.X);
    }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    friend FVector operator*(FLOAT Scale, const FVector &V);
    FVector operator+(const FVector &V) const;
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator/(FLOAT Scale) const
    {
        FLOAT RScale = 1.f / Scale;
        return FVector(X * RScale, Y * RScale, Z * RScale);
    }
    FVector operator*(const FVector &V) const { return FVector(X * V.X, Y * V.Y, Z * V.Z); }
    UBOOL operator==(const FVector &V) const { return X == V.X && Y == V.Y && Z == V.Z; }
    UBOOL operator!=(const FVector &V) const { return X != V.X || Y != V.Y || Z != V.Z; }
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
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FLOAT Size2D() const { return (FLOAT)sqrt(X * X + Y * Y); }
    FLOAT SizeSquared2D() const { return X * X + Y * Y; }
    UBOOL IsZero() const;
    UBOOL Normalize();
    FVector SafeNormal() const;
    FRotator Rotation();
    FVector TransformPointBy(const struct FCoords &Coords) const;
    FVector TransformVectorBy(const struct FCoords &Coords) const;
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    FVector Vector();
};

struct FPlane : public FVector {
    FLOAT W;
};

struct FSphere : public FVector {
    FLOAT W;

    FSphere() {}
};

struct FMatrix {
    FLOAT M[4][4];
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
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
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
extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;
__declspec(dllimport) extern const FVector GDownVector;

inline FVector FRotator::Vector() { return (GMath.UnitCoords / *this).XAxis; }

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray();
    INT  Add(INT Count, INT ElementSize);
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    ~TArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT AddItem(const T &Item)
    {
        INT Index = FArray::Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    void Insert(INT Index, INT Count) { FArray::Insert(Index, Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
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
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template,
                                         class FOutputDevice *Error, UObject *Ptr,
                                         UObject *SuperObject);

    virtual DWORD __stdcall QueryInterface(const struct FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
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
    UBOOL IsProbing(FName ProbeName) const;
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
    virtual UStruct *GetInheritanceSuper();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void CleanupDestroyed(BYTE *Data);

    UField *Children;
    BYTE    unk_34[0x68 - 0x34];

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
    BYTE  unk_8c[0xac - 0x8c];
    TArray<BYTE> Defaults;
    BYTE  unk_b8[0x104 - 0xb8];
    void (*ClassConstructor)(void *);
    BYTE  unk_108[0x10c - 0x108];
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
    QWORD   ProbeMask;
};

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE_OPTX(Var, Def) BYTE Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Object, if it is of class T or of a class made from it.
template<class T> inline T *Cast(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == &T::PrivateStaticClass)
                return (T *)Object;
    return 0;
}

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    return (!SomeBase || Class == SomeBase) ? 1
                                            : (Class->PrimeProduct % SomeBase->Prime) == 0;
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

// Values of AActor::Physics the code tests. The value 11 is not identified: a pawn that has it asks
// its controller about a wall even when it does not accelerate.
enum {
    PHYS_None = 0, PHYS_Walking = 1, PHYS_Falling = 2, PHYS_Unknown11 = 11
};

// Engine.Actor: 0x2f8 bytes
class AActor : public UObject {
public:
    ALevelInfo *GetLevelInfo() const { return Level; }
    void eventHitWall(FVector HitNormal, AActor *HitWall);
    void eventPhysicsVolumeProbe(FVector OldVelocity, FLOAT DeltaTime);    // name invented
    void physProjectile(FLOAT DeltaTime, INT Iterations);
    void TwoWallAdjust(const FVector &DesiredDir, FVector &Delta, const FVector &HitNormal,
                       const FVector &OldHitNormal, FLOAT HitTime);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    ULevel *GetLevel() const { return XLevel; }
    FRotator GetViewRotation();
    void SetDrawScale3D(FVector NewScale3D);
    UActorChannel *FindChannel(UNetConnection *Connection);     // name invented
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
    virtual void NotifyAnimEnd(INT Channel);        // name invented
    virtual void VirtualSlot40();
    virtual FCoords ToWorld() const;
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
    virtual UBOOL CheckOwnerUpdated();              // name invented
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void performPhysics(FLOAT DeltaTime);
    virtual void VirtualSlot56();
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void BoundProjectileVelocity();
    virtual void processHitWall(FVector &HitNormal, AActor *HitActor);
    virtual void processLanded(const FVector &HitNormal, AActor *HitActor, FLOAT RemainingTime,
                               INT Iterations);
    virtual void physFalling(FLOAT DeltaTime, INT Iterations);
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void stepUp(const FVector &GravDir, const FVector &DesiredDir, FVector Delta,
                        FCheckResult &Hit);
    virtual UBOOL ShrinkHitActor(AActor *HitActor);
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
    virtual UBOOL CheckOwnerUpdated();
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    virtual void processHitWall(FVector &HitNormal, AActor *HitActor);
    UBOOL CacheNetRelevant(UBOOL bRelevant, APlayerController *RealViewer,
                           AActor *Viewer);         // name invented
    void physFlying(FLOAT DeltaTime, INT Iterations);
    UBOOL CanCrouchWalk(const FVector &StartLocation, const FVector &EndLocation);
    UBOOL IsHumanControlled() const;
    void calcVelocity(FVector AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction,
                      INT bFluid, INT bBrake);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot78();
    virtual void startNewPhysics(FLOAT DeltaTime, INT Iterations);
    virtual void physicsRotation(FLOAT DeltaTime, const FVector &OldVelocity);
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

// Engine.Info: 0x2f8 bytes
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
    UBOOL eventNotifyHitWall(FVector HitNormal, AActor *HitActor);
    virtual void VirtualSlot78();
    virtual AActor *GetViewTarget();                // name invented
    virtual void VirtualSlot80();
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

// Engine.PlayerController: 0x604 bytes
class APlayerController : public AController {
public:
    static UClass PrivateStaticClass;
    virtual void CalcPlayerView(AActor *&ViewActor, FVector &ViewLocation, FRotator &ViewRotation,
                                UBOOL bInterpolate);    // name invented, last parameter a guess
    DECLARE_NATIVE(execStartFadeEffect)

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
    FString ProgressMessage[4];
    FLOAT ProgressTimeOut;
    FString ViewingFrom;
    FString OwnCamera;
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
    TArray<AActor *> MutedPlayers;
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
    FString m_szGlobalID;
    INT iPBEnabled;
};

enum { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };
enum { NAME_PROBEMIN = 300, NAME_PROBEMAX = 364 };

inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < NAME_PROBEMIN || ProbeName.Index >= NAME_PROBEMAX || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_PROBEMIN)));
}

// The result of a trace against the level.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UObject      *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult() {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

// The member variable of a class that carries no other type of its own: what a field iterator
// looks for when it zeroes the input axes.
class UFloatProperty : public UField {
public:
    static UClass PrivateStaticClass;

    BYTE  unk_30[0x34 - 0x30];
    DWORD PropertyFlags;
    BYTE  unk_38[0x3c - 0x38];
    INT   Offset;
};

enum { CPF_Input = 4 };

// Walks the fields of class T of a structure and of those it extends.
template<class T> class TFieldIterator {
public:
    TFieldIterator(UStruct *InStruct)
        : Struct(InStruct), Field(InStruct ? InStruct->Children : 0)
    {
        IterateToNext();
    }
    operator UBOOL() const { return Field != 0; }
    void operator++()
    {
        Field = Field->Next;
        IterateToNext();
    }
    T *operator->() const { return (T *)Field; }

    void IterateToNext()
    {
        while (Struct) {
            while (Field) {
                for (UStruct *Cls = Field->Class; Cls; Cls = Cls->GetSuperStruct())
                    if (Cls == &T::PrivateStaticClass)
                        return;
                Field = Field->Next;
            }
            Struct = Struct->GetInheritanceSuper();
            if (Struct)
                Field = Struct->Children;
        }
    }

private:
    UStruct *Struct;
    UField  *Field;
};

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);
};

class UModel : public UPrimitive {
public:
    BYTE FastLineCheck(const FVector &End, const FVector &Start);

    BYTE  unk_28[0x54 - 0x28];
    void *Nodes;                            // name invented
    INT   NumNodes;
    BYTE  unk_5c[0x104 - 0x5c];
    BYTE  RootOutside;
};

class UMeshInstance : public UObject {
};

class UMesh : public UPrimitive {
};

class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
};

USkeletalMesh *CastToSkeletalMesh(UObject *Object);     // name invented

class UPlayerInput : public UObject {
public:
    void eventPlayerInput(FLOAT DeltaTime);
};

class UPackageMap : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual INT ObjectToIndex(UObject *Object);
};

// What a connection has collected for its next packet: a bit archive.
struct FBitWriter {
    UBOOL IsError() const { return ArIsError; }
    _WORD GetNumBytes() const { return (Num + 7) >> 3; }

    BYTE         unk_0[0x2c];
    INT          ArIsError;
    BYTE         unk_30[0x40 - 0x30];
    TArray<BYTE> Buffer;
    _WORD        Num;
    _WORD        Max;
};

enum EConnectionState { USOCK_Invalid, USOCK_Closed, USOCK_Pending, USOCK_Open };
enum { MAX_CHANNELS = 0x1ff };
enum EChannelType { CHTYPE_None, CHTYPE_Control, CHTYPE_Actor };

#pragma pack(push, 4)
class UChannel : public UObject {
public:
    virtual void Init(UNetConnection *InConnection, INT InChannelIndex, UBOOL InOpenedLocally);
    virtual void VirtualSlot23();
    virtual void Close();
    UBOOL IsNetReady(UBOOL Saturate);

    UNetConnection *Connection;
    BYTE            unk_2c[0x38 - 0x2c];
    INT             NumOutRec;              // reliable bunches the other end has not received
    BYTE            unk_3c[0x5c - 0x3c];
};

class UActorChannel : public UChannel {
public:
    void SetChannelActor(AActor *InActor);
    void ReplicateActor();

    AActor  *Actor;                         // zero once the channel is closing
    INT      unk_60;
    DOUBLE   RelevantTime;
    BYTE     unk_6c[0x7d - 0x6c];
    BYTE     bActorDirty;                   // name invented
    BYTE     unk_7e[0x84 - 0x7e];
    INT      unk_84;
    BYTE     unk_88[0x90 - 0x88];
    INT      unk_90;
};

class UNetDriver : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void TickFlush();
    virtual void TickDispatch(FLOAT DeltaTime);

    BYTE                     unk_28[0x2c - 0x28];
    TArray<UNetConnection *> ClientConnections;
    UNetConnection          *ServerConnection;
    BYTE                     unk_3c[0x44 - 0x3c];
    DOUBLE                   Time;
    BYTE                     unk_4c[0x58 - 0x4c];
    FLOAT                    RelevantTimeout;
    BYTE                     unk_5c[0x8c - 0x5c];
    INT                      QueuedBytes;
};

class UPlayer : public UObject {
public:
    virtual void ReadInput(FLOAT DeltaTime);

    BYTE               unk_28[0x30 - 0x28];
    APlayerController *Actor;
};

// A UPlayer that shows on this machine.
class UViewport {
public:
    static UClass PrivateStaticClass;
};

class UNetConnection : public UPlayer {
public:
    // Whether the driver can take another packet; Saturate makes it full.
    UBOOL IsNetReady(UBOOL Saturate)
    {
        if (Saturate)
            Driver->QueuedBytes = -Out.GetNumBytes();
        return Driver->QueuedBytes + Out.GetNumBytes() <= 0;
    }
    UChannel *CreateChannel(EChannelType Type, UBOOL bOpenedLocally, INT ChannelIndex);

    BYTE             unk_34[0x68 - 0x34];
    UNetDriver      *Driver;
    EConnectionState State;
    BYTE             unk_70[0xb4 - 0x70];
    UPackageMap     *PackageMap;
    BYTE             unk_b8[0xe4 - 0xb8];
    DOUBLE           LastReceiveTime;
    BYTE             unk_ec[0xfc - 0xec];
    DOUBLE           LastRepTime;
    BYTE             unk_104[0x23c - 0x104];
    FBitWriter       Out;
    BYTE             unk_28c[0xef0 - 0x28c];
    UChannel        *Channels[MAX_CHANNELS];
    BYTE             unk_16ec[0x26fc - 0x16ec];
    TArray<UChannel *> OpenChannels;
    TArray<AActor *> SentTemporaries;
};
#pragma pack(pop)

class UEngine : public UObject {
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
    virtual FLOAT GetMaxTickRate();

    BYTE  unk_28[0x94 - 0x28];
    UBOOL bPaused;                          // name invented
};

// An actor made during the level's tick, still to be ticked itself.
struct FActorLink {
    AActor     *Actor;
    FActorLink *Next;

    FActorLink(AActor *InActor, FActorLink *InNext) : Actor(InActor), Next(InNext) {}
};

// One of the level's lists of actors of a kind. Name invented.
struct FActorList {
    TArray<AActor *> Actors;
    INT              unk_c;
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL Test = 0, UBOOL IgnorePawns = 0,
                    UBOOL IgnoreBases = 0, UBOOL NoFail = 0, UBOOL Unused = 0);
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination, UBOOL bTest, UBOOL bNoCheck,
                       UBOOL bAttachedMove);
    UBOOL SinglePointCheck(FCheckResult &Hit, const FVector &Location, const FVector &Extent,
                           DWORD ExtraNodeFlags, ALevelInfo *Level, UBOOL bActors);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce);
    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }

    void Tick(ELevelTick TickType, FLOAT DeltaTime);
    UBOOL IsPaused();
    void ServerTickClients(FLOAT DeltaTime);
    INT ServerTickClient(UNetConnection *Connection, FLOAT DeltaTime);
    void CleanupDestroyed(UBOOL bForce);
    void CompactLists();                    // name invented

    BYTE             unk_28[0x2c - 0x28];
    TArray<AActor *> Actors;
    BYTE             unk_38[0x5c - 0x38];
    FActorList       ActorLists[8];         // name invented
    TArray<AActor *> NetActors;             // the ninth list; name invented
    BYTE             unk_e8[0xec - 0xe8];
    UNetDriver      *NetDriver;
    UEngine         *Engine;
    BYTE             unk_f4[0x138 - 0xf4];
    DWORD            DirtyLists;            // a bit for each list with a deleted actor; invented
    UModel          *Model;
    BYTE             unk_140[0x190 - 0x140];
    DOUBLE           TimeSeconds;
    BYTE             unk_198[0x3a4c - 0x198];
    AActor          *FirstDeleted;
    FActorLink      *NewlySpawned;
    UBOOL            InTick;
    UBOOL            Ticked;                // the value bTicked takes this tick
    INT              iFirstDynamicActor;
    BYTE             unk_3a60[0x3a64 - 0x3a60];
    INT              NetTag;
};

void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

// V in the space of Coords. Free functions, because the link also sees the out-of-line members.
inline FVector TransformPoint(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformPoint(Coords, V, Temp);
    return Temp;
}

inline FVector TransformVector(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformVector(Coords, V, Temp);
    return Temp;
}

// The class sizes the packages record.
typedef char SizeOfAActor[sizeof(AActor) == 0x2f8 ? 1 : -1];
typedef char SizeOfAPawn[sizeof(APawn) == 0x4b0 ? 1 : -1];
typedef char SizeOfAController[sizeof(AController) == 0x3c4 ? 1 : -1];
typedef char SizeOfAPlayerController[sizeof(APlayerController) == 0x604 ? 1 : -1];

#endif // VERSUS_LEVEL_TICK_LAYOUT_H
