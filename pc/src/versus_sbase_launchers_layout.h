// versus_sbase_launchers_layout.h -- gadget launchers, player controller, level and what they use
//
// Member names, types and offsets are those the retail script packages record for each class;
// class sizes are checked at the end. A virtual function is named only where it is identified,
// otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it. The names of the geometric elements and of their members, and those
// of the vector math, are invented or follow common usage.
#ifndef VERSUS_SBASE_LAUNCHERS_LAYOUT_H
#define VERSUS_SBASE_LAUNCHERS_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double Value);
extern "C" double __cdecl fabs(double Value);
#pragma intrinsic(sqrt, fabs)
inline FLOAT appAbs(FLOAT Value) { return (FLOAT)fabs(Value); }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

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

// Set by a unit where retail's link left the subtraction out of line.
#ifndef VERSUS_VECTOR_CALL
#define VERSUS_VECTOR_CALL
#endif

// A unit whose division of a vector is a call says so before including this file.
#ifndef VERSUS_VECTOR_DIVIDE_CALL
#define VERSUS_VECTOR_DIVIDE_CALL
#endif

// The same for the addition of a vector to another.
#ifndef VERSUS_VECTOR_ADD_CALL
#define VERSUS_VECTOR_ADD_CALL
#endif

// The same for the sum of two vectors and for a number times a vector.
#ifndef VERSUS_VECTOR_PLUS_CALL
#define VERSUS_VECTOR_PLUS_CALL
#endif
#ifndef VERSUS_SCALE_VECTOR_CALL
#define VERSUS_SCALE_VECTOR_CALL
#endif

// The same for the turning of a vector by a coordinate system and for the axis of a rotation.
#ifndef VERSUS_TRANSFORM_CALL
#define VERSUS_TRANSFORM_CALL
#endif
#ifndef VERSUS_VECTOR_CROSS_CALL
#define VERSUS_VECTOR_CROSS_CALL
#endif
#ifndef VERSUS_ROTATION_AXIS_CALL
#define VERSUS_ROTATION_AXIS_CALL
#endif

// Both are written in assembly (0x40a30 and 0x40ab0).
void ASMTransformPoint(const struct FCoords &Coords, const struct FVector &InVector,
                       struct FVector &OutVector);
void ASMTransformVector(const struct FCoords &Coords, const struct FVector &InVector,
                        struct FVector &OutVector);

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    VERSUS_VECTOR_PLUS_CALL
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    VERSUS_VECTOR_CALL
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    VERSUS_VECTOR_ADD_CALL
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    UBOOL operator==(const FVector &V) const { return X == V.X && Y == V.Y && Z == V.Z; }
    UBOOL operator!=(const FVector &V) const { return X != V.X || Y != V.Y || Z != V.Z; }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator/=(FLOAT Scale)
    {
        FLOAT Inverse = 1.0f / Scale;
        X *= Inverse;
        Y *= Inverse;
        Z *= Inverse;
        return *this;
    }
    VERSUS_VECTOR_DIVIDE_CALL
    FVector operator/(FLOAT Scale) const
    {
        FLOAT Inverse = 1.0f / Scale;
        return FVector(X * Inverse, Y * Inverse, Z * Inverse);
    }
    VERSUS_SCALE_VECTOR_CALL
#ifdef VERSUS_SCALE_VECTOR_ELSEWHERE
    friend FVector operator*(FLOAT Scale, const FVector &V);
#else
    friend FVector operator*(FLOAT Scale, const FVector &V)
    {
        return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
    }
#endif
    FLOAT Size2D() const { return appSqrt(X * X + Y * Y); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    UBOOL Normalize();
    UBOOL IsZero() const;
    FVector SafeNormal() const;
    FVector SafeNormalInPlace();
    FRotator Rotation();
    VERSUS_TRANSFORM_CALL
    FVector TransformPointBy(const struct FCoords &Coords) const
    {
        FVector Temp;
        ASMTransformPoint(Coords, *this, Temp);
        return Temp;
    }
    VERSUS_TRANSFORM_CALL
    FVector TransformVectorBy(const struct FCoords &Coords) const
    {
        FVector Temp;
        ASMTransformVector(Coords, *this, Temp);
        return Temp;
    }
    FVector operator-=(const FVector &V)
    {
        X -= V.X;
        Y -= V.Y;
        Z -= V.Z;
        return *this;
    }
    VERSUS_VECTOR_CROSS_CALL
    friend FVector operator^(const FVector &A, const FVector &B)
    {
        return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
    }
    FLOAT SizeSquared2D() const { return X * X + Y * Y; }
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    FRotator operator+(const FRotator &R) const
    {
        return FRotator(Pitch + R.Pitch, Yaw + R.Yaw, Roll + R.Roll);
    }
    FRotator operator-(const FRotator &R) const
    {
        return FRotator(Pitch - R.Pitch, Yaw - R.Yaw, Roll - R.Roll);
    }
    FVector Vector();
};

