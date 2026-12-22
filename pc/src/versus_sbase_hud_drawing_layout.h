// versus_sbase_hud_drawing_layout.h -- the classes the drawing functions of SBase's head-up display
// and the natives of its interaction objects use
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end. A virtual function is named only where it is identified,
// otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it.
#ifndef VERSUS_SBASE_HUD_DRAWING_LAYOUT_H
#define VERSUS_SBASE_HUD_DRAWING_LAYOUT_H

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
#ifdef VECTOR_MINUS_OUT_OF_LINE   // units in which retail calls the operator
    FVector operator-(const FVector &V) const;
#else
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
#endif
    UBOOL operator==(const FVector &V) const { return X == V.X && Y == V.Y && Z == V.Z; }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FVector operator/(FLOAT Scale) const
    {
        FLOAT Inverse = 1.0f / Scale;
        return FVector(X * Inverse, Y * Inverse, Z * Inverse);
    }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FLOAT Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FLOAT Size2D() const { return (FLOAT)sqrt(X * X + Y * Y); }
    UBOOL IsZero() const;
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
    FVector Vector();
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const throw();     // assembly in retail
    FVector TransformFVector(const FVector &V) const;
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : B(InB), G(InG), R(InR), A(InA) {}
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
__declspec(dllimport) extern const FVector GMath_Zero;   // the zero vector
__declspec(dllimport) extern const FVector GMath_UnitZ;  // the vector (0, 0, 1)

#ifndef VERSUS_ROTATOR_VECTOR_CALLED      // units in which retail calls the function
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
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT Count, INT ElementSize);
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

// A dynamic array of T.
template<class T> class TArray : public FArray {
public:
    TArray() {}
    TArray(const TArray &Other);
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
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
    void Remove(INT Index, INT Count = 1)
    {
        for (INT n = Index; n < Index + Count; n++)
            (&(*this)(n))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    UBOOL FindItem(const T &Item, INT &Index) const
    {
        for (Index = 0; Index < ArrayNum; Index++)
            if (((T *)Data)[Index] == Item)
                return 1;
        return 0;
    }
    INT FindItemIndex(const T &Item) const
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if (((T *)Data)[Index] == Item)
                return Index;
        return -1;
    }
};

// An array that knows the object it belongs to.
template<class T> class TTransArray : public TArray<T> {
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
    FString Right(INT Count) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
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
    UBOOL IsAInline(UClass *SomeBase) const;        // IsA in line
    UBOOL IsKindOfClass(UClass *SomeBase) const;    // name invented; the call at 0x92b40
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

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE_OPTX(Var, Def) BYTE Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME(Var) FName Var = NAME_None; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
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
// Engine.Mesh; none of its members is used here.
class UMesh : public UObject {
};

class AActor : public UObject {
public:
    void UnkFunc_109b04d0(INT First, INT Last, FLOAT Step);     // fades channels out
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    ULevel *GetLevel() const { return XLevel; }
    FRotator GetViewRotation();
    void SetDrawScale3D(FVector NewScale3D);
    void SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight);
    void SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers);
    void SetDrawType(BYTE NewDrawType);
    void SetStaticMesh(UStaticMesh *NewStaticMesh);
    void UnkFunc_10990de0();    // drops what the renderer keeps of the actor's mesh
    void eventNotifyNoise(FLOAT Loudness);
    void eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator);
    void eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator);
    void eventTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation, FVector Momentum,
                         BYTE DamageType, INT PillTag);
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
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void SetPhysics(BYTE NewPhysics, AActor *NewFloor, const FVector &NewFloorNormal);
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
    class ASGadget *FindGadgetOfClass(UClass *GadgetClass);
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
    virtual void UpdateMovementAnimation(FLOAT DeltaTime);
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

// Engine.Inventory: 0x338 bytes
class AInventory : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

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
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    DECLARE_NATIVE(execCanUse)
    DECLARE_NATIVE(execSelectNext)
    DECLARE_NATIVE(execSelectNextPadUp)
    DECLARE_NATIVE(execDecCharge)
    DECLARE_NATIVE(execAddCharge)
    void eventServerDecCharge(BYTE NbCharge);
    void eventServerAddCharge(BYTE NbCharge);

    ASGadget *MyGadget;
    FLOAT RefireRate;
    FLOAT LastUsed;
    BITFIELD bActivatable : 1;
    BITFIELD UseThrowForce : 1;
    BITFIELD IsAPadUpGadget : 1;
    USound *SND_EmptyCharge;
    UTexture *Texture_Glow;
};

// SBase.SGadBomb: 0x358 bytes
class ASGadBomb : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DECLARE_NATIVE(execCanUse)

    ASBombTargetObjectiveTrigger *BombTrigger;
    INT WhyCantUse;
};

