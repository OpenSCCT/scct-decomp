// versus_sbase_defense_layout.h -- the classes of versus_sbase_items_layout.h with the guards'
// weapons, the computer objective, the chaff grenade, the sprinkler and the interaction manager
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end. A virtual function is named only where it is identified,
// otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it.
#ifndef VERSUS_SBASE_DEFENSE_LAYOUT_H
#define VERSUS_SBASE_DEFENSE_LAYOUT_H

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
template<class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X < High ? X : High;
}
template<class T> inline T Abs(const T A) { return A >= (T)0 ? A : -A; }

// Set by a unit where retail's link left the subtraction out of line.
#ifndef VERSUS_VECTOR_CALL
#define VERSUS_VECTOR_CALL
#endif

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
#ifndef VERSUS_VECTOR_PLAIN_COPY   // set where retail copies vectors with integer moves
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
#endif
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
#ifdef VERSUS_VECTOR_CALLS   // set where retail calls the out-of-line copies
    FVector operator+(const FVector &V) const;
    FVector operator-(const FVector &V) const;
    FVector operator/=(FLOAT Scale);
    friend FVector operator*(FLOAT Scale, const FVector &V);
    FLOAT Size() const;
    FLOAT SizeSquared() const;
#else
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    VERSUS_VECTOR_CALL
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator/=(FLOAT Scale)
    {
        FLOAT Inverse = 1.0f / Scale;
        X *= Inverse;
        Y *= Inverse;
        Z *= Inverse;
        return *this;
    }
#ifdef VERSUS_VECTOR_SCALE_CALLED   // set where retail calls the out-of-line copy
    friend FVector operator*(FLOAT Scale, const FVector &V);
#else
    friend FVector operator*(FLOAT Scale, const FVector &V)
    {
        return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
    }
#endif
    FLOAT Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
#endif
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator-=(const FVector &V)
    {
        X -= V.X;
        Y -= V.Y;
        Z -= V.Z;
        return *this;
    }
#ifdef VERSUS_VECTOR_ADD_CALLED   // set where retail calls the out-of-line copy
    FVector operator+=(const FVector &V);
#else
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
#endif
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT Size2D() const { return (FLOAT)sqrt(X * X + Y * Y); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    UBOOL Normalize();
    UBOOL IsZero() const;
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
    FVector Vector();
};