// Units of FRotator in a radian.
#define ROTATOR_PER_RADIAN (65535.0f / (2.0f * 3.1415926535897932f))

extern "C" double __cdecl atan2(double Y, double X);
#pragma intrinsic(atan2)

inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }

// A unit that links the function from its own unit says so before including this file.
#ifndef VERSUS_ROTATION_ELSEWHERE
inline FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * ROTATOR_PER_RADIAN);
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * ROTATOR_PER_RADIAN);
    R.Roll = 0;
    return R;
}
#endif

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
    FCoords operator*(const FCoords &Coords) const;
    FCoords operator*(const FRotator &R) const;
    FCoords operator/(const FRotator &R) const;
    FRotator OrthoRotation() const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;
void ClosestPointOnSegment(FVector &OutClosest, const FVector &Point, const FVector &Start,
                           const FVector &End);

extern UObject *GObjTransientPkg;       // the package that is never saved

extern const FVector &GMath_Zero;      // the zero vector
extern const FVector &GMath_UnitX;     // (1, 0, 0)
extern const FVector &GMath_UnitZ;     // (0, 0, 1)

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

VERSUS_ROTATION_AXIS_CALL inline FVector FRotator::Vector() { return (GMath.UnitCoords / *this).XAxis; }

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
    void InsertZeroed(INT Index, INT Count, INT ElementSize);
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
    void Insert(INT Index, INT Count) { FArray::Insert(Index, Count, sizeof(T)); }
    void InsertZeroed(INT Index, INT Count) { FArray::InsertZeroed(Index, Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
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
    UBOOL IsValid();
    UBOOL IsInState(FName StateName) const;
    UObject *FindInStateOrClass(FName InName, INT Global);
    UFunction *FindFunctionChecked(FName InName, INT Global);
    static UObject *StaticFindObject(UClass *ObjectClass, UObject *Outer, FName Package,
                                     FName Group, FName ObjectName, UBOOL ExactClass);
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FFrame *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static UObject *StaticConstructObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                          DWORD SetFlags, UObject *Template, FFrame *Error,
                                          UObject *SubobjectRoot);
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
    class AActor *DefaultActor;     // name invented
    BYTE  unk_b0[0x104 - 0xb0];
    void (*ClassConstructor)(void *);
    BYTE  unk_108[0x4];
    DWORD Prime;                // name invented
    DWORD PrimeProduct;           // name invented
};

// Whether the object is of a class or of one made from it. A class's product of
// primes is divisible by the prime of each class it is made from.
#ifndef VERSUS_IS_A_CALL
#define VERSUS_IS_A_CALL
#endif
VERSUS_IS_A_CALL inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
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