// SBase.SGadTorcheLaser: 0x3a0 bytes
class ASGadTorcheLaser : public ASGadget {
public:
    DECLARE_NATIVE(execNativeReplaceLaserLocal)
    DECLARE_NATIVE(execNativeReplaceLaserDistant)
    DECLARE_NATIVE(execNativeTickTorcheLaser)
    void ReplaceLaserLocal();
    void UpdateLaserSound(FLOAT Scale); // name invented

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

// SBase.SGadMultiMinesLauncher: 0x428 bytes
class ASGadMultiMinesLauncher : public ASGadget {
public:
    DECLARE_NATIVE(execUseMine)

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

// Engine.Light: 0x30c bytes
class ALight : public AActor {
public:
    FLOAT MinCoronaSize;
    FLOAT MaxCoronaSize;
    FLOAT CoronaRotation;
    FLOAT CoronaRotationOffset;
    BITFIELD UseOwnFinalBlend : 1;
};

// SBase.SCoronaLight: 0x30c bytes
class ASCoronaLight : public ALight {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};

// Engine.Effects: 0x2f8 bytes
class AEffects : public AActor {
public:
};

// SBase.SLaserBeam: 0x2fc bytes
class ASLaserBeam : public AEffects {
public:
    USound *LaserSound;
};

// Engine.Info: 0x2f8 bytes
class AInfo : public AActor {
public:
};

// Engine.ReplicationInfo: 0x2f8 bytes
class AReplicationInfo : public AInfo {
public:
};

// Engine.GameReplicationInfo: 0x3c0 bytes
class AGameReplicationInfo : public AReplicationInfo {
public:
    FString GameName;
    FString m_ActualMapName;
    BITFIELD bTeamGame : 1;
    BITFIELD bStopCountDown : 1;
    BITFIELD bMatchHasBegun : 1;
    BITFIELD bMatchLaunching : 1;
    BITFIELD bMatchLaunchingNow : 1;
    BITFIELD bTeamSymbolsUpdated : 1;
    BITFIELD ServerOnly : 1;
    BITFIELD Revenge : 1;
    BITFIELD GameWithRanking : 1;
    BITFIELD allowVoiceChat : 1;
    BITFIELD allowVoiceChatInLobby : 1;
    BITFIELD bAlternateMode : 1;
    BITFIELD bTutorMode : 1;
    BITFIELD bRandomMap : 1;
    INT RemainingTime;
    INT ElapsedTime;
    INT RemainingMinute;
    FLOAT SecondCount;
    INT TimeLimit;
    INT TotalTeamLives[2];
    INT TimesRespawn;
    INT TeamLivesATT;
    INT TeamLivesDEF;
    INT NumObjectives;
    INT NumDogTagsTaken;
    INT NbPublicSlots;
    INT iGamesInARow;
    INT iScoresInARow[2];
    INT NumDisks;
    INT NumDisksToWin;
    INT NumDisksMax;
    INT sessionId;
    INT GamesInARow;
    INT LastTimeObjectif;
    BYTE voiceChatQuality;
    ATeamInfo *Teams[2];
    FString ServerName;
    FString ShortName;
    FString AdminName;
    FString AdminEmail;
    INT ServerRegion;
    TArray<APlayerReplicationInfo *> PRIArray;
    BITFIELD bAvlb_SPY_ThermalVision : 1;
    BITFIELD bAvlb_SPY_NightVision : 1;
    BITFIELD bAvlb_SPY_Grab : 1;
    BITFIELD bAvlb_SPY_Elbow : 1;
    BITFIELD bAvlb_SPY_LeathalDropTech : 1;
    BITFIELD bAvlb_MERC_Elbow : 1;
    BITFIELD bAvlb_MERC_LeathalDropTech : 1;
    BITFIELD bAvlb_MERC_EMFVision : 1;
    BITFIELD bAvlb_MERC_MotiontrackingVision : 1;
    BITFIELD bAvlb_MERC_Torche : 1;
    BITFIELD bAvlb_MERC_Laser : 1;
    BITFIELD bAvlb_MERC_Berserk : 1;
    BITFIELD bAvlb_MERC_Charge : 1;
    BYTE WinningTeam;
    BYTE WinningReason;
    BYTE GameMode;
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
    virtual void PlayerCalcView(AActor *&ViewActor, FVector &CameraLocation,
                                FRotator &CameraRotation, UBOOL bUnused);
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

// SBase.SPlayerController: 0xc70 bytes
class ASPlayerController : public APlayerController {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void eventClientShake(INT Strength, INT Speed, INT FadeOut, UBOOL bTilt, UBOOL bShake,
                          UBOOL bRumble);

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

// SBase.SPlayerCam: 0x18f0 bytes
class ASPlayerCam : public AActor {
public:
    DECLARE_NATIVE(execUpdateView)
    DECLARE_NATIVE(execSGetCamModeStringFromEnum)
    DECLARE_NATIVE(execInitCameraSettings)
    UBOOL LoadCameraParameters(INT Mode);
    FString GetCamModeStringFromEnum(INT Mode);
    void UpdateView(FRotator Rot);
    void __stdcall UpdateCamera();
    INT SmoothAngle(INT Current, INT Target, FLOAT Speed, FLOAT DeltaTime);
    void GetControllerView(FVector &OutLocation, FRotator &OutRotation);
    void GetDebugView(UBOOL bUnused, FVector &OutLocation, FRotator &OutRotation, UBOOL bUpdate);
    void GetView(FVector &OutLocation, FRotator &OutRotation);
    FVector TraceFromTarget(const FVector &Start, const FVector &End, const FVector &Extent,
                            DWORD TraceFlags);

    ECamParam m_camParam[35];
    BYTE m_camMode;
    BYTE m_volSize;
    ASPlayerController *m_EPC;
    ASBasePawn *m_sam;
    FLOAT m_prevTargetZ;
    FLOAT m_prevDistance;
    FLOAT m_prevIdealDistance;
    BITFIELD m_rotatedSam : 1;
    BITFIELD m_fixedTarget : 1;
    FLOAT m_fixedTargetSpeed;
    FVector m_fixedTargetPos;
    FVector m_prevStartPos;
    FVector m_prevOffset;
    FLOAT m_prevCloseupAdjust;
    FLOAT m_dampedTurn;
    FLOAT m_dampedLookUp;
    INT m_hitRoll;
    INT m_hitFadeOut;
    INT m_tiltPitch;
    INT m_tiltTargetPitch;
    INT m_tiltSpeed;
    INT m_tiltFadeOut;
    INT m_shakeRoll;
    INT m_shakeTargetRoll;
    INT m_shakeSpeed;
    INT m_shakeFadeOut;
    BITFIELD m_SmoothDisplacement : 1;
    FLOAT m_Smoothvalue;
    BITFIELD m_SmoothIsAlwaysActive : 1;
    FName m_parentBone;
    BITFIELD m_bAttachToBone : 1;
    FVector m_vRelativeLocation;
    FRotator m_PrevRotation;
    FVector m_PrevPosition;
    FLOAT fPitchCorrectionSpeed;
    FLOAT m_yawSpeed;
    FLOAT m_pitchSpeed;
    INT m_minPitch;
    INT m_maxPitch;
    FLOAT m_pitchCurveBias;
    FLOAT m_constraintSpeed;
    FRotator m_resettingRotation;
    FLOAT m_resetPitchSpeed;
    FLOAT m_resetYawSpeed;
    BITFIELD m_resetEnable : 1;
    FLOAT m_absoluteMinDist;
    FLOAT m_targetZMaxDist;
    FLOAT m_collisionRadius;
    FLOAT m_collisionHeight;
    FLOAT m_NPCDistance;
    FLOAT m_minCleanDist;
    FLOAT m_closeupDist;
    FLOAT m_closeupHeight;
    FLOAT m_closeupDamping;
    INT DebugCamMode;
    FVector vFixedPos;
    FVector vDebugCamPos;
    FRotator rDebugCamRot;
};

// SBase.SObjective: 0x35c bytes
class ASObjective : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual void Desactivate();
    DECLARE_NATIVE(execNotifyTriggering)
    void Reset();
    void ScheduleReset(INT Time);
    void eventEv_AddRemoveObjectiveOnClientHud(UBOOL bAdd);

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

    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);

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
    void eventWaitReset();
    void eventStoppedMoving();
    void eventSpawnDamageEmitter(INT i);
    void eventKillDamageEmitter(INT i);
    DECLARE_NATIVE(execProcessDamage)
    DECLARE_NATIVE(execNativeHitWall)
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    void ProcessDamage(INT Damage);
    void CallScriptFunc(UObject *Object, FName FunctionName, void *Parms);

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

// SBase.SInteractObject: 0x364 bytes
class ASInteractObject : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);
    virtual void VirtualSlot79();
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    DECLARE_NATIVE(execDoTouch)
    DECLARE_NATIVE(execTriggerEventServer)
    DECLARE_NATIVE(execUnTriggerEventServer)
    DECLARE_NATIVE(execSetPriority)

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
    void eventDoReset();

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

// SBase.SBombTargetObjectiveTrigger: 0x3f4 bytes
class ASBombTargetObjectiveTrigger : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual void Desactivate();
    virtual INT GetProgress();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    UMaterial *AbsentSkin;
    INT i;
    BITFIELD bSkinState : 1;
    BITFIELD bLocalSkinState : 1;
};

// SBase.SComputerInteraction: 0x374 bytes
class ASComputerInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);

    ASObjectiveTrigger *ObjectiveTrigger;
    FString AccessDenied;
};