struct FPlane : public FVector {
    FLOAT W;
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
    FCoords &operator*=(const FCoords &Coords);
    FCoords &operator/=(const FRotator &R);
    FCoords operator*(const FCoords &Coords) const;
    FCoords operator*(const FRotator &R) const;
    FCoords operator/(const FRotator &R) const;
    FRotator OrthoRotation() const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;
extern const FVector *GMath_UnitZ;  // (0, 0, 1)
extern const FVector *GMath_Zero;   // the zero vector

#ifndef VERSUS_ROTATOR_VECTOR_CALLED   // set where retail calls the out-of-line copy
inline FVector FRotator::Vector() { return (GMath.UnitCoords / *this).XAxis; }
#endif

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FArray(INT InNum, INT ElementSize);
    ~FArray();
    INT Num() const { return ArrayNum; }
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(const TArray &Other);
    ~TArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Insert(INT Index, INT Count) { FArray::Insert(Index, Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

// A dynamic array of T that belongs to an object. Name invented.
template<class T> class TOwnedArray : public TArray<T> {
public:
    UObject *Owner;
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
    UBOOL IsInState(FName StateName) const;
    UBOOL IsProbing(FName ProbeName);     // name invented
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
    BYTE *Defaults;             // the default object of the class
    BYTE  unk_b0[0x10c - 0xb0];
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

class ASCoronaLight;
class ASFlaque;
class AActor;
class ACarriedObject;
class AController;
class AEmitter;
class AGameInfo;
class AGameReplicationInfo;
class AHUD;
class AInfo;
class AInventory;
class ALevelInfo;
class AMover;
class APawn;
class APlayerController;
class APlayerReplicationInfo;
class APlayerStart;
class AProjectile;
class AProjector;
class AReplicationInfo;
class ASBasePawn;
class ASBasicGamePlayObject;
class ASCamNetwork;
class ASDisk;
class ASFlag;
class ASFlagDropZone;
class ASGPOControl;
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
class ASInterrupteur;
class ASLaserBeam;
class ASLogManager;
class ASMagicEvent;
class ASMateInteraction;
class ASObjective;
class ASObjectiveTrigger;
class ASOrientableObject;
class ASPAWNDEFENSE;
class ASPawnAttaque;
class ASPhosphoEmitter;
class ASPickupInteraction;
class ASPlayerCam;
class ASPlayerController;
class ASProjGrenade;
class ASProjPhospho;
class ASProjSmoke;
class ASRJ45Checker;
class ASRemoveSpyBulletInteraction;
class ASSavedMove;
class ASShareObjectInteraction;
class ASSmokeEmitter;
class ASSmokeLaunchEmitter;
class ASStickyCam;
class ASTriggerInteraction;
class ASTriggerLight;
class ASWeapon;
class ASWeaponAttaque;
class ASWeaponDefense;
class ASWeaponDefenseDummy;
class ASWeaponDefenseDummy_Shotgun;
class ASWeaponDefense_Shotgun;
class ASZoneTips;
class ASecurity;
class AShadowProjector;
class ASkyZoneInfo;
class ATeamInfo;
class AVolume;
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
class UParticleMaterial;
class UPlayer;
class UPlayerInput;
class USXBoxLiveRef;
class USound;
class UStaticMesh;
class UStaticMeshInstance;
class UTexture;

struct FSuperEvent {
    FName Event;
    FLOAT Delay;
    BYTE Type;
    BYTE ValidOn;
};

struct FWaitingEvent {
    FSuperEvent Event;
    AActor *Other;
    APawn *EventInstigator;
    FLOAT Time;
};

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

struct FRange {
    FLOAT Min;
    FLOAT Max;
};

struct FRangeVector {
    FRange X;
    FRange Y;
    FRange Z;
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

struct FEventGroup {
    TArray<FSuperEvent> EventGroup;
    INT Repeat;
    INT SequenceIndex;
    BITFIELD Sequence : 1;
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
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void eventNotifyNoise(FLOAT Loudness);
    void eventMirrorState(FName nomdustate, FName nomduLabel, UBOOL bDontSaveCurrentState,
                          AActor *AddActor);
    struct FCheckResult TraceBone(FVector TraceEnd, FVector TraceStart, bool bTraceActors,
                                  bool bGetMaterial);
    void eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                         FVector Momentum, BYTE DamageType, INT PillTag);
    ULevel *GetLevel() const { return XLevel; }
    void SetCollision(UBOOL bNewCollideActors, UBOOL bNewBlockActors, UBOOL bNewBlockPlayers);
    void UnkFunc_109b04d0(INT First, INT Last, FLOAT Step);   // fades animation channels
    void Invalidate();    // name invented
    void SetB0(FVector Value);  // stores DrawScale3D; named after its offset
    void eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator);
    void eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator);

    virtual void VirtualSlot22();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual UBOOL VirtualSlot26(AActor *Other);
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
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual UBOOL VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual UBOOL VirtualSlot56();
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void setPhysics(BYTE NewPhysics, AActor *NewFloor, const FVector &NewFloorV);
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bLoop,
                          INT Unk5, INT Unk6, INT Unk7);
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
    virtual void Crouch(UBOOL bClientSimulation);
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
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL VirtualSlot26(AActor *Other);
    virtual void Crouch(UBOOL bClientSimulation);
    DECLARE_NATIVE(execReinitBecauseOfDivergences)
    DECLARE_NATIVE(execFindHoistClimbType)
    DECLARE_NATIVE(execCheckIfCanStartSHL)
    DECLARE_NATIVE(execDetectedByMarqueurSpy)
    DECLARE_NATIVE(execFinishReloadAnimation)
    BYTE FindReachableHoist(class FGeometricElement *Ledge, FVector Start, FVector Direction,
                            UBOOL bThroughPawns);    // name invented
    UBOOL FindSHLStart(class FGeometricElement *Ledge, FVector &Start, FVector &Direction,
                       UBOOL bThroughPawns);    // name invented
    void FindClimbables(class FGeometricElement *&Current, class FGeometricElement *&Next);
    INT GetHoistType(class FGeometricElement *Ledge, FVector Start, FRotator Facing,
                     UBOOL bThroughPawns);    // name invented
    INT CheckLedgeGrab(BYTE Mode);
    void StandUp();    // name invented
    void ReinitBecauseOfDivergences();
    BYTE FindHoistClimbType(class FGeometricElement *Ledge, FVector Start, FVector Direction,
                            UBOOL bThroughPawns, UBOOL bQuickCheck);
    UBOOL CheckIfCanStartSHL(FVector &Start, FVector &Direction, FVector &Out1, FVector &Out2,
                             UBOOL bThroughPawns);
    void PlayWalkingAction(INT Action);
    void eventEvSetWeaponLoaded(INT num);
    void eventSetEMF();
    void eventTestAndSetEMFVisible();
    void eventBeginPhosphoSkin(FLOAT Duration);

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

// SBase.SPawnAttaque: 0xba4 bytes
class ASPawnAttaque : public ASBasePawn {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    DECLARE_NATIVE(execTickNative)
    DECLARE_NATIVE(execComputeEnergyLevel)
    void eventSetDesiredGlassValue(BYTE Value, FLOAT Speed);

    ASWeaponAttaque *WeaponDummy;
    FLOAT EnergyRefill;
    FLOAT HealthRefill;
    FLOAT MinTimeHealthRefill;
    FLOAT NextBloodSplatTime;
    FLOAT BloodDropStartTime;
    FLOAT CurrentBloodDropPerSecond;
    FLOAT BloodDropPerSecond;
    FLOAT BloodDropDuration;
    FLOAT MinBloodDropPerSecond;
    FLOAT BloodDropDecreaseDuration;
    INT EnergyLevelMax;
    INT EnergyRefillAmount;
    FLOAT EnergyLevel;
    INT NbPointsRefillable;
    INT NbPointsRefilledPerSecond;
    BITFIELD bSwitchLaserWhenDraw : 1;
};

// SBase.SPAWNDEFENSE: 0xb80 bytes
class ASPAWNDEFENSE : public ASBasePawn {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    DECLARE_NATIVE(execMyCheckBob)
    BITFIELD bDebug : 1;
    ASWeaponDefenseDummy *WeaponDummy;
    BITFIELD bLaserOn : 1;
    FLOAT CrouchingBob;
    FLOAT WalkingBob;
    ASGadTorche *Torche;
    ASGadTorcheLaser *TorcheLaser;
    FLOAT BaseCrouchEyeHeight;
};

// Engine.Inventory: 0x338 bytes
class AInventory : public AActor {
public:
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

// SBase.SGadget: 0x350 bytes
class ASGadget : public AInventory {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT GetUniqueIDByClass();

    ASGadget *MyGadget;
    FLOAT RefireRate;
    FLOAT LastUsed;
    BITFIELD bActivatable : 1;
    BITFIELD UseThrowForce : 1;
    BITFIELD IsAPadUpGadget : 1;
    USound *SND_EmptyCharge;
    UTexture *Texture_Glow;
};

// SBase.SGadMultiMinesLauncher: 0x428 bytes
class ASGadMultiMinesLauncher : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE NbIT;
    UClass *MineClass[3];
    AActor *HitActor;
    FVector HitLocation;
    FVector HitNormal;
    FString MineName[5];
    FString SpawnText[4];
    INT CanUse[5];
    FLOAT fMaxOppositeWallDistance[3];
    INT iCurrentMineType;
    INT iNbMineMax;
    FString TextTooManyMineInMap;
    FString TextCanSpawnMine;
};

// SBase.SWeapon: 0x37c bytes
class ASWeapon : public AInventory {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT Ammo;
    INT MaxAmmo;
    INT PercentDamageRefillable;
    INT BaseDamage;
    INT BaseMomentum;
    INT ShootingRange;
    INT WeaponJump;
    BYTE MyDamageType;
    USound *FireSingleShotSound;
    USound *ReloadSound;
    USound *EmptySound;
    USound *BulletSound;
    AController *Controller;
    FLOAT MaxDispersion;
    FLOAT MinDispersion;
    FLOAT DispersionActuelle;
    ASBasePawn *SBPawn;
};

// SBase.SWeaponAttaque: 0x3b0 bytes
class ASWeaponAttaque : public ASWeapon {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT ReloadTime;
    FLOAT RateOfFire;
    FLOAT LastShot;
    FVector FirstPersonRelativeOffset;
    INT OldWeaponLoaded;
    INT MuzzleCount;
    INT MyMuzzleCount;
    BITFIELD bLaserOn : 1;
    BITFIELD bLaserShouldBeOn : 1;
    AProjector *LaserProjector;
    ASLaserBeam *LaserBeam;
    USound *SndLaserOn;
};

// SBase.SWeaponDefense: 0x438 bytes
class ASWeaponDefense : public ASWeapon {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DECLARE_NATIVE(execNativeTickSWeaponDefense)
    DECLARE_NATIVE(execGetAccuracy)
    FLOAT GetAccuracy();
    void eventEventLocalMessage(const FString &Message, FLOAT Time, BYTE prio);
    FName PreviousState;
    FName AFirstShooSt;
    FName AFirstReloSt;
    FName AFirstReloGrenSt;
    FRotator AccurateRotation;
    FVector FirstPersonRelativeOffset;
    ASWeaponDefenseDummy *Dummy;
    UClass *DummyClass;
    UClass *MuzzleGeneriqueClass;
    UClass *MuzzleCanonClass;
    UClass *MuzzleDouilleClass;
    USound *SwitchROFSound;
    FString TextEmpty;
    FString TextReload;
    FString TextReloading;
    FLOAT RateOfFire;
    FLOAT PourcBTSingle;
    FLOAT PourcBTBurst;
    FLOAT PourcBTFullAuto;
    FLOAT TimeAccReset;
    FLOAT ValeurReculVer;
    FLOAT ValeurReculHor;
    FLOAT CMax;
    FLOAT CoefCaC;
    FLOAT CoefMed;
    FLOAT CoefMin;
    FLOAT DistCac;
    FLOAT DistMed;
    FLOAT DistLoin;
    INT BulletsToFire;
    INT BulletInARow;
    INT oldBulletInARow;
    INT ClipAmmo;
    INT ClipMaxAmmo;
    INT MinimumAmmoFlashReticule;
    BYTE ROFMode;
    BYTE PreviousROFMode;
    BITFIELD bDrawWeapon : 1;
    BITFIELD bDrawReticule : 1;
    BITFIELD bCanSnipe : 1;
};

// SBase.SWeaponDefense_Shotgun: 0x444 bytes
class ASWeaponDefense_Shotgun : public ASWeaponDefense {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DECLARE_NATIVE(execTraceFire)
    FVector GetMuzzleLocation();                // name invented
    DWORD GetDamage(FLOAT Distance);            // name invented
    FLOAT DemiAngleDispersion;
    FLOAT DemiAngleDispersion_Coeff;
    BYTE iNbAmmoToReload;
};

// SBase.SWeaponDefenseDummy: 0x318 bytes
class ASWeaponDefenseDummy : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    INT MuzzleCount;
    INT MyMuzzleCount;
    FVector MuzzleLoc;
    UClass *MuzzleClass;
    FName MuzzleBone;
    INT iState;
};

// SBase.SWeaponDefenseDummy_Shotgun: 0x324 bytes
class ASWeaponDefenseDummy_Shotgun : public ASWeaponDefenseDummy {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    INT MinProjDistance;
    INT MaxProjDistance;
    INT LocalMinDistanceCheck;
};

// Engine.Info: 0x2f8 bytes
class AInfo : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

// Engine.ReplicationInfo: 0x2f8 bytes
class AReplicationInfo : public AInfo {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

// Engine.PlayerReplicationInfo: 0x450 bytes
class APlayerReplicationInfo : public AReplicationInfo {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString StringSpectating;
    FString StringUnknown;
    FString PlayerName;
    FString CharacterName;
    FString OldCharacterName;
    FString OldName;
    FString PreviousName;
    FString sSpectatorMode;
    FString sRespawnTime;
    FString sFollowPlayer;
    FString sScore;
    FString sDeath;
    FString sObjectives;
    FString sSpawnLeft;
    FString sNoRespawnLeft;
    FString sRemainingTime;
    FString sPressStart;
    UClass *VoiceType;
    ATeamInfo *Team;
    ACarriedObject *HasFlag;
    AVolume *PlayerVolume;
    AZoneInfo *PlayerZone;
    FLOAT Score;
    INT Deaths;
    FLOAT ChattingTime;
    INT iNbObjectivesTaken;
    INT Ping;
    INT NumLives;
    INT iTipNumber;
    INT PlayerID;
    INT OnlineIDLow;
    INT OnlineIDHigh;
    INT OnlineTeamIDLow;
    INT OnlineTeamIDHigh;
    INT OnlineFlags;
    INT TeamID;
    INT GoalsScored;
    INT Kills;
    INT MyMeshNum;
    INT StartTime;
    INT GlobalScore;
    INT GlobalLevel;
    INT GlobalFinishedGamesRatio;
    INT GlobalSpyScore;
    INT GlobalSenScore;
    INT selGadgets;
    INT MinimapX;
    INT MinimapY;
    INT MinimapZ;
    INT MinimapYaw;
    BITFIELD IsChatting : 1;
    BITFIELD bAdmin : 1;
    BITFIELD bIsSpectator : 1;
    BITFIELD bOnlySpectator : 1;
    BITFIELD bWaitingPlayer : 1;
    BITFIELD bReadyToPlay : 1;
    BITFIELD bOutOfLives : 1;
    BITFIELD bWelcomed : 1;
    BITFIELD bReceivedPing : 1;
    BITFIELD bHasFlag : 1;
    BITFIELD bOnlineVoiceMuted : 1;
    BITFIELD bOnLiveVoiceHasMutedMe : 1;
    BITFIELD bVoiceBanned : 1;
    BITFIELD bReadyToPlayAgain : 1;
    BITFIELD bIAmServer : 1;
    BITFIELD bIAmClient : 1;
    BITFIELD bQuittedMatch : 1;
    BITFIELD allowVoiceChat : 1;
    BITFIELD bVisibleFromDedicatedServer : 1;
    BYTE voiceChatQuality;
};

// Engine.ZoneInfo: 0x340 bytes
class AZoneInfo : public AInfo {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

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
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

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
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void CheckHearSound(AActor *SoundMaker, INT Id, USound *Sound,
                                const FVector &Parameters, FLOAT Radius, UBOOL bAttenuate,
                                UBOOL bUnused);
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void VirtualSlot82();
    void eventOtherTeamCantHearMe();
    void eventPawnTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                             FVector Momentum, BYTE DamageType, INT PillTag,
                             INT PercentDamageRefillable);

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
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot83();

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

// SBase.SPlayerController: 0xc70 bytes
class ASPlayerController : public APlayerController {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void eventSetHudPerturbation(FLOAT Lenght);
    void eventClientChaffed();
    void eventAddMessageOnHud(INT Message);
    BYTE GrabReleaseMethode;
    BYTE LocToRelease;
    BYTE FRDir;
    ASSavedMove *UpdatingSMove;
    ASSavedMove *FirstSMove;
    ASSavedMove *LastSMove;
    FVector vUpdateLocation;
    FVector vUpdateVelocity;
    FVector vCamLocation;
    FRotator rCamRotation;
    AActor *aUpdateBase;
    ASPlayerController *PCChattingWith[3];
    ASRJ45Checker *rj45checker;
    USound *Snd_OpenInteraction;
    USound *Snd_OpenInventaire;
    USound *Snd_OpenBackPack;
    FBigServerMoveStruct BSMS;
    FDamageInfos LastDamages[10];
    FName RPreviousState;
    ASBasePawn *SBPawn;
    ASBasePawn *TargetPawn;
    ASBasePawn *SpecTarget;
    BYTE SPawnType;
    AActor *VoiceChatTarget;
    AActor *ActorPassedByMirrorState;
    ASInteractObject *UsedInterraction;
    APlayerController *PC_spectated;
    ASInteractionManager *IManager;
    ASPlayerCam *m_camera;
    ASGoggle *Goggle;
    ASLogManager *PlayerLog;
    USXBoxLiveRef *LiveService;
    FString TextGadgetRefillDoneOnMate;
    FString TextNoSurface;
    FString TextTooFar;
    FString TextNoModemLeft;
    FString TextJammered;
    FString TextModemCantSee;
    FString TextNeutralizationInProgress;
    FString TextAlreadyNeutralized;
    FString TextWrongPosition;
    FString ERAllObjectives;
    FString ER1Objective;
    FString ERAlarmsAndObjectives;
    FString ERAlarmsOnly;
    FString EROff;
    FString MineOff;
    FString SpyTrapOff;
    FString PresDetectOff;
    FString MissionFailed;
    FString MissionSuccessful;
    FString ServerQuit;
    FString ClientQuitByServer;
    FString TextNoStickyCamAvailable;
    FString TextCantSpawnStickyCam;
    FRotator MyDesiredRotation;
    FRotator LocalMyDesiredRotation;
    FRotator AttBestTargetRotation;
    FRotator FRTarget;
    FVector vCamLocWhenFallingDead;
    FVector OffSetWeaponGrab;
    FVector vWallNormal;
    FVector vNormalFence;
    FVector vLastTargetLoc;
    FVector TargetDistance;
    FVector vOldAccel;
    FVector vPendingAccel;
    USound *Snd_ZoomIn;
    USound *Snd_BinocularBreath;
    USound *Snd_BinocularStrongBreath;
    USound *Snd_BinocularInspire;
    USound *snd_HeartBeat;
    USound *SND_BriseNuque;
    USound *Snd_FlashBangSiffle;
    USound *Snd_TubSlide;
    USound *Snd_ZLine_Gliss;
    USound *VictoryMusic;
    USound *LooseMusic;
    USound *Snd_VoiceHacking;
    FLOAT fRespawnZLocation;
    FLOAT fMaxTimeMaintainingPawn;
    FLOAT TimeShockForGrab;
    FLOAT fGrabInvulneralbilityTimeAfterStickyShock;
    FLOAT fGrabDate;
    FLOAT fRespawnDate;
    FLOAT fLastTimePhysicsChecked;
    FLOAT fCrouchButtonTime;
    FLOAT fRollingButtonTime;
    FLOAT MirrorStateAcknowledgementTime;
    FLOAT MirrorStateLastTime;
    FLOAT BigServerMoveLastActionTime;
    FLOAT fZMaxFalling;
    FLOAT fLastMovementTime;
    FLOAT fPendingDeltaTime;
    FLOAT fTempsAvantClignote;
    FLOAT m_LastSpecialMoveTime;
    FLOAT m_LastRollingTime;
    FLOAT fTimeBetweenTwoRolls;
    FLOAT fTimeOfBlast;
    FLOAT fLastElbowAttackTime;
    FLOAT fTimeBetweenElbowAttack;
    FLOAT fWakeInvulnerabilityTime;
    FLOAT MinSpeedInCrouch;
    FLOAT MinSpeedStand;
    FLOAT DES_fJumelleSpeed_Def_Zoom1;
    FLOAT DES_fJumelleSpeed_Def_Zoom2;
    FLOAT DES_fJumelleSpeed_Def_Zoom3;
    FLOAT DES_fJumelleSpeed_Att_Zoom1;
    FLOAT DES_fJumelleSpeed_Att_Zoom2;
    FLOAT DES_fJumelleSpeed_Att_Zoom3;
    FLOAT DES_fSeuilFlashBang_Cos;
    FLOAT DES_fDureeFlashBang;
    FLOAT DES_fDureeFlashBangNight;
    FLOAT fGrabDistance;
    FLOAT fGrabHalfAngle;
    FLOAT fChargeDuration;
    FLOAT iChargeDamage;
    FLOAT fChargeTempsRotationPersonne;
    FLOAT fChargeTempsRotationEnnemi;
    FLOAT fChargeSeuilPad;
    FLOAT fGrabFromLedgeDist1;
    FLOAT fGrabFromLedgeDist2;
    FLOAT fGrabFromLedgeHalfAngle;
    FLOAT fElbowDamage;
    FLOAT LastUpdateButton;
    FLOAT aStrafeRoulade;
    FLOAT aForwardRoulade;
    FLOAT aTurnPrevious;
    FLOAT fHysteresisDiffSpeed;
    FLOAT DefenderFOV;
    FLOAT SpyFOV;
    FLOAT LastDesiredRotationUpdate;
    FLOAT fSnapAngleX;
    FLOAT fSnapAngleY;
    FLOAT fSnapCoef;
    FLOAT fPrevTurnValue;
    FLOAT fPrevLookUpValue;
    FLOAT fDefReticleYawSpringFactor;
    FLOAT fDefReticlePitchSpringFactor;
    FLOAT fMaxFastTurnBackSpeed;
    FLOAT fTimeToFullFastTurnBack;
    FLOAT fFastTurnBackSpringFactor;
    FLOAT fFastTurnBackDoubleTapSpeed;
    FLOAT fTempsPadMax;
    FLOAT fPadAcceleration;
    FLOAT fTurnValueTramePrecedente;
    FLOAT fLookUpValueTramePrecedente;
    FLOAT FRStepTime;
    FLOAT FRTimeElapsed;
    FLOAT DurationStatic;
    FLOAT DurationForSquinting;
    FLOAT BinocularSwitchTimer;
    FLOAT fBinocularVisionFOV;
    FLOAT fPreviousBinocularVisionFOV;
    FLOAT fBinocularZoomEffectTime;
    FLOAT fBinocularKickTime;
    FLOAT AudioZoomFactor;
    FLOAT BinocularTimeBetweenFire;
    FLOAT BinocularWaitFireTime;
    FLOAT BinocularTotalKickTime;
    FLOAT BinocularKickAmplitude;
    FLOAT BinocularKickFOVAmplitude;
    FLOAT BinocularWalkSpeed;
    FLOAT BinocularBreathAmplitudeZoom1;
    FLOAT BinocularBreathAmplitudeZoom2;
    FLOAT BinocularBreathAmplitudeZoom3;
    FLOAT BinocularBreathFactorUp;
    FLOAT BinocularBreathFactorRight;
    FLOAT BinocularBreath;
    FLOAT BinocularHoldBreathTime;
    FLOAT BinocularCannotBlockTime;
    FLOAT BinocularBreathLastTimeSeconds;
    FLOAT BlastDistMax;
    FLOAT BlastSpeedMax;
    FLOAT BlastSpeedMin;
    FLOAT fThrowForce;
    FLOAT MinimumThrowObjectDelay;
    FLOAT MaximumThrowObjectDelay;
    FLOAT TimerUSe;
    FLOAT fDistanceToRoll;
    FLOAT fDistanceForContextualJump;
    FLOAT TimeChoiceGadget;
    FLOAT TimeUsing;
    FLOAT LastMuteUpdate;
    FLOAT fSmoke_FallDate;
    FLOAT fSmoke_EndOfCoughDate;
    FLOAT fSmoke_NextMovementCoughDate;
    FLOAT fTimeWhenHit;
    FLOAT AdrenalineTime;
    FLOAT AdrenalineFactor;
    FLOAT TimeShock;
    FLOAT fLastTimeWakeUp;
    FLOAT TempsInvulSticky;
    FLOAT RealTimeInvulSticky;
    FLOAT TimeSkipTick;
    FLOAT fVibrationTempsLimite;
    FLOAT fGEZLocation;
    FLOAT fLastChargingTime;
    FLOAT fLastBerserkTime;
    FLOAT fSecondBetweenTwoBerserks;
    FLOAT fSecondBetweenChargeAndBerserk;
    FLOAT fSwitchROFPause;
    FLOAT fNbSecondsbetweenDropAttackBeforePawnDies;
    FLOAT fDateFireMode;
    FLOAT fLeftTimeForSecondPhysics;
    FLOAT fDateLaunchedLastQuickGadget;
    FLOAT lastCameraReplicationPositionTime;
    FLOAT fDistToTalkWhenOnGround;
    FLOAT fLyingOnGroundDuration;
    FLOAT fKOAfterBerserkOrCharge;
    FLOAT fKOAfterCounterGrab;
    FLOAT fLyingOnGroundTime;
    FLOAT fLastTimeMoved;
    FLOAT fTimeMissionMessage;
    FLOAT fMaxDistToShortLadder;
    FLOAT fRainFreezeFactor;
    FLOAT fLastTimeOnAMover;
    FLOAT fTimeOfLastLanding;
    FLOAT fTimeBetweenLandAndJump;
    INT iNbDropAttackBeforePawnDies;
    INT iGrabAreaShift;
    INT RespawnTimeCount;
    INT iElbow_TimeForKO;
    INT iElbow_NbHitsMaxPerTime;
    INT iSecondBetweenTwoChargesWithEnnemy;
    INT iSecondBetweenTwoChargesWithoutEnnemy;
    INT iOldMove;
    INT iRealMove;
    INT iHoistClimbType;
    INT NbBasicMineInMapIOwn;
    INT NbTrapMineInMapIOwn;
    INT FRStep;
    INT FRSide;
    INT BinocularNoiseDuration;
    INT iTimeToStopStickyShock;
    INT iTimeElecStickyShock;
    INT iTimeEndSlowDownShock;
    INT iMove;
    INT iVibrationPriorite;
    INT iDateCheckBinoculars;
    INT iGrabMyCounterGrabValue;
    INT iGrabMateCounterGrabValue;
    FLOAT fGrabMatchStartedTime;
    FLOAT fGrabCounterGrabMatchDuration;
    INT iHealShot;
    INT fTimeToStopJammer;
    INT fJammerDuration;
    BYTE bHoldBreath;
    BYTE bOldHoldBreath;
    BYTE bFireMode;
    BYTE bCrouch;
    BYTE bRoll;
    BYTE bUsing;
    BYTE bUseGadget;
    BYTE bOldUseGadget;
    BYTE bUnCrouchAndUnDraw;
    BYTE bUseBackToWall;
    BYTE bReload;
    BYTE bROF;
    BYTE bSpecialsChat;
    BYTE OldbSpecialsChat;
    BYTE bToggleUsing;
    BYTE oldbUsing;
    BYTE bToggleBTW;
    BYTE oldbUseBackToWall;
    BYTE bLogFiremode;
    BYTE NumberOfBigServerMoveToReSend;
    BYTE ePendingPhysics;
    BYTE PendingDiversInfo;
    BYTE Previous_BT_Up;
    BYTE Previous_BT_Down;
    BYTE bZoomIn;
    BYTE bZoomOut;
    BITFIELD bQuickTurn : 1;
    BITFIELD bAlreadyReceivedEventTopSynchro : 1;
    BITFIELD bCanListenSpyBulletedGuy : 1;
    BITFIELD bCanTalkToGuy : 1;
    BITFIELD bInstantRespawn : 1;
    BITFIELD bCrouchWithRoll : 1;
    BITFIELD bCanComputeRollButton : 1;
    BITFIELD bRollAction : 1;
    BITFIELD bWantsToMove : 1;
    BITFIELD bWaitingForReinit : 1;
    BITFIELD bGrabIsReleasing : 1;
    BITFIELD bCanCheckUsingButton : 1;
    BITFIELD bIsCharging : 1;
    BITFIELD bUse_OldTrame : 1;
    BITFIELD BT_UseJusteAppuye : 1;
    BITFIELD bFinDeChargeEnCours : 1;
    BITFIELD bCanStop : 1;
    BITFIELD bSnappedToTarget : 1;
    BITFIELD bAttTargetEnemy : 1;
    BITFIELD bNoReticule : 1;
    BITFIELD bLaserEtaitAllume : 1;
    BITFIELD AutoCenterView : 1;
    BITFIELD bCenteringView : 1;
    BITFIELD bElbowBackward : 1;
    BITFIELD bLaserPreviously : 1;
    BITFIELD bBinocularVision : 1;
    BITFIELD bChangeZoom : 1;
    BITFIELD bBinocularKick : 1;
    BITFIELD bJustWasHoldBreath : 1;
    BITFIELD BinocularBreathUp : 1;
    BITFIELD BinocularBreathRight : 1;
    BITFIELD bBinocularWaitForEndInspire : 1;
    BITFIELD bRemindDrawWeapon : 1;
    BITFIELD bBlockControlForJump : 1;
    BITFIELD bUsingNow : 1;
    BITFIELD bTeamVoiceChatState : 1;
    BITFIELD btoCought : 1;
    BITFIELD bTestBackFeetGrab : 1;
    BITFIELD bFindGE : 1;
    BITFIELD bVibrationActive : 1;
    BITFIELD bTransitionFinished : 1;
    BITFIELD bInvertVerticalAxis : 1;
    BITFIELD bForceFireMode : 1;
    BITFIELD bForceLaserFireMode : 1;
    BITFIELD bTestBoutonLache : 1;
    BITFIELD bForceExitFireMode : 1;
    BITFIELD bNewProfile : 1;
    BITFIELD bReadyToPlayAgain : 1;
    BITFIELD bViewingHelp : 1;
    BITFIELD bInSmoke : 1;
    BITFIELD bQuickGadgetQuery : 1;
    BITFIELD bWaistLedgeCanGoUnCrouch : 1;
    BITFIELD bTazered : 1;
    BITFIELD bJammered : 1;
    BITFIELD bPhysicsChangeWithinPhysics : 1;
    BITFIELD bEndOfFade : 1;
    BITFIELD bLineEffect : 1;
    BITFIELD bGameEnded : 1;
    BITFIELD bDebug_InfosSpec : 1;
    BITFIELD bInvertHorizontalAxisCamSpy : 1;
    BITFIELD bShootedPawn : 1;
    BITFIELD bLocalShootedPawn : 1;
    BITFIELD PlayerReady : 1;
    BITFIELD SlotsInitialized : 1;
    BITFIELD MuteInitialized : 1;
    BITFIELD bForceReplicationForSpecTarget : 1;
    BITFIELD AllPlayersAtStart : 1;
    BITFIELD bChangeROF : 1;
    BITFIELD bFirstPersonWithPawn : 1;
    BITFIELD bFastSpeed : 1;
    BITFIELD bEndGame : 1;
    BITFIELD bDedicatedServerinSpyingMode : 1;
    FLOAT fLastPressedUseButton;
    UClass *SpyGadgets[4];
    UClass *MercGadgets[4];
    UClass *SpyWeapon;
    UClass *MercWeapon;
};

// SBase.SObjective: 0x35c bytes
class ASObjective : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArray<ASObjectiveTrigger *> Triggers;
    TArray<AZoneInfo *> TriggersERVisibilityZones;
    ASObjective *ParentObjective;
    FString ObjectiveName;
    FString Description;
    FString DescriptionDEF;
    FLOAT MinTriggerTime;
    FLOAT Alpha;
    FLOAT LocalRemainingTimeSeconds;
    INT RandomTriggers;
    INT RespawnTime;
    INT ActivationTime;
    INT RemainingTime;
    BITFIELD bScore : 1;
    BITFIELD bUntriggerEvent : 1;
    BITFIELD bShowStatusOnHud : 1;
    BITFIELD ObjectiveTaken : 1;
    BITFIELD activated : 1;
    BITFIELD bDelayedActivation : 1;
    FLOAT iSimulatedObjectiveIsBeingTookUntil;
};

// SBase.SBasicGamePlayObject: 0x344 bytes
class ASBasicGamePlayObject : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    void eventAddOnHud();
    void eventRemoveFromHud();

