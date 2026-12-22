// versus_level_collision_layout.h -- classes the level's collision and movement code uses
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end. A virtual function is named only where it is identified,
// otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it.
#ifndef VERSUS_LEVEL_COLLISION_LAYOUT_H
#define VERSUS_LEVEL_COLLISION_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double Value);
extern "C" double __cdecl atan2(double Y, double X);
extern "C" double __cdecl fabs(double Value);
#pragma intrinsic(sqrt, atan2, fabs)

class UObject;
class UNetDriver;
class UEngine;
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
template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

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
    friend FVector operator*(FLOAT Scale, const FVector &V)
    {
        return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
    }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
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
    FVector operator-=(const FVector &V);       // 0x406b0
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FLOAT Size2D() const { return appSqrt(X * X + Y * Y); }
    FLOAT SizeSquared2D() const { return X * X + Y * Y; }
    UBOOL IsZero() const { return X == 0.f && Y == 0.f && Z == 0.f; }
    UBOOL IsNearlyZero() const;                 // 0x11dcd0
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
    UBOOL operator==(const FRotator &R) const;  // 0x11dd40
    FRotator operator+(const FRotator &R) const
    {
        return FRotator(Pitch + R.Pitch, Yaw + R.Yaw, Roll + R.Roll);
    }
    FRotator operator-(const FRotator &R) const
    {
        return FRotator(Pitch - R.Pitch, Yaw - R.Yaw, Roll - R.Roll);
    }
    FRotator operator+=(const FRotator &R);     // 0x40910
    UBOOL operator!=(const FRotator &R) const
    {
        return Pitch != R.Pitch || Yaw != R.Yaw || Roll != R.Roll;
    }
};

struct FPlane : public FVector {
    FLOAT W;
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix operator*(const FMatrix &Other) const;
    struct FCoords Coords();
};

struct FTranslationMatrix : public FMatrix {
    FTranslationMatrix(const FVector &Delta);
};

struct FRotationMatrix : public FMatrix {
    FRotationMatrix(const FRotator &Rotation);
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
    FCoords &operator/=(const FRotator &R);
    FRotator OrthoRotation() const;
};

struct FGlobalMath {
    FCoords UnitCoords;

    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);
};
extern FGlobalMath GMath;
extern const FVector &GMath_Zero;
extern FVector *GZeroVector_10ccacc0;       // the same address, as versus_check_result.cpp names it
extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;