// SBase.SBombTargetInteraction: 0x374 bytes
class ASBombTargetInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    FString DescriptionRemove;
    BITFIELD bRemove : 1;
};

// SBase.SWeapon: 0x37c bytes
class ASWeapon : public AInventory {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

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

// SBase.SGoggleBeam: 0x308 bytes
class ASGoggleBeam : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

    INT CurrentMode;
    FRotator offset;
};

// SBase.SPAWNDEFENSE: 0xb80 bytes
class ASPAWNDEFENSE : public ASBasePawn {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bDebug : 1;
    ASWeaponDefenseDummy *WeaponDummy;
    BITFIELD bLaserOn : 1;
    FLOAT CrouchingBob;
    FLOAT WalkingBob;
    ASGadTorche *Torche;
    ASGadTorcheLaser *TorcheLaser;
    FLOAT BaseCrouchEyeHeight;
};

// SBase.SOrientableObject: 0x3a8 bytes
class ASOrientableObject : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);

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

// SBase.SWeaponDefenseDummy: 0x318 bytes
class ASWeaponDefenseDummy : public AActor {
public:
    INT MuzzleCount;
    INT MyMuzzleCount;
    FVector MuzzleLoc;
    UClass *MuzzleClass;
    FName MuzzleBone;
    INT iState;
};

// The enumerated values the units below use, with the packages' names.
enum { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };
enum { PHYS_Walking = 1 };
enum { SA_ROLLING = 130, SA_ROLL_LAND = 132 };

class USPersistentData : public UObject {
public:
    UBOOL eventCurLevelIsTutorial(INT &NumTut, INT &NumTeam);
};

// The object the game keeps its long-lived objects in. Name invented.
struct FGlobalContext {
    BYTE              unk_0[0x184];
    USPersistentData *PersistentData;
};
extern FGlobalContext *GGlobalContext;

// The class sizes the packages record.
typedef char SizeOfAActor[sizeof(AActor) == 0x2f8 ? 1 : -1];
typedef char SizeOfAPawn[sizeof(APawn) == 0x4b0 ? 1 : -1];
typedef char SizeOfASBasePawn[sizeof(ASBasePawn) == 0xb60 ? 1 : -1];
typedef char SizeOfAInventory[sizeof(AInventory) == 0x338 ? 1 : -1];
typedef char SizeOfASGadget[sizeof(ASGadget) == 0x350 ? 1 : -1];
typedef char SizeOfASGadBomb[sizeof(ASGadBomb) == 0x358 ? 1 : -1];
typedef char SizeOfASGadTorcheLaser[sizeof(ASGadTorcheLaser) == 0x3a0 ? 1 : -1];
typedef char SizeOfASGadMultiMinesLauncher[sizeof(ASGadMultiMinesLauncher) == 0x428 ? 1 : -1];
typedef char SizeOfALight[sizeof(ALight) == 0x30c ? 1 : -1];
typedef char SizeOfASCoronaLight[sizeof(ASCoronaLight) == 0x30c ? 1 : -1];
typedef char SizeOfAEffects[sizeof(AEffects) == 0x2f8 ? 1 : -1];
typedef char SizeOfASLaserBeam[sizeof(ASLaserBeam) == 0x2fc ? 1 : -1];
typedef char SizeOfAInfo[sizeof(AInfo) == 0x2f8 ? 1 : -1];
typedef char SizeOfAReplicationInfo[sizeof(AReplicationInfo) == 0x2f8 ? 1 : -1];
typedef char SizeOfAGameReplicationInfo[sizeof(AGameReplicationInfo) == 0x3c0 ? 1 : -1];
typedef char SizeOfAZoneInfo[sizeof(AZoneInfo) == 0x340 ? 1 : -1];
typedef char SizeOfALevelInfo[sizeof(ALevelInfo) == 0x55c ? 1 : -1];
typedef char SizeOfAController[sizeof(AController) == 0x3c4 ? 1 : -1];
typedef char SizeOfAPlayerController[sizeof(APlayerController) == 0x604 ? 1 : -1];
typedef char SizeOfASPlayerController[sizeof(ASPlayerController) == 0xc70 ? 1 : -1];
typedef char SizeOfASPlayerCam[sizeof(ASPlayerCam) == 0x18f0 ? 1 : -1];
typedef char SizeOfASObjective[sizeof(ASObjective) == 0x35c ? 1 : -1];
typedef char SizeOfASBasicGamePlayObject[sizeof(ASBasicGamePlayObject) == 0x344 ? 1 : -1];
typedef char SizeOfASGamePlayObject[sizeof(ASGamePlayObject) == 0x3c4 ? 1 : -1];
typedef char SizeOfASInteractObject[sizeof(ASInteractObject) == 0x364 ? 1 : -1];
typedef char SizeOfASObjectiveTrigger[sizeof(ASObjectiveTrigger) == 0x3e8 ? 1 : -1];
typedef char SizeOfASBombTargetObjectiveTrigger[sizeof(ASBombTargetObjectiveTrigger) == 0x3f4 ? 1 : -1];
typedef char SizeOfASComputerInteraction[sizeof(ASComputerInteraction) == 0x374 ? 1 : -1];
typedef char SizeOfASBombTargetInteraction[sizeof(ASBombTargetInteraction) == 0x374 ? 1 : -1];
typedef char SizeOfASWeapon[sizeof(ASWeapon) == 0x37c ? 1 : -1];
typedef char SizeOfASGoggleBeam[sizeof(ASGoggleBeam) == 0x308 ? 1 : -1];
typedef char SizeOfASPAWNDEFENSE[sizeof(ASPAWNDEFENSE) == 0xb80 ? 1 : -1];
typedef char SizeOfASOrientableObject[sizeof(ASOrientableObject) == 0x3a8 ? 1 : -1];
typedef char SizeOfASStickyCam[sizeof(ASStickyCam) == 0x3c0 ? 1 : -1];
typedef char SizeOfASCamNetwork[sizeof(ASCamNetwork) == 0x438 ? 1 : -1];
typedef char SizeOfASWeaponDefenseDummy[sizeof(ASWeaponDefenseDummy) == 0x318 ? 1 : -1];