    FName ChaffLockPreviousState;
    BYTE UsableBy;
    ASInteractObject *InteractionObj;
    UClass *InteractionClass;
    FString sDescriptionText;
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

// SBase.SGamePlayObject: 0x3c4 bytes
class ASGamePlayObject : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    ASPickupInteraction *PickupInteraction;
    UStaticMesh *TriggeredMesh;
    UStaticMesh *InitialStaticMesh;
    UMaterial *TriggeredSkin;
    UMaterial *InitialSkin;
    TArray<FSpawnInfo> SpawnableObjects;
    TArray<FDamagedMesh> DamagedMeshes;
    TArray<ASTriggerLight *> ObjectLights;
    BYTE DamageActorType;
    TArray<BYTE> TakeDamageTypes;
    TArray<AActor *> DestroyOnEventFrom;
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

// SBase.SOrientableObject: 0x3a8 bytes
class ASOrientableObject : public ASBasicGamePlayObject {
public:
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

// SBase.SStickyCam: 0x3c0 bytes
class ASStickyCam : public ASOrientableObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT fDateLastCheck;
    INT Smoke_NbDoses;
    FLOAT Smoke_RefillRate;
    FLOAT Smoke_ReusabilityPeriod;
    INT NextUseTime;
    USound *SpawnGasSound;
};

// SBase.SCamNetwork: 0x438 bytes
class ASCamNetwork : public ASStickyCam {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    DECLARE_NATIVE(execComputeEnergyLevel)
    DECLARE_NATIVE(execServerFire)