// The frame of an object that runs state code.
struct FStateFrame : public FFrame {
    BYTE    unk_14[0x4];
    UState *StateNode;
};

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_UBOOL_OPTX(Var, Def) UBOOL Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_BYTE_OPTX(Var, Def) BYTE Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
// Reads a vector parameter passed by reference: the variable the expression addressed, or a
// temporary when it addressed none. A replicated owner is told that the variable may change.
#define P_GET_VECTOR_REF(Var) \
    FVector Var##T; \
    GPropAddr = 0; \
    Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) { \
        GPropObject->NetDirty(GProperty); \
    } \
    FVector *Var = GPropAddr ? (FVector *)GPropAddr : &Var##T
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
class AActor : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    void eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator);
    AActor *SpawnTagged(UClass *SpawnClass, AActor *SpawnOwner, FName SpawnTag,
                        FVector SpawnLocation, FRotator SpawnRotation);      // name invented
    void SetDrawType(BYTE NewDrawType);
    void SetDrawScale(FLOAT NewScale);
    void SetStaticMesh(UStaticMesh *NewStaticMesh);
    void BeginTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    void EndTouch(AActor *Other, UBOOL bNoNotify);
    void SetCollision(UBOOL bNewCollideActors, UBOOL bNewBlockActors, UBOOL bNewBlockPlayers);
    UBOOL AttachToBone(AActor *Attachment, FName BoneName);
    void AttachProjector(class AProjector *Projector);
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

    virtual void VirtualSlot22(FVector &ViewLocation, FRotator &ViewRotation);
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
    virtual void VirtualSlot39();
    virtual struct FCoords WorldToLocal() const;     // name invented
    virtual struct FCoords LocalToWorld() const;     // name invented
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual UPrimitive *GetPrimitive();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void SetBase(AActor *NewBase, const FVector &NewFloor, UBOOL bNotifyActor);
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
    virtual void VirtualSlot63();
    virtual void physRootMotion(FLOAT DeltaTime);
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void SetPhysics(BYTE NewPhysics, AActor *NewFloor, const FVector &NewFloorVector);
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77(FLOAT &Radius, FLOAT &Height);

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
    void FindClimbables(class FGeometricElement *&Current, class FGeometricElement *&Next);
    DECLARE_NATIVE(execLookAt)
    DECLARE_NATIVE(execAimAt)
    void LookAt(INT Type, const FVector &ViewDir, const FVector &OriginalDir, FLOAT MinHoriAngle,
             FLOAT MaxHoriAngle, FLOAT MinVertAngle, FLOAT MaxVertAngle);
    void AimAt(INT Type, const FVector &ViewDir, const FVector &OriginalDir, FLOAT MinHoriAngle,
            FLOAT MaxHoriAngle, FLOAT MinVertAngle, FLOAT MaxVertAngle);
    void AnimateHanging(FLOAT DeltaTime, FLOAT Horizontal, FLOAT Vertical);     // name invented
    void AnimateRolling(FLOAT DeltaTime);       // name invented
    void AnimateClimbing(FLOAT DeltaTime);      // name invented
    void AnimateLadder(FLOAT DeltaTime);        // name invented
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
    void eventDecCharge(BYTE NbCharge);
    INT GetUniqueIDByClass();
    void eventServerAddCharge(BYTE NbCharge);
    void eventLocalMessage(const FString &Message, FLOAT Time);
    void eventUse(FLOAT Value);

    ASGadget *MyGadget;
    FLOAT RefireRate;
    FLOAT LastUsed;
    BITFIELD bActivatable : 1;
    BITFIELD UseThrowForce : 1;
    BITFIELD IsAPadUpGadget : 1;
    USound *SND_EmptyCharge;
    UTexture *Texture_Glow;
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
    void eventPawnTakeDamage(INT Damage, APawn *EventInstigator, FVector HitLocation,
                             FVector Momentum, BYTE DamageType, INT PillTag,
                             INT PercentDamageRefillable);

    virtual void CheckHearSound(AActor *SoundMaker, INT Id, USound *Sound,
                                const FVector &Parameters, FLOAT Radius, UBOOL bAttenuate,
                                UBOOL bUnused);
    virtual void VirtualSlot79();
    virtual UBOOL VirtualSlot80();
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
    void eventPunkBusterCheckPlayer(const FString &_globalId);

    virtual void VirtualSlot83();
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
    DECLARE_NATIVE(execbCanTakeLedgeFromPipe)
    DECLARE_NATIVE(execCheckArmsZone)
    DECLARE_NATIVE(execCheckBarrier)
    DECLARE_NATIVE(execCheckRoomToChangeSideLadder)
    DECLARE_NATIVE(execCheckRoomToChangePipeV)
    DECLARE_NATIVE(execCheckForOtherPipeV)
    DECLARE_NATIVE(execCheckWallJump)
    DECLARE_NATIVE(execOpenMagmaMenu)
    DECLARE_NATIVE(execCloseMagmaMenu)
    void eventAddMessageOnHud(INT Message);
    void eventGoInSmoke(FLOAT _fTimeCough, FLOAT _fTimeStandUp, FLOAT _fTimeMoveHud,
                        FLOAT _brouillagevue);
    // What the arms found, by kind of element. Names invented.
    UBOOL CheckLedge(class FGeometricElement *Element, class FGeometricElement *Second);
    UBOOL CheckZipLine(class FGeometricElement *Element, class FGeometricElement *Second,
                       const FVector &Center, FLOAT Radius);
    UBOOL CheckHandOverHand(class FGeometricElement *Element, class FGeometricElement *Second,
                            const FVector &Center, FLOAT Radius);
    UBOOL CheckNarrowLadder(class FGeometricElement *Element, class FGeometricElement *Second,
                            const FVector &Center, FLOAT Radius);
    UBOOL CheckPipe(class FGeometricElement *Element, class FGeometricElement *Second,
                    const FVector &Center, FLOAT Radius);
    UBOOL CheckBarrier(class FGeometricElement *Element, const FVector &Center,
                       class FGeometricElement *Second, FLOAT Radius);
    // The wall ahead a jump can use. Names invented.
    INT TraceWall(FVector &HitLocation, FVector &HitNormal, const FVector &End,
                  const FVector &Start);
    INT FindWall(FVector &Direction);
    DECLARE_NATIVE(execbTestCanFireInBTW)
    DECLARE_NATIVE(execGetBestMineIndexToRemove)
    void eventScriptBigServerMove(FLOAT TimeStamp, FVector InAccel, FVector ClientLoc, FVector Vel,
                                  INT View, BYTE DiversInfos, INT Action1, INT Action2,
                                  INT Action3, INT Action4, INT Action5, INT Action6, INT NbAction);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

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

// SBase.SBasicGamePlayObject: 0x344 bytes
class ASBasicGamePlayObject : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL eventAcceptStickableGPO();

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

// SBase.SInteractObject: 0x364 bytes
class ASInteractObject : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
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

// The enumerated values the units below use, with the packages' names.
enum { ROLE_None, ROLE_DumbProxy, ROLE_SimulatedProxy, ROLE_AutonomousProxy, ROLE_Authority };
enum { PHYS_Walking = 1 };
enum { SA_ROLLING = 130, SA_ROLL_LAND = 132 };