class AActor;
class AMover;
class APlayerController;
class ASInteractObject;
class ASObjective;
class ASPlayerController;
class ASWeaponAttaque;
class UMaterial;
class USound;
class UTexture;

struct FLockedObject {
    AActor *Actor;
    FVector ScreenPosition1;
    FVector ScreenPosition2;
    FLOAT StartTime;
    FLOAT EndTime;
    BITFIELD bRemove : 1;
    BITFIELD ItsMyFriend : 1;
};

// SBase.SPawnAttaque: 0xba4 bytes
class ASPawnAttaque : public ASBasePawn {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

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

// SBase.SMission: 0x388 bytes
class ASMission : public ASObjective {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void Desactivate();
    DECLARE_NATIVE(execNotifyChildTaken)
    DECLARE_NATIVE(execActivateDisks)
    void eventNotifyTaken(AController *Scorer, ASObjectiveTrigger *Trigger);
    void eventDoBroadcastLocalizedMessage(INT i);
    void eventUpdateObjectivesLeft();

    TArray<ASObjective *> Objectives;
    FName AtResetEvent;
    BITFIELD bChained : 1;
    INT MinimumObjectives;
    INT RandomObjectives;
    BYTE GameMode;
    INT CurrentObjectiveIndex;
    INT ObjectivesLeft;
    INT TotalObjectivesLeft;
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

// SBase.SMineProx: 0x3b8 bytes
class ASMineProx : public ASMines {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DECLARE_NATIVE(execExplosion)
    void CheckMovingSpies();                    // name invented
    void Explosion();
    void CallScriptFunc(UObject *Object, FName FunctionName, void *Parms);

    FVector refloc;
    UClass *ExplosionEffect;
    UMaterial *LightOn;
    UMaterial *LightOff;
    UMaterial *CurrentSkin;
    USound *BipSound;
    USound *ExplodeSound;
    USound *BipBeforeExplode;
    FLOAT fDistForBlast;
    FLOAT TempsAvantExplosion;
    FLOAT fTRef;
    INT MyDamage;
    INT MyRange;
    INT ShakeRange;
    INT VitesseMin;
    INT PercentDamageRefillable;
    BITFIELD Explode : 1;
    BITFIELD Exploded : 1;
};

// SBase.SInteractionManager: 0x340 bytes
class ASInteractionManager : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DECLARE_NATIVE(execRemoveInteractionObj)
    void RemoveObject(ASInteractObject *Object);
    void AddInteractionObj(ASInteractObject *Object);
    void eventEv_RemoveInteractionObjOnClient(ASInteractObject *Object);

    ASInteractObject *Interactions[15];
    INT NbObjects;
    INT SelectedInteractions;
    INT SelectedSubInteractions;
};

// Engine.MotionTrackingVision: 0x328 bytes
class AMotionTrackingVision : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArray<FLockedObject> LockedObjects;
    APlayerController *PlayerOwner;
    FString TextHold;
    UTexture *TexLaserSentry;
    UTexture *cadre;
    UTexture *balayage;
    FLOAT FocusTime;
    FLOAT OutTime;
};

// SBase.SMotionTrackingVision: 0x348 bytes
class ASMotionTrackingVision : public AMotionTrackingVision {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    DECLARE_NATIVE(execGetActors)

    USound *detectsound;
    FLOAT MaxWidth;
    FLOAT MaxHeight;
    FLOAT MinWidth;
    FLOAT MinHeight;
    FLOAT MinDetectedVelocity;
    FLOAT KeepLockTime;
    INT MaxDetectedDistance;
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
    UBOOL         bNonBlocking;
    BYTE          unk_34[0x4];

    FCheckResult() {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext);
};

class UEngine;

// Finds the actors near a place; an octree in this game.
class FCollisionHash {
public:
    void AddActor(AActor *Actor);
    void __stdcall RemoveActor(AActor *Actor);
};

class ULevel : public UObject {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                    UBOOL bNoFail, UBOOL bUnk8);
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce);

    BYTE             unk_28[0x4];
    TTransArray<AActor *> Actors;
    BYTE             unk_3c[0x5c - 0x3c];
    TArray<AActor *> DynamicActors;     // name invented
    BYTE             unk_68[0xf0 - 0x68];
    UEngine         *Engine;
    BYTE             unk_f4[0x13c - 0xf4];
    UModel          *Model;
    BYTE             unk_140[0x190 - 0x140];
    DOUBLE           TimeSeconds;
    BYTE             unk_198[0x3a48 - 0x198];
    FCollisionHash  *Hash;
};