    ASCamNetwork *NextCam;
    ASCamNetwork *PrevCam;
    FString CamName;
    BITFIELD bFirstCam : 1;
    FString tCamAlreadyInUse;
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

// SBase.SInteractObject: 0x364 bytes
class ASInteractObject : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void eventSetFocus(UBOOL Activate);
    void eventChangePresenceDetected(UBOOL _b);
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);
    virtual void VirtualSlot79();

    FLOAT ItRadius;
    FLOAT ItHeight;
    INT iPriority;
    FString Description;
    FVector vRelativePositionForInteraction;
    FRotator rRotationForInteraction;
    BITFIELD bInUse : 1;
    BITFIELD bUsable : 1;
    BITFIELD bInteractInFront : 1;
    BITFIELD bInteractInFrontWithCollisions : 1;
    BYTE UsableBy;
    FLOAT MaxDistToInteract[10];
    BITFIELD bHasFocus : 1;
    BITFIELD bPresenceDetected : 1;
    INT iReusableTime;
    INT iLastUsedTime;
};

// SBase.SMateInteraction: 0x368 bytes
class ASMateInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL CanUse(ASPlayerController *TheController);

    ASBasePawn *Mate;
};

// SBase.SRemoveSpyBulletInteraction: 0x368 bytes
class ASRemoveSpyBulletInteraction : public ASMateInteraction {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL CanUse(ASPlayerController *TheController);
    void eventReplicateMate(ASBasePawn *NewMate);

};