inline FVector FRotator::Vector() { return (GMath.UnitCoords / *this).XAxis; }

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray();
    INT Add(INT Count, INT ElementSize);
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    ~TArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
    UBOOL FindItem(const T &Item, INT &Index) const;
    void Insert(INT Index, INT Count) { FArray::Insert(Index, Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

// Core.Object: 0x28 bytes, 22 virtual functions
// Object flags. Names invented.
enum {
    RF_Destroyed = 0x00800000,      // ConditionalDestroy has run for this object
    RF_DebugDestroy = 0x80000000    // cleared when it runs
};

class UObject {
public:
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

    INT ConditionalDestroy()
    {
        if (Index != -1 && !(ObjectFlags & RF_Destroyed)) {
            ObjectFlags = (ObjectFlags & ~(RF_DebugDestroy | RF_Destroyed)) | RF_Destroyed;
            Destroy();
            return 1;
        }
        return 0;
    }
    void eventEndState();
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
    BYTE  unk_8c[0xac - 0x8c];
    TArray<BYTE> Defaults;
    BYTE  unk_b8[0x10c - 0xb8];
    DWORD Prime;                // name invented
    DWORD PrimeProduct;           // name invented
};

// A class's prime divides the product of every class made from it.
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (SomeBase && Class != SomeBase)
        return Class->PrimeProduct % SomeBase->Prime == 0;
    return 1;
}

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

// The frame of an object that runs state code. The mask sits on a four-byte boundary.
#pragma pack(push, 4)
struct FStateFrame : public FFrame {
    BYTE    unk_14[0x4];
    UState *StateNode;
    QWORD   ProbeMask;
};
#pragma pack(pop)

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
class ALevelInfo;
class AMover;
class APawn;
class AZoneInfo;
class UConvexVolume;
class UEchelonLightingMaterial;
class ULevel;
class UMaterial;
class UMesh;
class UMeshInstance;
class UModel;
class UNetConnection;
class UPrimitive;
class USound;
class UStaticMesh;
class UStaticMeshInstance;

struct FStaticMeshProjectorRenderInfoPtr {
    INT Ptr;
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

struct FBox {
    FVector Min;
    FVector Max;

    FBox() {}
    FBox(INT) : Min(GMath_UnitX), Max(GMath_Zero) {}    // a box that holds nothing yet
    FBox(const FVector &InMin, const FVector &InMax);
    FBox &operator+=(const FVector &Other);
    FVector GetCenter() const { return (Min + Max) * 0.5f; }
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
    ALevelInfo *GetLevelInfo() const { return Level; }
    void SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight);
    void eventAnimEnd(INT Channel);
    void eventPostTouch(AActor *Other);
    void eventBulletWentTru(AActor *Instigator, FVector HitLocation, FVector HitNormal,
                            FVector Momentum);
    UBOOL eventEncroachingOn(AActor *Other);
    void eventDestroyed();
    void eventLostChild(AActor *Other);
    void BeginTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    void EndTouch(AActor *Other, UBOOL bNoNotifySelf);
    void UpdateRelativeRotation();
    void ClearRenderData();             // 0x90de0, name invented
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
    // Whether Other holds this actor, directly or through other actors, or is this actor
    UBOOL IsBasedOn(const AActor *Other) const
    {
        for (const AActor *Arg = this; Arg; Arg = Arg->Base)
            if (Arg == Other)
                return 1;
        return 0;
    }
    // Whether this moves other actors with its static mesh. Name invented.
    UBOOL IsMovingMesh() const { return bCollideActors && StaticMesh && bIsAMover; }
    __forceinline FVector GetCylinderExtent() const
    {
        return FVector(CollisionRadius, CollisionRadius, CollisionHeight);
    }
    struct FCheckResult TraceBone(FVector TraceEnd, FVector TraceStart, bool bTraceActors,
                                  bool bGetMaterial);

    virtual void VirtualSlot22();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual UBOOL IsBlockedBy(const AActor *Other) const;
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
    virtual void NotifyDestroyed();                 // name invented
    virtual UBOOL ShouldTrace(AActor *SourceActor, DWORD TraceFlags);
    virtual UPrimitive *GetPrimitive();
    virtual UBOOL IsOverlapping(AActor *Other, struct FCheckResult *Hit);
    virtual void NotifyBump(AActor *Other);
    virtual void SetBase(AActor *NewBase, const FVector &NewFloor, INT bNotifyActor);
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void SetVolumes(const TArray<class AVolume *> &Volumes);
    virtual void SetVolumes();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void performPhysics(FLOAT DeltaTime);
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void SetZone(UBOOL bTest, UBOOL bForceRefresh);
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
    TArray<class FOctreeNode *> OctreeNodes;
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

class ALevelInfo : public AActor {
};

class AController : public AActor {
public:
    static UClass PrivateStaticClass;
};

class APawn : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE         unk_2f8[0x38c - 0x2f8];
    AController *Controller;
};

class AMover : public AActor {
public:
    static UClass PrivateStaticClass;
};

// A part of the level that knows which actors are in it.
class AVolume : public AActor {
public:
    static UClass PrivateStaticClass;

    UBOOL Encompasses(FVector Point);   // 0x12eec0
};

// What a point, line or encroachment check found. The names of the last members are invented.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult() : Material(0), unk_30(0), bNonBlocking(0) {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
    // FAKEMATCH: the constructor above; the link expands some of its uses and calls the others
    enum EExpanded { Expanded };
    __forceinline FCheckResult(FLOAT InTime, EExpanded)
        : Next(0), Actor(0), Location(*GZeroVector_10ccacc0), Normal(*GZeroVector_10ccacc0),
          Primitive(0), Time(InTime), Item(-1), Material(0), bNonBlocking(0) {}
    FCheckResult(AActor *InActor, const FVector &InLocation)
        : Actor(InActor), Location(InLocation) {}
    FCheckResult(const FCheckResult &Other);
    FCheckResult *&GetNext() { return Next; }
};