class AActor;
class AMotionTrackingVision;
class AMover;
class APlayerController;
class APlayerReplicationInfo;
class ASAlarm;
class ASBasePawn;
class ASBasicGamePlayObject;
class ASExtincteurEmitter;
class ASFragLaunchEmitter;
class ASLaserBeam_MineLaser;
class ASObjectiveTrigger;
class AScoreBoard;
class UClass;
class UFont;
class UMaterial;
class USound;
class UTexRotator;
class UTexScaler;
class UTexture;

// SBase.SLaserBeam_MineLaser: 0x308 bytes
class ASLaserBeam_MineLaser : public ASLaserBeam {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UTexScaler *LaserScaler;
    FLOAT fTailleFaisceau;
    FLOAT fTailleFaisceauPrev;
};

// Engine.Projectile: 0x324 bytes
class AProjectile : public AActor {
public:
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

    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    virtual void HitWall(const FVector &HitNormal, AActor *Wall);
    DECLARE_NATIVE(execHitWall)
    DECLARE_NATIVE(execLaunch)
    void CallScriptFunc(UObject *Object, FName FunctionName, void *Parms);  // as in other classes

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

// Engine.Primitive; only the slot the units call is named.
class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual UBOOL LineCheck(FCheckResult &Hit, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);
    virtual void VirtualSlot24();
    virtual FPlane GetRenderBoundingSphere(const AActor *Owner);
};

// The sound device; only the slot the units call is named.
class UAudioSubsystem : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                            FLOAT Volume, FLOAT Radius, FLOAT Pitch, UBOOL unk_7, UBOOL unk_8,
                            UBOOL unk_9, INT unk_10);   // name invented
    virtual void StopSound(AActor *Actor, USound *Sound);   // name invented
};

// Engine.Engine
class UEngine : public UObject {
public:
    BYTE             unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

struct FStackedMessage {
    FString Message;
    FLOAT StartedTime;
    INT StayInStackTime;
    BYTE prio;
};

struct FObjectiveAndTriggerERState {
    AActor *objactor;
    FLOAT referencetime;
    BYTE objvisibility;
    BYTE objtargetvisibility;
    INT iconx;
    INT icony;
};

struct FMoverLockInfo {
    AMover *MoverToLock;
    BYTE ActionBeforeLock;
};

struct FEcho {
    BYTE iType;
    FVector vLocation;
    FLOAT fDistance;
    FLOAT fDetectedTime;
    FLOAT fDrawDuration;
};

struct FConsoleMessage {
    FString Text;
    FColor TextColor;
    FLOAT MessageLife;
    APlayerReplicationInfo *PRI;
    FName MsgType;
};

// SBase.SExtincteur: 0x304 bytes
class ASExtincteur : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASExtincteurEmitter *Emitter;
    USound *sndImpact;
    BITFIELD used : 1;
};

// SBase.SProjFrag: 0x36c bytes
class ASProjFrag : public ASProjGrenade {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT fDistForBlast;
    INT Damage;
    INT Range;
    INT ShakeRange;
    ASFragLaunchEmitter *FragLaunchEmitter;
    BITFIELD bExploding : 1;
};

// SBase.SMineLaser: 0x3e8 bytes
class ASMineLaser : public ASMines {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DECLARE_NATIVE(execSpawnLaser)
    DECLARE_NATIVE(execCheckPresence)
    DECLARE_NATIVE(execExplosion)
    void FindLaserEnd();                        // name invented
    void Explosion();
    void eventDetectedPawnInLaser();
    void CallScriptFunc(UObject *Object, FName FunctionName, void *Parms);

    UClass *ExplosionEffect;
    FVector vMurTouche;
    FVector vAxeX;
    FVector vAxeY;
    FVector vAxeZ;
    FVector refloc;
    ASLaserBeam_MineLaser *pLaser;
    USound *SND_Active;
    USound *SND_Desactive;
    USound *SND_BipExplo_Att;
    USound *SND_BipExplo_Def;
    USound *SND_Explo;
    FLOAT fDistanceMax;
    FLOAT TempsAvantExplosion;
    FLOAT fDistForBlast;
    FLOAT fTailleFaisceau;
    FLOAT fLastUpadtedLaser;
    INT MyDamage;
    INT PercentDamageRefillable;
    BITFIELD bMineDefenseur : 1;
    INT ShakeRange;
};

// SBase.SAlarm: 0x360 bytes
class ASAlarm : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    void eventAlarmStateChange();

    TArray<FName> Events;
    TArray<ASObjectiveTrigger *> ObjectiveTriggersToLock;
    TArray<FMoverLockInfo> MoversToLock;
    FString AlarmName;
    FString AlarmDescription;
    FString AlarmDescriptionSpy;
    ASBasicGamePlayObject *TriggerActor;
    INT StartTime;
    INT lastCurrentTime;
    FLOAT lastAlphaTime;
    INT Duration;
    INT i;
    BYTE MessagePriority;
    BITFIELD bAlarmOn : 1;
    BITFIELD bLocalAlarmOn : 1;
};