// SBase.SPickupInteraction: 0x368 bytes
class ASPickupInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);
    BITFIELD bCanPickup : 1;
};

// SBase.SShareObjectInteraction: 0x380 bytes
class ASShareObjectInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL CanUse(ASPlayerController *TheController);

    FString tReceived;
    FString tGave;
    ASBasePawn *aActorToInteractWith;
};

// SBase.STriggerInteraction: 0x380 bytes
class ASTriggerInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);
    DECLARE_NATIVE(execHandleEventInfo)

    ASPlayerController *InstigatorTempo;
    BITFIELD bIsActive : 1;
    BITFIELD bHackable : 1;
    BITFIELD bMaintain : 1;
    ASInterrupteur *OwnerInterrupteur;
    FLOAT MinTriggerTime;
    FLOAT LocalRemainingTimeSeconds;
    FLOAT Alpha;
    INT RemainingTime;
};

// SBase.SObjectiveTrigger: 0x3e8 bytes
class ASObjectiveTrigger : public ASGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual void Desactivate();
    virtual INT GetProgress();  // name invented
    void eventTriggering(UBOOL Status);
    void eventGotoState_Inactive();

    FString TriggerName;
    ASObjective *Objective;
    APlayerController *ControllerWhoTakesIt;
    FLOAT TriggerTime;
    INT CaptureTime;
    INT takenTime;
    BITFIELD bUntriggerEvent : 1;
    BITFIELD bActive : 1;
    BITFIELD bTriggering : 1;
    BITFIELD bLocked : 1;
    BITFIELD complete : 1;
};