// Engine.Primitive
class UPrimitive : public UObject {
public:
    // Both return zero when something is touched.
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                             const FVector &Extent, DWORD ExtraNodeFlags);
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual FBox GetCollisionBoundingBox(const AActor *Owner) const;
    virtual UBOOL UseCylinderCollision(const AActor *Owner);

    BYTE unk_28[0x54 - 0x28];
};

struct FBspNode {
    BYTE unk_00[0x2c];
    INT  iSurf;
    BYTE unk_30[0x5c - 0x30];
};

struct FBspSurf {
    BYTE  unk_00[0x14];
    DWORD PolyFlags;
    BYTE  unk_18[0x2c - 0x18];
};

class UModel : public UPrimitive {
public:
    TArray<FBspNode> Nodes;
    BYTE             unk_60[0x94 - 0x60];
    TArray<FBspSurf> Surfs;
};

// The memory stack of short-lived arrays.
class FMemStack {
public:
    struct FTaggedMemory {
        FTaggedMemory *Next;
        INT            DataSize;
        BYTE           Data[1];
    };

    BYTE          *Top;
    BYTE          *End;
    INT            DefaultChunkSize;
    FTaggedMemory *TopChunk;

    static FTaggedMemory *UnusedChunks;

    BYTE *AllocateNewChunk(INT MinSize);
    void FreeChunks(FTaggedMemory *NewTopChunk);
    BYTE *PushBytes(INT AllocSize, INT Align)
    {
        BYTE *Result = (BYTE *)(((INT)Top + (Align - 1)) & ~(Align - 1));
        Top = Result + AllocSize;
        if (Top > End) {
            AllocateNewChunk(AllocSize + Align);
            Result = (BYTE *)(((INT)Top + (Align - 1)) & ~(Align - 1));
            Top = Result + AllocSize;
        }
        return Result;
    }
};

extern FMemStack GMem;

inline void *operator new(unsigned int Size, FMemStack &Mem) { return Mem.PushBytes(Size, 8); }
void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align);    // 0x9e4d0

// Remembers the top of a memory stack.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }
    // FAKEMATCH: Pop with the body of FMemStack::FreeChunks (0x57830). The link expands both at
    // some of a function's exits and only Pop at the others.
    __forceinline void PopExpanded()
    {
        if (SavedChunk != Mem->TopChunk) {
            while (Mem->TopChunk != SavedChunk) {
                FMemStack::FTaggedMemory *RemoveChunk = Mem->TopChunk;
                Mem->TopChunk = Mem->TopChunk->Next;
                RemoveChunk->Next = FMemStack::UnusedChunks;
                FMemStack::UnusedChunks = RemoveChunk;
            }
            if (Mem->TopChunk) {
                Mem->Top = Mem->TopChunk->Data;
                Mem->End = Mem->Top + Mem->TopChunk->DataSize;
            } else {
                Mem->Top = 0;
                Mem->End = 0;
            }
        }
        Mem->Top = Top;
    }

private:
    FMemStack                *Mem;
    BYTE                     *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

// The bits of a trace's flags. The names are invented: what the checks below test them for.
enum {
    TRACE_Level = 4,
    TRACE_StopAtFirstHit = 0x200,
    TRACE_SingleResult = 0x400,
    TRACE_ShootThrough = 0x20000
};

// The cube of an octree node.
struct FOctreeNodeBounds {
    FVector Center;
    FLOAT   HalfExtent;

    FOctreeNodeBounds(const FOctreeNodeBounds &Parent, INT Index);  // 0x118170
};
extern FOctreeNodeBounds RootNodeBounds;    // 0x373c9c

// LineTouchesBox (0x118020, name invented): whether the line from Start along Dir meets a box
UBOOL LineTouchesBox(const FVector &Center, const FVector &Radii, const FVector &Start,
                     const FVector &Dir, const FVector &OneOverDir);

class FCollisionOctree;

class FOctreeNode {
public:
    TArray<AActor *> Actors;
    FOctreeNode     *Children;      // eight of them, or none