// Engine.HUD: 0x49c bytes
class AHUD : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UTexture *SlowConnection;
    FConsoleMessage TextMessages[8];
    INT ConsoleMessageCount;
    APlayerController *PlayerOwner;
    AScoreBoard *ScoreBoard;
    AMotionTrackingVision *MyTrackingVision;
    UFont *TimerFont;
    UFont *MessageFont;
    FColor ConsoleColor;
    UTexture *Tex_BinocularA_Arrow;
    UTexture *Tex_BinocularA_All;
    UTexture *Tex_HudA_All;
    UTexture *Tex_HudD_All;
    UTexture *Tex_ER;
    FString StrDistanceUnit;
    FLOAT TimetobeginPerturb;
    FLOAT TimeToShutGadget;
    FLOAT TimeToUnShutGadget;
    FLOAT TimeToShutLife;
    FLOAT TimeToUnShutLife;
    FLOAT LeftArrowTime;
    FLOAT RightArrowTime;
    FLOAT TopArrowTime;
    FLOAT BottomArrowTime;
    FLOAT ForwardArrowTime;
    FLOAT BackwardArrowTime;
    FLOAT LeftArrowInt;
    FLOAT RightArrowInt;
    FLOAT TopArrowInt;
    FLOAT BottomArrowInt;
    FLOAT ForwardArrowInt;
    FLOAT BackwardArrowInt;
    FLOAT BallisticValue;
    FLOAT ReticuleFlashAlpha;
    FLOAT PawnPreviousHealth;
    FLOAT fDistanceUnit;
    FLOAT ConsoleMessagePosX;
    FLOAT ConsoleMessagePosY;
    INT NbObjectives;
    INT NbObjectivesLeft;
    INT EnhancedRealityLevel;
    INT LastSwitchGadget;
    INT i;
    INT iColorFriend_R;
    INT iColorFriend_G;
    INT iColorFriend_B;
    BYTE AlphaPerturb;
    BITFIELD bPerturbation : 1;
    BITFIELD bReticuleOff : 1;
    BITFIELD bAfficheGadgetChoice : 1;
    BITFIELD bOldAfficheGadgetChoice : 1;
    BITFIELD bAMMOOff : 1;
    BITFIELD bROFOff : 1;
    BITFIELD bHideHUD : 1;
    BITFIELD bShutDown : 1;
    BITFIELD bLifeOff : 1;
    BITFIELD bGadgetOff : 1;
    BITFIELD bTimeOff : 1;
    BITFIELD bShowDebugInfo : 1;
    BITFIELD bGadgetJustSelected : 1;
    BITFIELD bMessageBeep : 1;
    BITFIELD bObjectiveIconBlink : 1;
};

// SBase.SHud: 0x898 bytes
class ASHud : public AHUD {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DECLARE_NATIVE(execHudAtt)
    DECLARE_NATIVE(execDrawObjectivesBinocularsAtt)
    DECLARE_NATIVE(execAddAlarm)
    DECLARE_NATIVE(execRemoveAlarm)
    DECLARE_NATIVE(execAddObjective)
    DECLARE_NATIVE(execAddMalfunctionGPO)
    DECLARE_NATIVE(execRemoveMalfunctionGPO)
    DECLARE_NATIVE(execProcessSFX)
    DECLARE_NATIVE(execAddVisualSfx)
    DECLARE_NATIVE(execSetHudProjection)
    DECLARE_NATIVE(execDrawProjection)
    DECLARE_NATIVE(execSetHudPerturbationLength)
    void AddVisualSfx(INT Type, FLOAT StartValue, FLOAT EndValue, FLOAT Duration, INT Attenuation,
                      FLOAT StartTime, FLOAT EndTime, UBOOL bDontKillAfterTimeIsOver);
    void SetHudProjection(INT Splash, INT SnowToStay, INT Clean);
    void SetHudPerturbationLength(FLOAT Length);
    void HudAtt(class UCanvas *Canvas);
    void UnkFunc_10afb090(class UCanvas *Canvas);
    void UnkFunc_10af8c00(class UCanvas *Canvas, UBOOL unk_2);
    DECLARE_NATIVE(execDrawBloodSplash)
    DECLARE_NATIVE(execDrawTargetName)
    DECLARE_NATIVE(execBuildObjectivesAndTriggersList)
    void DrawBloodSplash(UCanvas *Canvas);
    void DrawTargetName(UCanvas *Canvas);
    void SwitchHudPart(INT Order);          // name invented (0x1f76c0)
    void DrawEnhancedReality(UCanvas *Canvas);      // name invented (0x1f8060)
    void DrawReticuleSpot(UCanvas *Canvas);         // name invented (0x1f7cf0)
    void DrawObjectiveMark(UCanvas *Canvas, FLOAT X, FLOAT Y, INT U, INT V, UBOOL bLocking,
                           INT Distance, INT Floor, FLOAT Progress);    // name invented (0x1f8460)
    void DrawObjectiveText(UCanvas *Canvas, FLOAT X, FLOAT Y, INT Percent, INT Distance,
                           FLOAT Alpha, TCHAR *Text);   // name invented (0x1f8a30)
    void eventStopHudShutDown();