// SBase.SFlag: 0x430 bytes
class ASFlag : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    void eventLeaveCarrier();
    virtual void Desactivate();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);

    AActor *DropZone[5];
    INT ResetTime;
    ASFlagDropZone *DefDropZone;
    FVector InitialLocation;
    FRotator InitialRotation;
    APawn *FlagCarrier;
    ASBasicGamePlayObject *Server;
    INT i;
    INT finalDropZone;
    BITFIELD bShouldLock : 1;
    BITFIELD FlagTaken : 1;
    BITFIELD bResetZeroValues : 1;
};

// SBase.SFlagDropZone: 0x3ec bytes
class ASFlagDropZone : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    ASBasicGamePlayObject *Cover;
};

// SBase.SInterrupteur: 0x37c bytes
class ASInterrupteur : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);

    FRotator UseRelativeRotation;
    FVector UseRelativeLocation;
    USound *InteractionSound;
    FString sWarnHackingText;
    INT iHackingTime;
    BITFIELD bMaintainsSwitch : 1;
    BITFIELD bInitialyActive : 1;
    INT iReusableTime;
    BITFIELD bInitialSecondaryObjective : 1;
};

// Engine.Projectile: 0x324 bytes
class AProjectile : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Slot names invented from their arguments.
    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    virtual void Explode(const FVector &HitLocation, const FVector &HitNormal);

    FLOAT ProjectileSpeed;
    FLOAT MaxSpeed;
    FLOAT TossZ;
    FLOAT ExploWallOut;
    FLOAT Damage;
    FLOAT DamageRadius;
    FLOAT MomentumTransfer;
    USound *SpawnSound;
    USound *ImpactSound;
    BYTE MyDamageType;
    BITFIELD bSwitchToZeroCollision : 1;
};

// SBase.SProjGrenade: 0x354 bytes
class ASProjGrenade : public AProjectile {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void CallScriptFunc(UObject *Object, FName FunctionName, void *Parms);

    FLOAT WallReboundFactor;
    FLOAT ActorReboundFactor;
    FLOAT fVitesseRotationPitch;
    FLOAT fVitesseRotationYaw;
    USound *SoundLaunch;
    USound *SoundImpact;
    USound *SoundExplode;
    USound *SoundTouched;
    INT TempsExplosion;
    INT PercentDamageRefillable;
    UClass *LaunchEffect;
    BITFIELD QuickLaunch : 1;
    BITFIELD bAlreadyRebounded : 1;
};

// SBase.SProjSmoke: 0x368 bytes
class ASProjSmoke : public ASProjGrenade {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASSmokeLaunchEmitter *SmokeLaunchEmitter;
    ASSmokeEmitter *Smoke;
    INT DispersionRange;
    INT DispersionTime;
    BITFIELD Exploded : 1;
};

// SBase.SProjPhospho: 0x368 bytes
class ASProjPhospho : public ASProjGrenade {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);

    ASSmokeLaunchEmitter *SmokeLaunchEmitter;
    ASPhosphoEmitter *Smoke;
    INT DispersionRange;
    INT DispersionTime;
    BITFIELD Exploded : 1;
};

// Engine.Emitter: 0x364 bytes
class AEmitter : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArray<UParticleEmitter *> Emitters;
    BITFIELD AutoDestroy : 1;
    BITFIELD AutoReset : 1;
    FRangeVector GlobalOffsetRange;
    FRange TimeTillResetRange;
    INT Initialized;
    FBox BoundingBox;
    FVector GlobalOffset;
    FLOAT EmitterRadius;
    FLOAT EmitterHeight;
    FLOAT TimeTillReset;
    UParticleMaterial *ParticleMaterial;
    BITFIELD ActorForcesEnabled : 1;
    BITFIELD UseParticleProjectors : 1;
    BITFIELD DeleteParticleEmitters : 1;
    BITFIELD bNetworkTrigger : 1;
};

// SBase.SPhosphoEmitter: 0x37c bytes
class ASPhosphoEmitter : public AEmitter {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void AffectPawns();   // name invented

    FColor FootStepsColor;
    FLOAT RadiusEffect;
    FLOAT DecreaseFootDirtyness;
    INT SkinDuration;
    USound *SoundEffect;
    BITFIELD SoundOn : 1;
};

// SBase.SMagicEvent: 0x318 bytes
class ASMagicEvent : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    DECLARE_NATIVE(execNativeTrigger)
    void UpdateTimer(FLOAT DeltaTime);                                      // name invented
    void UpdateEventQueue();                                                // name invented
    void SendEvent(FSuperEvent &Item, AActor *Other, APawn *EventInstigator); // name invented

    TArray<FEventGroup> Groups;
    TArray<FWaitingEvent> EventQueue;
    AActor *StopActor;
    INT i;
};

// SBase.SZoneTips: 0x330 bytes
class ASZoneTips : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASPlayerController *TargetController;
    FString sMessage_ATT[2];
    FString sMessage_DEF[2];
    BITFIELD bShowOnlyWithIngameHelp : 1;
    BITFIELD bStayPermanently : 1;
};