// The class sizes the packages record.
typedef char SizeOfAActor[sizeof(AActor) == 0x2f8 ? 1 : -1];
typedef char SizeOfAPawn[sizeof(APawn) == 0x4b0 ? 1 : -1];
typedef char SizeOfASBasePawn[sizeof(ASBasePawn) == 0xb60 ? 1 : -1];
typedef char SizeOfAInventory[sizeof(AInventory) == 0x338 ? 1 : -1];
typedef char SizeOfASGadget[sizeof(ASGadget) == 0x350 ? 1 : -1];
typedef char SizeOfALight[sizeof(ALight) == 0x30c ? 1 : -1];
typedef char SizeOfAEffects[sizeof(AEffects) == 0x2f8 ? 1 : -1];
typedef char SizeOfASLaserBeam[sizeof(ASLaserBeam) == 0x2fc ? 1 : -1];
typedef char SizeOfAInfo[sizeof(AInfo) == 0x2f8 ? 1 : -1];
typedef char SizeOfAReplicationInfo[sizeof(AReplicationInfo) == 0x2f8 ? 1 : -1];
typedef char SizeOfAZoneInfo[sizeof(AZoneInfo) == 0x340 ? 1 : -1];
typedef char SizeOfALevelInfo[sizeof(ALevelInfo) == 0x55c ? 1 : -1];
typedef char SizeOfAController[sizeof(AController) == 0x3c4 ? 1 : -1];
typedef char SizeOfAPlayerController[sizeof(APlayerController) == 0x604 ? 1 : -1];
typedef char SizeOfASPlayerController[sizeof(ASPlayerController) == 0xc70 ? 1 : -1];
typedef char SizeOfASBasicGamePlayObject[sizeof(ASBasicGamePlayObject) == 0x344 ? 1 : -1];
typedef char SizeOfASInteractObject[sizeof(ASInteractObject) == 0x364 ? 1 : -1];
typedef char SizeOfASWeapon[sizeof(ASWeapon) == 0x37c ? 1 : -1];
typedef char SizeOfASPAWNDEFENSE[sizeof(ASPAWNDEFENSE) == 0xb80 ? 1 : -1];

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

// The result of a trace against the level.
enum ENoHit { NoHit };             // names invented

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UObject      *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           PillTag;      // name from the damage events it is passed to
    UBOOL         bNonBlocking;

#ifdef VERSUS_CHECK_RESULT_CLEARS
    FCheckResult() : Material(0), PillTag(0), bNonBlocking(0) {}
#else
    FCheckResult() {}
#endif
    // Nothing hit yet. Name invented.
    FCheckResult(ENoHit) : Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Material(0) {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext);
};

// The kinds of geometric elements. Names from the lines the elements log.
enum EGeometricKind {
    GE_Pole = 0x01,
    GE_Fence = 0x02,
    GE_HandOverHand = 0x04,
    GE_Ledge = 0x08,
    GE_Ladder = 0x10,
    GE_Pipe = 0x20,
    GE_ZipLine = 0x40
};

// A ledge, ladder, pipe or the like: two points, or two points and a direction.
class FGeometricElement {
public:
    INT     unk_4;
    DWORD   Flags;
    INT     unk_c;
    BYTE    unk_10;
    FVector Start;
    FVector End;

    virtual UBOOL Clip(FVector &First, FVector &Second, const FVector &Min, const FVector &Max);
    virtual void GetBounds(FVector &Min, FVector &Max);
    virtual UBOOL IsDisabled();
    virtual void Enable();
    virtual void GetPoints(FVector *&First, FVector *&Second, FVector *&Third);
    virtual UBOOL Touches(FGeometricElement *Other);
    virtual FLOAT Distance(const FVector &Point);
    virtual INT GetKind();
    virtual UBOOL IsSame(FGeometricElement *Other);
    virtual void Log(class FOutputDevice *Out);
    virtual void VirtualSlot10(INT);
    virtual void Serialize(FArchive &Ar);
    virtual void Project(FVector &Closest, FVector &Direction, const FVector &Point);
    virtual void GetEnds(FVector &First, FVector &Second);
};

// A geometric element with a direction beside its two points: a pipe or a ladder.
class FGeometricPlane : public FGeometricElement {
public:
    FVector Third;
};

// The elements a search has found, in address order.
struct FGeometricResults {
    FGeometricElement **First;
    FGeometricElement **Last;
    FGeometricElement **End;
};

// A level's elements with their search tree.
class FGeometricIndex {
public:
    BYTE                       *KindMask;
    TArray<FGeometricElement *> Elements;
    INT                         Version;
    class FGeometricNode       *Root;
    TArray<FGeometricElement *> List;
    FVector                     Min;
    FVector                     Max;
    FGeometricResults           Found;
    TArray<FGeometricElement *> AllElements;

    void Collect(const FVector &BoxMin, const FVector &BoxMax, TArray<FGeometricElement *> &Out);
};

// Engine.Primitive; only the slot the units call is named.
class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual UBOOL LineCheck(FCheckResult &Hit, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);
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
};