    BYTE Sfx_Type[8];
    BYTE Sfx_Evolution[8];
    TArray<FEcho> Echos;
    TArray<FStackedMessage> MessageStack;
    TArray<FStackedMessage> AuxiliaryMessageStack;
    TArray<FStackedMessage> GameMessageQueue;
    TArray<FStackedMessage> InfoMessageStack;
    FStackedMessage ReticuleMessage;
    TArray<AActor *> ActorToDraw;
    TArray<UTexRotator *> TexRotObj;
    TArray<ASAlarm *> AlarmsList;
    TArray<ASObjectiveTrigger *> ObjectivesList;
    TArray<FVector> MalfunctionGamePlayObjects;
    TArray<FObjectiveAndTriggerERState> ObjectivesAndTriggersList;
    ASObjectiveTrigger *LockedObjective;
    ASBasePawn *P;
    USound *SndYouLose;
    USound *SndScoreLives;
    USound *Snd_BinocularAttLoop;
    USound *Snd_SwitchBinoculars;
    USound *Snd_BinocularAnalyzeDetect;
    USound *Snd_BinocularNoise;
    USound *Snd_BinocularAnalyzeLoop;
    USound *Snd_1MinuteLeftStory;
    USound *Snd_HudShutdown;
    USound *Snd_HiPrioAlarm;
    USound *Snd_Extinct_Splash;
    USound *Snd_HudPerturbation;
    USound *Snd_ObjectiveTaken;
    USound *Snd_ObjectiveDef;
    USound *Snd_ObjectiveAttack;
    USound *Snd_ObjectiveStop;
    USound *Snd_TeamateInSight;
    UTexture *TexBloodSplash1;
    UTexture *TexBloodSplash2;
    UTexture *Tex_All_Gadgets;
    UTexture *Tex_All_Weapons;
    UTexture *osc_EXT_conc5;
    UMaterial *osc_EXT_conc1;
    UMaterial *osc_EXT_conc2;
    UMaterial *osc_EXT_conc3;
    UMaterial *osc_EXT_conc4;
    FString sTutoMap;
    TArray<FString> PunkBusterTypeMessages;
    FString MyTargetName;
    FString BinocularsAttLock;
    FString BinocularAttLocked;
    FString ObjectiveSecuredSpy;
    FString ObjectiveHackingSpy;
    FString TextIntrusion;
    FString DropZone;
    FString DetectedMessage;
    FString AreaIsolatedMessage;
    FString MineOppositeWall;
    FString TextMineLaunched;
    FString TextNoiseEmitterOn;
    FString TextNoiseEmitterOff;
    FString TextMalfunction;
    FString TextRebooting;
    FString TextSleeping;
    FString MissionFailedOrSuccessful;
    FName PreviousState;
    FVector SpotReticule;
    FLOAT Sfx_CurrentValue[8];
    FLOAT Sfx_StartTime[8];
    FLOAT Sfx_StartValue[8];
    FLOAT Sfx_EndTime[8];
    FLOAT Sfx_EndValue[8];
    FLOAT Sfx_Duration[8];
    FLOAT GameMessageStartTime;
    FLOAT GameMessageEndTime;
    FLOAT MessageMustStayTime;
    FLOAT TimeToScanName;
    FLOAT TimeToStayLock;
    FLOAT ResolutionRatioX;
    FLOAT ResolutionRatioY;
    FLOAT ClipX;
    FLOAT ClipY;
    FLOAT HudPerturbationLength;
    FLOAT HudShutDownLength;
    FLOAT TimeToBeginShutDown;
    FLOAT TimeToCloseShut;
    FLOAT AlarmHighlightTime;
    FLOAT ReticuleFlashOn;
    FLOAT ReticuleFlashOff;
    FLOAT ReticuleFlashTime;
    FLOAT BinocularSndRegular;
    FLOAT PreviousTimeSeconds;
    FLOAT fTimeBloodSplash[5];
    FLOAT ToggleFriendInviteStart;
    FLOAT fTutoMapTime;
    INT fFriendInviteDisplay;
    INT Sfx_KillAfterTimeIsOver[8];
    INT Sfx_ForcedSlot;
    INT MaxStackedMessages;
    INT GameMessageDisplayTime;
    INT AlarmListBlinkingTime;
    INT nbCarName;
    INT Apparition;
    INT Disparition;
    INT TimeBeginProj;
    INT TimeStopProj;
    INT TimeBeginClean;
    INT TimeToSplash;
    INT TimeSnowToStay;
    INT TimeToClean;
    INT ReticuleMessagePosX;
    INT ReticuleMessagePosY;
    INT iCurrentHelpScreen;
    INT PercentHealth;
    INT LenObjectiveSecuredSpy;
    INT LenObjectiveHackingSpy;
    INT LenTextSleeping;
    INT LenTextDropZone;
    INT LenTextIntrusion;
    INT iNbBloodSplash;
    INT iBloodSplashCoordsX[5];
    INT iBloodSplashCoordsY[5];
    INT iBloodSplashSize[5];
    BYTE Hud_R;
    BYTE Hud_G;
    BYTE Hud_B;
    BITFIELD bSplashBloodStart : 1;
    BITFIELD bProjection : 1;
    BITFIELD bNeigeDisp : 1;
    BITFIELD bDEBUGLOGFILE : 1;
    BITFIELD bReticuleFlash : 1;
    BITFIELD bSound1minute : 1;
    BITFIELD bSound30seconds : 1;
    BITFIELD bSound10seconds : 1;
    BITFIELD bComputeStrLen : 1;
    BITFIELD ShowFriendInvite : 1;
    BITFIELD bShowConnectedPlayers : 1;
};

class UFont;
class UViewport;

struct FFontCharacter {
    INT  StartU, StartV;
    INT  USize, VSize;
    BYTE TextureIndex;
};

// The characters a font draws in place of others: a map from character to character.
struct FCharacterMap {
    struct FPair {
        INT   HashNext;
        TCHAR Key, Value;
    };
    TArray<FPair> Pairs;
    INT          *Hash;
    INT           HashCount;

    TCHAR *Find(const TCHAR &Key);
};

// Engine.Font; its members have no script names.
class UFont : public UObject {
public:
    TArray<FFontCharacter> Characters;
    TArray<UMaterial *>    Textures;
    FCharacterMap          CharRemap;
    UBOOL                  IsRemapped;
    INT                    Kerning;

    TCHAR RemapChar(TCHAR Ch)
    {
        if (!IsRemapped)
            return Ch;
        TCHAR *Remapped = CharRemap.Find(Ch);
        return Remapped ? *Remapped : ' ';
    }
    void GetCharSize(TCHAR InCh, INT &Width, INT &Height);
};

// SBase.SGoggle: 0x33c bytes
class ASGoggle : public AActor {
public:
    ASPlayerController *SPC;
    class ASMotionTrackingVision *MotionTrackingVision;
    FString EMFOn;
    FString EMFOff;
    FString MTOn;
    FString MTOff;
    INT CurrentMode;
    INT SaveMode;
    BITFIELD bTorcheOn : 1;
    BITFIELD bNoThermalAvailable : 1;
};

// Engine.Material, Engine.BitmapMaterial and Engine.Texture
class UMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
};

class UBitmapMaterial : public UMaterial {
public:
    INT USize;
    INT VSize;
};

class UTexture : public UBitmapMaterial {
};

// Engine.Canvas: 0x80 bytes
class UCanvas : public UObject {
public:
    void WrappedPrint(UBOOL Draw, INT &XL, INT &YL, UFont *InFont, FLOAT ScaleX, FLOAT ScaleY,
                      UBOOL Centered, TCHAR *Text);
    INT DrawGlyphLine(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT X, INT Y, const TCHAR *Text,
                      DWORD Clip);
    void RenderMotionTracking(AHUD *HUD, AMotionTrackingVision *Vision, FLOAT Time);
    void ClippedPrint(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, UBOOL bCenter, const TCHAR *Text);
    void DrawTile(UMaterial *Material, FLOAT X, FLOAT Y, FLOAT XL, FLOAT YL, FLOAT U, FLOAT V,
                  FLOAT UL, FLOAT VL, FLOAT InZ, FColor Color);