// SBase.SInteractionManager: 0x340 bytes
class ASInteractionManager : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    DECLARE_NATIVE(execHasUsableInteractions)
    DECLARE_NATIVE(execSelectFirstViewAbleItem)
    DECLARE_NATIVE(execSelectNextItem)
    DECLARE_NATIVE(execSelectPreviousItem)
    DECLARE_NATIVE(execCalc)
    DECLARE_NATIVE(execAddObjectAtIndex)
    DECLARE_NATIVE(execAddInteractionObj)
    DECLARE_NATIVE(execRemoveObject)
    bool HasUsableInteractions();
    UBOOL SelectFirstViewAbleItem();
    UBOOL SelectNextItem();
    UBOOL SelectPreviousItem();
    void AddObjectAtIndex(ASInteractObject *Object, INT i);
    void AddInteractionObj(ASInteractObject *Object);
    void RemoveObject(ASInteractObject *Object);
    void MarkAimedMine();       // name invented
    void eventEv_AddObjetOnClient(ASInteractObject *Obj, INT i);

    ASInteractObject *Interactions[15];
    INT NbObjects;
    INT SelectedInteractions;
    INT SelectedSubInteractions;
};

// SBase.SProjChaffe: 0x36c bytes
class ASProjChaffe : public ASProjGrenade {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DECLARE_NATIVE(execNativeStateBrouillageTick)
    virtual void Explode(const FVector &HitLocation, const FVector &HitNormal);
    virtual void VirtualSlot80();
    virtual void Burst(const FVector &HitLocation);   // name invented
    void eventGotoBrouille();

    FLOAT TempsBrouillage;
    FLOAT TimeToDisipation;
    INT GadTorcheDisableTime;
    INT Range;
    ASSmokeLaunchEmitter *SmokeLaunchEmitter;
    BITFIELD Exploded : 1;
};

// SBase.SSprinkler: 0x35c bytes
class ASSprinkler : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    FLOAT WetVolumeZOffset;
    FLOAT WetVolumeHeight;
    FLOAT WetVolumeRadius;
    INT Duration;
    AEmitter *WaterEmitter;
    ASFlaque *Flaque;
};

// SBase.SComputerObjectiveTrigger: 0x41c bytes
class ASComputerObjectiveTrigger : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void Desactivate();
    virtual INT GetProgress();  // name invented

    FRotator UseRelativeRotation;
    FVector UseRelativeLocation;
    FLOAT DeltaCaptureTime;
    INT InteractionDistanceToCenter;
    INT DominationCaptureTime;
    UMaterial *SkinLocked;
    UMaterial *SkinTriggering;
    UMaterial *SkinHacked;
    BYTE SkinState;
    BYTE LocalSkinState;
};

// SBase.SMineProxInteraction: 0x364 bytes
class ASMineProxInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

// SBase.SMines: 0x36c bytes
class ASMines : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    AMover *MoverWhereIAm;
    INT TempsActivation;
    INT MyDamageRange;
    USound *SND_PoseMine;
    USound *SND_PrendMine;
    BITFIELD bExploding : 1;
    ASPlayerController *PcOwner;
    BYTE MyDamageType;
    FLOAT fSpawnedTime;
    BYTE iMineType;
};

// SBase.SPresDetector: 0x394 bytes
class ASPresDetector : public ASMines {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL DetectPawns();   // name invented

    USound *Snd_ScanPresDec;
    FLOAT fDetectionRadius;
    FLOAT fWarningDuration;
    FLOAT fDetectionTime;
    ASBasePawn *DetectedPawn[2];
    BITFIELD bChaffed : 1;
    BITFIELD bDetected : 1;
    FLOAT DetectionPeriod;
    FLOAT fLastScanTime;
    INT VitesseMin;
};

// Engine.Effects: 0x2f8 bytes
class AEffects : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

// SBase.SLaserBeam: 0x2fc bytes
class ASLaserBeam : public AEffects {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    USound *LaserSound;
};

// SBase.SHealMateInteraction: 0x374 bytes
class ASHealMateInteraction : public ASMateInteraction {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL CanUse(ASPlayerController *TheController);
    void eventReplicateMate(ASBasePawn *Mate);

    FVector m_NormalArmsZone;
};

// SBase.SBackPackInteraction: 0x36c bytes
class ASBackPackInteraction : public ASMateInteraction {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL CanUse(ASPlayerController *TheController);
    void eventReplicateMate(ASBasePawn *Mate);

    USound *sUseSound;
};

// SBase.SGadTorche: 0x374 bytes
class ASGadTorche : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT WantedNormalInfluence;
    BITFIELD bInUse : 1;
    USound *SndUse;
    FString TextTorcheOn;
    FString TextTorcheOff;
};

// SBase.SGadTorcheLaser: 0x3a0 bytes
class ASGadTorcheLaser : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void ReplaceLaserLocal();

    USound *SndUse;
    ASLaserBeam *LaserBeam;
    ASBasePawn *TargetPawn;
    ASCoronaLight *CoronaLight;
    FString TextLaserOn;
    FString TextLaserOff;
    FVector vOffsetCasque;
    FVector HitLocation;
    FLOAT TimeToMark;
    FLOAT TimeToName;
    INT TimeTarget;
    BITFIELD bInUse : 1;
    BITFIELD bClientOwner : 1;
};

// SBase.SChaffeEmitter: 0x364 bytes
class ASChaffeEmitter : public AEmitter {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

// SBase.SFlagDropZoneInteraction: 0x368 bytes
class ASFlagDropZoneInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL CanUse(ASPlayerController *TheController);

    AActor *MyOwner;
};

// The enumerated values the units below use, with the packages' names.
enum { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };
enum { TriggerToggle, TriggerControl, UnTriggerOnly };
enum { SPAWNOFFENSE, SPAWNDEFENSE };
enum { NM_Standalone, NM_DedicatedServer, NM_ListenServer, NM_Client };
enum { PHYS_None, PHYS_Walking, PHYS_Falling, PHYS_Rotating, PHYS_Projectile, PHYS_RootMotion,
       PHYS_Ledge = 9 };
enum { EVT_Trigger, EVT_Untrigger, EVT_TriggerUntrigger, EVT_UntriggerTrigger };

// Engine.Level; the ranges between the named members are not recovered here.
struct FCheckResult;
class ULevel : public UObject {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                    UBOOL bNoFail, UBOOL bUnk8);
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination, UBOOL bTest, UBOOL bNoCheck,
                       UBOOL bUnk5);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce);

    BYTE                      unk_28[0x4];
    TOwnedArray<AActor *>     Actors;
    BYTE                      unk_3c[0x5c - 0x3c];
    TOwnedArray<AActor *>     Pawns;            // name invented: it holds pawns only
    TArray<ASPlayerController *> PlayerControllers;   // name invented
    BYTE                      unk_78[0x190 - 0x78];
    DOUBLE                    TimeSeconds;
    BYTE                      unk_198[0x3a58 - 0x198];
    INT                       Ticked;           // name invented
};

// The result of a trace against the level.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UObject      *Primitive;
    FLOAT         Time;
    INT           Item;
    UObject      *Material;
    INT           PillTag;      // named from the event it is passed to
    BYTE          unk_34[0x4];

    FCheckResult() {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext);
};