// Engine.Engine
class UEngine : public UObject {
public:
    BYTE             unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

struct UTravelNotify_eventErrorEventLAN_Parms {
    BYTE EventType;
};

// Engine's object that shows travel errors; its class is not known beyond this event.
class UTravelNotify : public UObject {
public:
    void eventErrorEventLAN(BYTE EventType)
    {
        UTravelNotify_eventErrorEventLAN_Parms Parms;
        Parms.EventType = EventType;
        ProcessEvent(FindFunctionChecked(NAME_ErrorEventLAN, 0), &Parms, 0);
    }
};
extern UTravelNotify *GTravelNotifyObject;

// The level's index of the actors that collide; only the calls are known.
class FCollisionHash {
public:
    void AddActor(AActor *Actor);
    void __stdcall RemoveActor(AActor *Actor);
};

// Engine.Model
class UModel : public UObject {
public:
    BYTE  unk_28[0x54 - 0x28];
    void *Nodes;            // name invented
    INT   NumNodes;         // name invented
    BYTE  unk_5c[0x104 - 0x5c];
    BYTE  RootOutside;

    BYTE FastLineCheck(const FVector &End, const FVector &Start);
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
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination, UBOOL bTest, UBOOL bNoCheck,
                       UBOOL bUnk5);
    TArray<FGeometricElement *> &GetElements(const FVector &Min, const FVector &Max, FLOAT Unused);
    UBOOL __stdcall DestroyActor(AActor *Actor, UBOOL bNetForce);

    BYTE             unk_28[0x4];
    TTransArray<AActor *> Actors;
    BYTE             unk_3c[0x5c - 0x3c];
    TArray<AActor *> DynamicActors;     // name invented
    BYTE             unk_68[0x7c - 0x68];
    TArray<AActor *> GamePlayObjects;   // name invented
    BYTE             unk_88[0xf0 - 0x88];
    UEngine         *Engine;
    BYTE             unk_f4[0x13c - 0xf4];
    UModel          *Model;             // the world's BSP
    BYTE             unk_140[0x190 - 0x140];
    DOUBLE           TimeSeconds;
    BYTE             unk_198[0x39e8 - 0x198];
    FGeometricIndex  GeometricIndex;
    TArray<FGeometricElement *> FoundElements;
    FCollisionHash  *Hash;
};

class AProjectile;
class AProjector;
class ASAnimatedMesh;
class ASCamera;
class ASLaserBeam_MineLaser;
class ASLaserTrigger;
class ASMalfunctionEmitter;
class ASMinePiegeSpy;
class ASMinePoison;
class ASMineProxInteraction;
class ASProjGrenade;
class ASNoiseEmitter;
class UModifier;
class UParticleMaterial;
class UTexModifier;
class UTexScaler;

// SBase.SAnimatedMesh.AttachActor
struct FAttachActor {
    FName   BoneName;
    AActor *ActorName;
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

// SBase.STriggerLight: 0x32c bytes
class ASTriggerLight : public ALight {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);

    TArray<AActor *> AssociatedShadowActors;
    USound *GzzzitSound;
    FLOAT DistAlwaysVisibleIn;
    FLOAT DistNeverVisibleOut;
    BYTE TriggerMethode;
    BYTE InitialLightType;
    BYTE CurrentLightType;
    BITFIELD bInitialyOn : 1;
    BITFIELD bInitialUsesLightBeam : 1;
    BITFIELD bForceReplicationForCurrentLightType : 1;
    BITFIELD bInitialCorona : 1;
};

// SBase.SLaserBeam_MineLaser: 0x308 bytes
class ASLaserBeam_MineLaser : public ASLaserBeam {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UTexScaler *LaserScaler;
    FLOAT fTailleFaisceau;
    FLOAT fTailleFaisceauPrev;
};

// Engine.Emitter: 0x364 bytes
class AEmitter : public AActor {
public:
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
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

// SBase.SMinePiegeSpy: 0x394 bytes
class ASMinePiegeSpy : public ASMines {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    void FindLaserEnd();      // name invented
    void eventDetectedPawn(ASBasePawn *HitActor);
    DECLARE_NATIVE(execCheckPresence)
    DECLARE_NATIVE(execSpawnLaser)

    FLOAT fDistanceMax;
    ASLaserBeam_MineLaser *Laser;
    UStaticMesh *LaserStaticmesh;
    FVector LaserEndLocation;
    UTexScaler *LaserScaler;
    UMaterial *LaserSkin;
    BITFIELD bLaserHidden : 1;
    FLOAT fLastUpadtedLaser;
};

// SBase.SMinePoison: 0x39c bytes
class ASMinePoison : public ASMinePiegeSpy {
public:
    DECLARE_NATIVE(execCheckPresence)