    UFont *Font;
    FLOAT OrgX;
    FLOAT OrgY;
    FLOAT ClipX;
    FLOAT ClipY;
    FLOAT CurX;
    FLOAT CurY;
    FLOAT Z;
    BYTE Style;
    FLOAT CurYL;
    FColor DrawColor;
    BITFIELD bCenter : 1;
    BITFIELD bNoSmooth : 1;
    INT SizeX;
    INT SizeY;
    UFont *TinyFont;
    UFont *SmallFont;
    UFont *MedFont;
    FName TinyFontName;
    FName SmallFontName;
    FName MedFontName;
    UViewport *Viewport;
    INT pCanvasUtil;
};

// SBase.SPlayerProfile
class USPlayerProfile : public UObject {
public:
    UObject *Controller;                  // +0x28
    UClass *ATTEquipment[4];
    UClass *DEFEquipment[4];
    UClass *ATTWeapClass;
    UClass *DEFWeapClass;
    FString        PlayerName;                  // +0x54
    FString        Gamertag;
    FString        LobbyName;
    INT            NumMesh;                     // +0x78
    INT            NumTeam;
    INT            i;
    DWORD          bInvertY : 1;                // +0x84
    DWORD          bInvertX : 1;
    DWORD          bVibration : 1;
    DWORD          bAutoCenter : 1;
    DWORD          bInFeet : 1;
    DWORD          bQuickTurn : 1;
    DWORD          bAllowVoiceChat : 1;
    DWORD          bAppearOffline : 1;
    DWORD          bVoiceOnSpeaker : 1;
    BYTE           VoiceChatQuality;            // +0x88
    INT            VoiceMask;
    FLOAT          EffectVolume;                // +0x90
    FLOAT          MusicVolume;
    FLOAT          VoiceVolume;
    FLOAT          VoiceChatVolume;
    FLOAT          MouseSensitivity;            // +0xa0
    DWORD          bDisplayMessage : 1;
    INT            DecalX;
    INT            DecalY;
    INT            MapsPlayed[2];               // +0xb0
    INT            TotalPlayingTime;
    DWORD          bDisplayHelpInGame : 1;      // +0xbc
    DWORD          bNewProfile : 1;
    DWORD          bEditGadget : 1;
    DWORD          bExamDone : 1;
    DWORD          bExamJustCompleted : 1;
    DWORD          bKeyboardConfigHasChanged : 1;
    DWORD          bVisibleFromDedicatedServer : 1;
    BYTE           TutorialAdvancementATT;      // +0xc0: a bit for each tutorial done
    BYTE           TutorialAdvancementDEF;
    INT            ScreenRes;
    INT            GraphQual;
    INT            GraphPostQual;
    BYTE           SelectedKeyboard;            // +0xd0
    BYTE           SelectedMouse;
    DWORD          bEAX : 1;
    TArray<FString> GameRes;                    // +0xd8

    // The names of the two functions that no native is are ours.
    bool HasPlayedMap(FString Map);
    void SetMapPlayed(FString Map);

    DECLARE_NATIVE(execsetMapAlreadyPlayed)
};

// SoftBody.ESoftBodyActor; none of its members is used here.
class AESoftBodyActor : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UModel : public UPrimitive {
public:
    BYTE FastLineCheck(const FVector &End, const FVector &Start);
};

// Engine.SkeletalMesh; none of its members is used here.
class USkeletalMesh : public UObject {
public:
    static UClass PrivateStaticClass;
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

// Engine.ParticleEmitter; only the member used here is laid out.
class UParticleEmitter : public UObject {
public:
    BYTE         unk_28[0x168 - 0x28];
    FRangeVector StartLocationRange;
    BYTE         unk_180[0x3e8 - 0x180];
};

// Engine.Emitter
class AEmitter : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArray<UParticleEmitter *> Emitters;
    BYTE                       unk_304[0x364 - 0x304];
};

// SBase.STriggerLight; none of its members is used here.
class ASTriggerLight : public ALight {
public:
    void eventLightOff(UBOOL unk_1);
};

// SBase.SInterrupteur: 0x37c bytes
class ASInterrupteur : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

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

// SBase.SComputerObjectiveTrigger; none of its members is used here.
class ASComputerObjectiveTrigger : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SFlag; none of its members is used here.
class ASFlag : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SDisk; none of its members is used here.
class ASDisk : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SFlagDropZone
class ASFlagDropZone : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SAmmoStockInteraction; none of its members is used here.
class ASAmmoStockInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Whether Object is of a class or of one made from it. A class's product of
// primes is divisible by the prime of each class it is made from.
inline UBOOL IsKindOf(UObject *Object, UClass *SomeBase)
{
    if (!SomeBase || Object->Class == SomeBase)
        return 1;
    return Object->Class->PrimeProduct % SomeBase->Prime == 0;
}

// The class sizes the packages record.
typedef char SizeOfASPawnAttaque[sizeof(ASPawnAttaque) == 0xba4 ? 1 : -1];
typedef char SizeOfASMission[sizeof(ASMission) == 0x388 ? 1 : -1];
typedef char SizeOfASMines[sizeof(ASMines) == 0x36c ? 1 : -1];
typedef char SizeOfASMineProx[sizeof(ASMineProx) == 0x3b8 ? 1 : -1];
typedef char SizeOfASInteractionManager[sizeof(ASInteractionManager) == 0x340 ? 1 : -1];
typedef char SizeOfAMotionTrackingVision[sizeof(AMotionTrackingVision) == 0x328 ? 1 : -1];
typedef char SizeOfASMotionTrackingVision[sizeof(ASMotionTrackingVision) == 0x348 ? 1 : -1];
typedef char SizeOfASMineLaser[sizeof(ASMineLaser) == 0x3e8 ? 1 : -1];
typedef char SizeOfASAlarm[sizeof(ASAlarm) == 0x360 ? 1 : -1];
typedef char SizeOfAHUD[sizeof(AHUD) == 0x49c ? 1 : -1];
typedef char SizeOfASHud[sizeof(ASHud) == 0x898 ? 1 : -1];
typedef char SizeOfASProjFrag[sizeof(ASProjFrag) == 0x36c ? 1 : -1];
typedef char SizeOfASExtincteur[sizeof(ASExtincteur) == 0x304 ? 1 : -1];
typedef char SizeOfASLaserBeam_MineLaser[sizeof(ASLaserBeam_MineLaser) == 0x308 ? 1 : -1];

#endif // VERSUS_SBASE_HUD_DRAWING_LAYOUT_H