// The class sizes the packages record.
typedef char SizeOfAActor[sizeof(AActor) == 0x2f8 ? 1 : -1];
typedef char SizeOfAPawn[sizeof(APawn) == 0x4b0 ? 1 : -1];
typedef char SizeOfASBasePawn[sizeof(ASBasePawn) == 0xb60 ? 1 : -1];
typedef char SizeOfASPawnAttaque[sizeof(ASPawnAttaque) == 0xba4 ? 1 : -1];
typedef char SizeOfASPAWNDEFENSE[sizeof(ASPAWNDEFENSE) == 0xb80 ? 1 : -1];
typedef char SizeOfAInventory[sizeof(AInventory) == 0x338 ? 1 : -1];
typedef char SizeOfASGadget[sizeof(ASGadget) == 0x350 ? 1 : -1];
typedef char SizeOfASGadMultiMinesLauncher[sizeof(ASGadMultiMinesLauncher) == 0x428 ? 1 : -1];
typedef char SizeOfASWeapon[sizeof(ASWeapon) == 0x37c ? 1 : -1];
typedef char SizeOfASWeaponAttaque[sizeof(ASWeaponAttaque) == 0x3b0 ? 1 : -1];
typedef char SizeOfASWeaponDefense[sizeof(ASWeaponDefense) == 0x438 ? 1 : -1];
typedef char SizeOfASWeaponDefense_Shotgun[sizeof(ASWeaponDefense_Shotgun) == 0x444 ? 1 : -1];
typedef char SizeOfASWeaponDefenseDummy[sizeof(ASWeaponDefenseDummy) == 0x318 ? 1 : -1];
typedef char SizeOfASWeaponDefenseDummy_Shotgun[sizeof(ASWeaponDefenseDummy_Shotgun) == 0x324 ? 1 : -1];
typedef char SizeOfAInfo[sizeof(AInfo) == 0x2f8 ? 1 : -1];
typedef char SizeOfAReplicationInfo[sizeof(AReplicationInfo) == 0x2f8 ? 1 : -1];
typedef char SizeOfAPlayerReplicationInfo[sizeof(APlayerReplicationInfo) == 0x450 ? 1 : -1];
typedef char SizeOfAZoneInfo[sizeof(AZoneInfo) == 0x340 ? 1 : -1];
typedef char SizeOfALevelInfo[sizeof(ALevelInfo) == 0x55c ? 1 : -1];
typedef char SizeOfAController[sizeof(AController) == 0x3c4 ? 1 : -1];
typedef char SizeOfAPlayerController[sizeof(APlayerController) == 0x604 ? 1 : -1];
typedef char SizeOfASPlayerController[sizeof(ASPlayerController) == 0xc70 ? 1 : -1];
typedef char SizeOfASObjective[sizeof(ASObjective) == 0x35c ? 1 : -1];
typedef char SizeOfASBasicGamePlayObject[sizeof(ASBasicGamePlayObject) == 0x344 ? 1 : -1];
typedef char SizeOfASGamePlayObject[sizeof(ASGamePlayObject) == 0x3c4 ? 1 : -1];
typedef char SizeOfASOrientableObject[sizeof(ASOrientableObject) == 0x3a8 ? 1 : -1];
typedef char SizeOfASStickyCam[sizeof(ASStickyCam) == 0x3c0 ? 1 : -1];
typedef char SizeOfASCamNetwork[sizeof(ASCamNetwork) == 0x438 ? 1 : -1];
typedef char SizeOfASInteractObject[sizeof(ASInteractObject) == 0x364 ? 1 : -1];
typedef char SizeOfASMateInteraction[sizeof(ASMateInteraction) == 0x368 ? 1 : -1];
typedef char SizeOfASRemoveSpyBulletInteraction[sizeof(ASRemoveSpyBulletInteraction) == 0x368 ? 1 : -1];
typedef char SizeOfASPickupInteraction[sizeof(ASPickupInteraction) == 0x368 ? 1 : -1];
typedef char SizeOfASShareObjectInteraction[sizeof(ASShareObjectInteraction) == 0x380 ? 1 : -1];
typedef char SizeOfASTriggerInteraction[sizeof(ASTriggerInteraction) == 0x380 ? 1 : -1];
typedef char SizeOfASObjectiveTrigger[sizeof(ASObjectiveTrigger) == 0x3e8 ? 1 : -1];
typedef char SizeOfASFlag[sizeof(ASFlag) == 0x430 ? 1 : -1];
typedef char SizeOfASFlagDropZone[sizeof(ASFlagDropZone) == 0x3ec ? 1 : -1];
typedef char SizeOfASInterrupteur[sizeof(ASInterrupteur) == 0x37c ? 1 : -1];
typedef char SizeOfAProjectile[sizeof(AProjectile) == 0x324 ? 1 : -1];
typedef char SizeOfASProjGrenade[sizeof(ASProjGrenade) == 0x354 ? 1 : -1];
typedef char SizeOfASProjSmoke[sizeof(ASProjSmoke) == 0x368 ? 1 : -1];
typedef char SizeOfASProjPhospho[sizeof(ASProjPhospho) == 0x368 ? 1 : -1];
typedef char SizeOfAEmitter[sizeof(AEmitter) == 0x364 ? 1 : -1];
typedef char SizeOfASPhosphoEmitter[sizeof(ASPhosphoEmitter) == 0x37c ? 1 : -1];
typedef char SizeOfASMagicEvent[sizeof(ASMagicEvent) == 0x318 ? 1 : -1];
typedef char SizeOfASZoneTips[sizeof(ASZoneTips) == 0x330 ? 1 : -1];
typedef char SizeOfASInteractionManager[sizeof(ASInteractionManager) == 0x340 ? 1 : -1];
typedef char SizeOfASProjChaffe[sizeof(ASProjChaffe) == 0x36c ? 1 : -1];
typedef char SizeOfASSprinkler[sizeof(ASSprinkler) == 0x35c ? 1 : -1];
typedef char SizeOfASComputerObjectiveTrigger[sizeof(ASComputerObjectiveTrigger) == 0x41c ? 1 : -1];
typedef char SizeOfASMineProxInteraction[sizeof(ASMineProxInteraction) == 0x364 ? 1 : -1];
typedef char SizeOfASMines[sizeof(ASMines) == 0x36c ? 1 : -1];
typedef char SizeOfASPresDetector[sizeof(ASPresDetector) == 0x394 ? 1 : -1];
typedef char SizeOfAEffects[sizeof(AEffects) == 0x2f8 ? 1 : -1];
typedef char SizeOfASLaserBeam[sizeof(ASLaserBeam) == 0x2fc ? 1 : -1];
typedef char SizeOfASHealMateInteraction[sizeof(ASHealMateInteraction) == 0x374 ? 1 : -1];
typedef char SizeOfASBackPackInteraction[sizeof(ASBackPackInteraction) == 0x36c ? 1 : -1];
typedef char SizeOfASGadTorche[sizeof(ASGadTorche) == 0x374 ? 1 : -1];
typedef char SizeOfASGadTorcheLaser[sizeof(ASGadTorcheLaser) == 0x3a0 ? 1 : -1];
typedef char SizeOfASChaffeEmitter[sizeof(ASChaffeEmitter) == 0x364 ? 1 : -1];
typedef char SizeOfASFlagDropZoneInteraction[sizeof(ASFlagDropZoneInteraction) == 0x368 ? 1 : -1];

class UViewport : public UObject {
public:
    static UClass PrivateStaticClass;
};

// Whether Object is of a class or of one made from it. A class's product of
// primes is divisible by the prime of each class it is made from.
inline UBOOL IsKindOf(UObject *Object, UClass *SomeBase)
{
    if (!SomeBase || Object->Class == SomeBase)
        return 1;
    return Object->Class->PrimeProduct % SomeBase->Prime == 0;
}

#endif // VERSUS_SBASE_DEFENSE_LAYOUT_H