    USound *GasSnd;
    USound *ProjectileSnd;
};

// SBase.SCamera: 0x3c0 bytes
class ASCamera : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    UBOOL CheckPresence();    // name invented
    DECLARE_NATIVE(execCheckPresence)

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

// SBase.SLaserTrigger: 0x388 bytes
class ASLaserTrigger : public ASBasicGamePlayObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
    void AdjustScale(FVector LaserStart);    // name invented
    DECLARE_NATIVE(execAdjustScale)
    DECLARE_NATIVE(execCheckPresence)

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

// SBase.SMalfunctionEmitter: 0x364 bytes
class ASMalfunctionEmitter : public AEmitter {
public:
};

// SBase.SGadTorche: 0x374 bytes
class ASGadTorche : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual void VirtualSlot77(FLOAT &Radius, FLOAT &Height);
    DECLARE_NATIVE(execNativeTickTorche)

    FLOAT WantedNormalInfluence;
    BITFIELD bInUse : 1;
    USound *SndUse;
    FString TextTorcheOn;
    FString TextTorcheOff;
};

// SBase.SRJ45Checker: 0x2fc bytes
class ASRJ45Checker : public AActor {
public:
    DECLARE_NATIVE(execTimerNative)

    INT PreviousState;
};

// SBase.SAnimatedMesh: 0x32c bytes
class ASAnimatedMesh : public AActor {
public:
    void MoveByRootMotion(FLOAT DeltaTime);     // name invented
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual void physRootMotion(FLOAT DeltaTime);

    FLOAT fLastRootMotionTimeCalled;
    INT iCurrentAnim;
    INT iLoopLeft;
    TArray<FName> Animations;
    TArray<INT> LoopStatus_0forInfinite;
    TArray<FAttachActor> ActorsToAttach;
    BITFIELD bChainedAnims : 1;
    BITFIELD bAutoStart : 1;
    BITFIELD bShouldStop : 1;
    BITFIELD bShouldContinue : 1;
};

// Engine.Projector; only the slots the weapon calls are declared here.
class AProjector : public AActor {
public:
    virtual void VirtualSlot78();
    virtual void VirtualSlot79(UBOOL bUnknown);
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    void AttachToActor(AActor *Actor);          // name invented

    BYTE   unk_2f8[0x460 - 0x2f8];
    INT    MaxTraceDistance;
    struct FProjectorRenderInfo *RenderInfo;
    UTexture  *GradientTexture;
    UMaterial *ProjTexture;
    FName  ProjectTag;
    BYTE   MaterialBlendingOp;
    BITFIELD bProjectBSP : 1;
    BITFIELD bProjectTerrain : 1;
    BITFIELD bProjectStaticMesh : 1;
    BITFIELD bProjectParticles : 1;
    BITFIELD bProjectActor : 1;
    BITFIELD bLevelStatic : 1;
    BITFIELD bClipBSP : 1;
    BITFIELD bClipStaticMesh : 1;
    BITFIELD bProjectOnUnlit : 1;
    BITFIELD bGradient : 1;
    BITFIELD bProjectOnBackfaces : 1;
    BITFIELD bProjectOnAlpha : 1;
    BITFIELD bProjectOnParallelBSP : 1;
    BITFIELD bDynamicAttach : 1;
    BITFIELD bBorderClampMode : 1;
};
typedef char SizeOfAProjector[sizeof(AProjector) == 0x47c ? 1 : -1];

// SBase.SWeaponAttaque: 0x3b0 bytes
class ASWeaponAttaque : public ASWeapon {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    DECLARE_NATIVE(execTickSWeaponAttaque)
    void UpdateLaser();                         // name invented
    void eventEventServerSound(USound *MySound, BYTE Slot, INT Radius);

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

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    virtual void HitWall(const FVector &HitNormal, AActor *Wall);
    DECLARE_NATIVE(execHitWall)
    DECLARE_NATIVE(execLaunch)
    void eventLaunch(INT Force, UBOOL bQuickLaunch);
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

// Engine.Material: 0x4c bytes
class UMaterial : public UObject {
public:
    UMaterial *LinkedMaterial;
    FLOAT SpecificScaleCoeff;
    INT bClimbable;
    INT bNoSplitJump;
    INT bNoStickyCam;
    UMaterial *FallbackMaterial;
    UMaterial *DefaultMaterial;
    BITFIELD UseFallback : 1;
    BITFIELD Validated : 1;
    BITFIELD IsSpecificVersion : 1;
    BITFIELD IsLinkInitialized : 1;
    BITFIELD bEchelonLightThrough : 1;
    BITFIELD bHideInEMFVision : 1;
    BITFIELD bHideInThermalVision : 1;
    BYTE SurfaceType;
    BYTE OcclusionType;
};

// Engine.Modifier: 0x50 bytes
class UModifier : public UMaterial {
public:
    UMaterial *Material;
};

// Engine.TexModifier: 0x58 bytes
class UTexModifier : public UModifier {
public:
    BYTE TexCoordSource;
    BYTE TexCoordCount;
    BITFIELD TexCoordProjected : 1;
};

// Engine.TexScaler: 0xa8 bytes
class UTexScaler : public UTexModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FMatrix M;
    FLOAT UScale;
    FLOAT VScale;
    FLOAT UOffset;
    FLOAT VOffset;
};