    FOctreeNode();
    void ActorNonZeroExtentLineCheck(FCollisionOctree *Octree, const FOctreeNodeBounds *Bounds,
                                     DWORD TraceFlags);
    void ActorZeroExtentLineCheck(FCollisionOctree *Octree, FLOAT EnterX, FLOAT EnterY,
                                  FLOAT EnterZ, FLOAT LeaveX, FLOAT LeaveY, FLOAT LeaveZ,
                                  const FOctreeNodeBounds *Bounds, DWORD TraceFlags);
    void ActorOverlapCheck(FCollisionOctree *Octree, const FOctreeNodeBounds *Bounds);
};

// The actors of the level by place. A query leaves its arguments here for the nodes.
class FCollisionOctree {
public:
    FCollisionOctree();
    FCheckResult *ActorPointCheck(FMemStack &Mem, const FVector &Location, const FVector &Extent,
                                  DWORD TraceFlags, DWORD ExtraNodeFlags, UBOOL bSingleResult);
    FCheckResult *ActorLineCheck(FMemStack &Mem, const FVector &End, const FVector &Start,
                                 const FVector &Extent, DWORD TraceFlags, DWORD ExtraNodeFlags,
                                 AActor *SourceActor);
    void AddActor(AActor *Actor);
    void __stdcall RemoveActor(AActor *Actor);

    FOctreeNode  *RootNode;
    INT           CollisionTag;
    FCheckResult *ChkResult;
    FMemStack    *ChkMem;
    FVector       ChkEnd;
    FVector       ChkStart;
    FRotator      unk_28;
    FVector       ChkDir;
    FVector       ChkOneOverDir;
    FVector       ChkExtent;
    DWORD         ChkTraceFlags;
    DWORD         ChkExtraNodeFlags;
    AActor       *ChkActor;
    FLOAT         ChkRadiusSqr;
    FBox          ChkBox;
    INT           unk_80;
    FCheckResult *ChkFirstResult;
    FVector       RayOrigin;        // the start of the line, mirrored to run in positive directions
    INT           ParallelAxis;     // the axes the line does not move along
    INT           NodeTransform;    // the axes that are mirrored
};

// Engine.Level
class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, FVector *Refused = 0);
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination, UBOOL bTest = 0,
                       UBOOL bNoCheck = 0, UBOOL bAttachedMove = 0);
    UBOOL DestroyActor(AActor *Actor, UBOOL bNetForce = 0);
    UBOOL FindSpot(const FVector &Extent, FVector &Location);
    INT CheckSlice(FVector &Location, const FVector &Extent, INT &bIsClear);
    UBOOL CheckEncroachment(AActor *Actor, FVector Location, FRotator Rotation,
                            UBOOL bTouchNotify);
    UBOOL SinglePointCheck(FCheckResult &Hit, const FVector &Location, const FVector &Extent,
                           DWORD ExtraNodeFlags, ALevelInfo *Level);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
    FCheckResult *MultiPointCheck(FMemStack &Mem, const FVector &Location, const FVector &Extent,
                                  DWORD ExtraNodeFlags, ALevelInfo *Level, UBOOL bActors,
                                  UBOOL bOnlyWorldGeometry, UBOOL bSingleResult);
    FCheckResult *MultiLineCheck(FMemStack &Mem, FVector End, const FVector &Start,
                                 const FVector &Extent, DWORD TraceFlags, AActor *SourceActor,
                                 ALevelInfo *Level);
    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    INT GetActorIndex(AActor *Actor);           // 0x118000
    void RemoveFromLists(AActor *Actor);        // 0xf5250, name invented

    BYTE              unk_28[0x2c - 0x28];
    TArray<AActor *>  Actors;
    BYTE              unk_38[0xec - 0x38];
    UNetDriver       *NetDriver;
    UEngine          *Engine;
    BYTE              unk_f4[0x138 - 0xf4];
    UBOOL             bDestroyedActors : 1;     // name invented
    UModel           *Model;
    BYTE              unk_140[0x3a48 - 0x140];
    FCollisionOctree *Hash;
    AActor           *FirstDeleted;
};

typedef char SizeOfAActor[sizeof(AActor) == 0x2f8 ? 1 : -1];
typedef char OffsetOfHash[sizeof(ULevel) == 0x3a50 ? 1 : -1];
typedef char SizeOfFCollisionOctree[sizeof(FCollisionOctree) == 0x9c ? 1 : -1];

#endif // VERSUS_LEVEL_COLLISION_LAYOUT_H