// SBase.SInteractionManager: 0x340 bytes
class ASInteractionManager : public AActor {
public:
    ASInteractObject *Interactions[15];
    INT NbObjects;
    INT SelectedInteractions;
    INT SelectedSubInteractions;
};

// SBase.SMineProxInteraction: 0x364 bytes
class ASMineProxInteraction : public ASInteractObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

};
// SBase.SPoisonEmitter: 0x364 bytes
class ASPoisonEmitter : public AEmitter {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Engine.ESoftBodyActor; only its class is used.
class AESoftBodyActor : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

struct FEmittedSound {
    USound *SoundResource;
    INT Radius;
};

// SBase.SGadGrenLauncher: 0x354 bytes
class ASGadGrenLauncher : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    DECLARE_NATIVE(execThrowGren)
    DECLARE_NATIVE(execQuickUse)
    DECLARE_NATIVE(execUseGren)
    void eventThrowGren(INT Force, FVector GrOrigin, FRotator GrRotation, UBOOL QuickLaunch);

    UClass *ProjectileClass;
};

// SBase.SGadTazerLauncher: 0x368 bytes
class ASGadTazerLauncher : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    DECLARE_NATIVE(execUseBulletSet)
    void eventSpawnSFX(APawn *PawnSrc, APawn *PawnDest, FName BoneName);
    void eventDamagePawn(APawn *Touched, APawn *PawnDef, FVector HitLocation, FVector StartTrace,
                         INT PillTag);

    USound *FireSound;
    UClass *ImpactEffect;
    UClass *ImpactEffectMetal;
    FLOAT fBulletRange;
    FLOAT fBulletAngle;
    BYTE MyDamageType;
};

// SBase.SGadNoiseEmitter: 0x360 bytes
class ASGadNoiseEmitter : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    DECLARE_NATIVE(execUseEmitter)
    DECLARE_NATIVE(execSpawnNoiseEmitter)
    void eventLocalSystemMessage();
    void eventSpawnNoiseEmitter(UClass *NoiseEmitterClass, APawn *P, FVector Loc, FRotator Rot,
                                AActor *HitActor);

    UClass *NoiseEmitterClass;
    FLOAT MaxLaunchDist;
    INT Duration;
    USound *SoundEffect;
};

// SBase.SSpyBulletLauncher: 0x368 bytes
class ASSpyBulletLauncher : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    DECLARE_NATIVE(execThrowBullet)
    DECLARE_NATIVE(execUseSpyBullet)
    void eventLocalMessage(const FString &Message, FLOAT Time);
    void eventThrowBullet(FVector GrOrigin, FVector GrRotation);

    USound *FireSound;
    USound *HitPawnSound;
    USound *HitWallSound;
    FString MessageOnWall;
};

// SBase.SGadStickyCam: 0x38c bytes
class ASGadStickyCam : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    DECLARE_NATIVE(execCanUse)
    DECLARE_NATIVE(execUseStickyCam)
    void eventSpawnCam(UClass *CamClass, APawn *P, FVector Loc, FRotator Rot, INT NbGasCharge,
                       AActor *HitActor);

    UClass *StickyCamClass;
    FLOAT MaxLaunchDist;
    FString TextMenu[3];
    INT iCurrentSelectedMenu;
    INT iNbSmokeChargeForCurrentSticky;
    INT iCanUse[2];
};

// SBase.SGadMultiMinesLauncher: 0x428 bytes
class ASGadMultiMinesLauncher : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    DECLARE_NATIVE(execUseMine)
    DECLARE_NATIVE(execDropMineOnWall)
    DECLARE_NATIVE(execAskServerToRemoveOldestMine)
    void eventSpawnMine(UClass *MineClass, APawn *P, FVector Loc, FRotator Rot);
    void eventUpdateRemoveMineUsabilityOnClient(UBOOL val);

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

// SBase.SNoiseEmitter: 0x394 bytes
class ASNoiseEmitter : public ASBasicGamePlayObject {
public:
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

// SBase.SStickyCamEmitter: 0x390 bytes
class ASStickyCamEmitter : public AEmitter {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual void VirtualSlot53();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    void AffectPawns();     // name invented

    APawn *PawnsGazes[3];
    FLOAT TimeBaseToCought;
    FLOAT TimeBaseToFaint;
    FLOAT TimeBaseToJamming;
    FLOAT ForceBaseToJamming;
    FVector RefLocation;
    INT iNbPawnsGazes;
};

// Classes of which only the class object is used.
class AMover : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASLaserProjector : public AProjector {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadChaffeGrenade : public ASGadGrenLauncher {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadFragGrenade : public ASGadGrenLauncher {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadSmokeGrenade : public ASGadGrenLauncher {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadFlashBang : public ASGadGrenLauncher {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadFlareLauncher : public ASGadGrenLauncher {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadPhosphoLauncher : public ASGadGrenLauncher {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadMultiPresDetectorLauncher : public ASGadMultiMinesLauncher {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadBackPack : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadGasMask : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class ASGadCamNetwork : public ASGadget {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SHud; only the event the natives send.
class ASHud : public AActor {
public:
    void eventAddMessageToAuxiliaryStack(const FString &Message, INT Time, BYTE prio);
};
// The game's saved state.
class USPersistentData : public UObject {
public:
    UBOOL eventCurLevelIsTutorial(INT &NumTut, INT &NumTeam);
};

// The object that shows the menus; only the slots the natives call are named. Names invented.
class FMenuManager {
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
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void OpenMenu(DWORD Menu);
    virtual void VirtualSlot26();
    virtual void CloseMenu();
};

// The object the game keeps its long-lived objects in. Name invented.
struct FGlobalContext {
    BYTE              unk_0[0x44];
    FMenuManager     *Menus;
    BYTE              unk_48[0x184 - 0x48];
    USPersistentData *PersistentData;
};
extern FGlobalContext *GGlobalContext;

// Whether CallScriptFunc and the events look functions up by name. Name invented.
extern UBOOL GScriptFunctionLookupEnabled;

// The skeletal mesh and the instance that shows it.
class UMesh : public UPrimitive {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    INT MatchRefBone(FName Name);
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
    FRotator GetBoneRotation(DWORD BoneIndex, INT bForce);
};

// The class sizes the packages record.
typedef char SizeOfASPawnAttaque[sizeof(ASPawnAttaque) == 0xba4 ? 1 : -1];
typedef char SizeOfASMines[sizeof(ASMines) == 0x36c ? 1 : -1];
typedef char SizeOfASTriggerLight[sizeof(ASTriggerLight) == 0x32c ? 1 : -1];
typedef char SizeOfASLaserBeam_MineLaser[sizeof(ASLaserBeam_MineLaser) == 0x308 ? 1 : -1];
typedef char SizeOfAEmitter[sizeof(AEmitter) == 0x364 ? 1 : -1];
typedef char SizeOfASMinePiegeSpy[sizeof(ASMinePiegeSpy) == 0x394 ? 1 : -1];
typedef char SizeOfASMinePoison[sizeof(ASMinePoison) == 0x39c ? 1 : -1];
typedef char SizeOfASCamera[sizeof(ASCamera) == 0x3c0 ? 1 : -1];
typedef char SizeOfASLaserTrigger[sizeof(ASLaserTrigger) == 0x388 ? 1 : -1];
typedef char SizeOfASMalfunctionEmitter[sizeof(ASMalfunctionEmitter) == 0x364 ? 1 : -1];
typedef char SizeOfASGadTorche[sizeof(ASGadTorche) == 0x374 ? 1 : -1];
typedef char SizeOfASRJ45Checker[sizeof(ASRJ45Checker) == 0x2fc ? 1 : -1];
typedef char SizeOfASAnimatedMesh[sizeof(ASAnimatedMesh) == 0x32c ? 1 : -1];
typedef char SizeOfASWeaponAttaque[sizeof(ASWeaponAttaque) == 0x3b0 ? 1 : -1];
typedef char SizeOfAProjectile[sizeof(AProjectile) == 0x324 ? 1 : -1];
typedef char SizeOfASProjGrenade[sizeof(ASProjGrenade) == 0x354 ? 1 : -1];
typedef char SizeOfUMaterial[sizeof(UMaterial) == 0x4c ? 1 : -1];
typedef char SizeOfUModifier[sizeof(UModifier) == 0x50 ? 1 : -1];
typedef char SizeOfUTexModifier[sizeof(UTexModifier) == 0x58 ? 1 : -1];
typedef char SizeOfUTexScaler[sizeof(UTexScaler) == 0xa8 ? 1 : -1];
typedef char SizeOfASInteractionManager[sizeof(ASInteractionManager) == 0x340 ? 1 : -1];
typedef char SizeOfASMineProxInteraction[sizeof(ASMineProxInteraction) == 0x364 ? 1 : -1];
typedef char SizeOfASGadGrenLauncher[sizeof(ASGadGrenLauncher) == 0x354 ? 1 : -1];
typedef char SizeOfASGadTazerLauncher[sizeof(ASGadTazerLauncher) == 0x368 ? 1 : -1];
typedef char SizeOfASGadNoiseEmitter[sizeof(ASGadNoiseEmitter) == 0x360 ? 1 : -1];
typedef char SizeOfASSpyBulletLauncher[sizeof(ASSpyBulletLauncher) == 0x368 ? 1 : -1];
typedef char SizeOfASGadStickyCam[sizeof(ASGadStickyCam) == 0x38c ? 1 : -1];
typedef char SizeOfASGadMultiMinesLauncher[sizeof(ASGadMultiMinesLauncher) == 0x428 ? 1 : -1];
typedef char SizeOfASNoiseEmitter[sizeof(ASNoiseEmitter) == 0x394 ? 1 : -1];
typedef char SizeOfASStickyCamEmitter[sizeof(ASStickyCamEmitter) == 0x390 ? 1 : -1];

#endif // VERSUS_SBASE_LAUNCHERS_LAYOUT_H
