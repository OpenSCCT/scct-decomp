// versus_tazer_launcher_layout.h -- what the tazer launcher's shot works with
//
// Member names, types and offsets are those the retail script packages record for each class. Only
// the members the shot reads are declared. A virtual function is named only where it is
// identified, otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it.
#ifndef VERSUS_TAZER_LAUNCHER_LAYOUT_H
#define VERSUS_TAZER_LAUNCHER_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double Value);
extern "C" double __cdecl cos(double Value);
extern "C" double __cdecl atan2(double Y, double X);
#pragma intrinsic(sqrt, cos, atan2)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline DOUBLE appCos(DOUBLE Value) { return cos(Value); }

class UClass;
class UFunction;
class USound;
class ULevel;
class ALevelInfo;
class AActor;
class APawn;
class AController;

// Hardcoded names, by their index in the name table.
enum EName {
#define REGISTER_NAME(Symbol, Index, Flags, Text) NAME_##Symbol = Index,
#include "versus_hardcoded_names.inl"
#undef REGISTER_NAME
};

// An index into the global name table.
struct FName {
    INT Index;

    FName(EName N) : Index(N) {}
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

struct FRotator;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    friend FVector operator^(const FVector &A, const FVector &B)
    {
        return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
    }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FVector SafeNormal() const;
    FRotator Rotation();
};

__declspec(dllimport) extern const FVector GMath_Zero;   // the zero vector

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;
};

// A dynamic array of T.
template<class T> class TArray {
public:
    T  *Data;
    INT ArrayNum;
    INT ArrayMax;

    T &operator()(INT Index) { return Data[Index]; }
    INT Num() const { return ArrayNum; }
};

// Whether the events look functions up by name. Name invented.
extern UBOOL GScriptFunctionLookupEnabled;

struct FStateFrame;

// Core.Object: 0x28 bytes, 22 virtual functions
class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);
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

    INT          Index;
    BYTE         unk_8[0x4];
    FStateFrame *StateFrame;    // set while the object runs state code
    BYTE         unk_10[0x20 - 0x10];
    FName        Name;
    UClass      *Class;

    UClass *GetClass() const { return Class; }
    UObject *FindInStateOrClass(FName InName, INT Global);
    UFunction *FindFunctionChecked(FName InName, INT Global);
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

class UState : public UObject {
public:
    UState    *SuperField;
    BYTE       unk_2c[0x80 - 0x2c];
    FFieldHash FieldHash;
};

enum { CLASS_IsAUFunction = 0x80000 };  // name invented

class UClass : public UState {
public:
    DWORD ClassCastFlags;
    BYTE  unk_8c[0x114 - 0x8c];
};

// The state of one executing script function.
struct FFrame {
    void    *VTable;
    UObject *Node;              // the function or state being executed
    UObject *Object;            // the object it executes on
    BYTE    *Code;              // next bytecode to read
    BYTE    *Locals;
};

// The frame of an object that runs state code.
struct FStateFrame : public FFrame {
    BYTE    unk_14[0x4];
    UState *StateNode;
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    INT MatchRefBone(FName Bone);
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

// Engine.Actor: 0x2f8 bytes, 78 virtual functions
class AActor : public UObject {
public:
    // Spawns an actor for this one and gives it a tag. Name invented.
    AActor *SpawnTagged(UClass *SpawnClass, AActor *SpawnOwner, FName SpawnTag,
                        FVector SpawnLocation, FRotator SpawnRotation);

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

    BYTE           unk_28[0x80 - 0x28];
    FVector        Location;
    BYTE           unk_8c[0x104 - 0x8c];
    AActor        *Owner;
    BYTE           unk_108[0x194 - 0x108];
    APawn         *Instigator;
    BYTE           unk_198[0x1a0 - 0x198];
    ALevelInfo    *Level;
    ULevel        *XLevel;
    BYTE           unk_1a8[0x1bc - 0x1a8];
    UMesh         *Mesh;
    BYTE           unk_1c0[0x1d4 - 0x1c0];
    UMeshInstance *MeshInstance;
    BYTE           unk_1d8[0x26c - 0x1d8];
    FLOAT          CollisionHeight;
    BYTE           unk_270[0x2bc - 0x270];
    FName          Tag;
    BYTE           unk_2c0[0x2f8 - 0x2c0];

    ULevel *GetLevel() const { return XLevel; }
};

// Engine.LevelInfo, declared here up to ControllerList
class ALevelInfo : public AActor {
public:
    BYTE         unk_2f8[0x510 - 0x2f8];
    AController *ControllerList;
};

// Engine.Pawn: 0x4b0 bytes
class APawn : public AActor {
public:
    BYTE         unk_2f8[0x38c - 0x2f8];
    AController *Controller;
    BYTE         unk_390[0x40c - 0x390];
    INT          Health;
    BYTE         unk_410[0x4a8 - 0x410];
    BITFIELD     initSlowReplication : 1;
    BITFIELD     bJustLanded : 1;
    BITFIELD     bIsWalking : 1;
    BITFIELD     bWarping : 1;
    BITFIELD     bWantsToCrouch : 1;
    BITFIELD     bIsCrouched : 1;
    BYTE         unk_4ac[0x4b0 - 0x4ac];
};

// SBase.SWeapon; only what it shares with every actor is used
class ASWeapon : public AActor {
};

// SBase.SBasePawn: 0xb60 bytes, declared here up to the flags at 0xaf0
class ASBasePawn : public APawn {
public:
    BYTE        unk_4b0[0x630 - 0x4b0];
    ASBasePawn *m_AttackedBy;
    BYTE        unk_634[0xa84 - 0x634];
    ASWeapon   *MyWeapon;
    BYTE        unk_a88[0xaf0 - 0xa88];
    BITFIELD    bReadyForShortLadder : 1;
    BITFIELD    bReadyForHoistClimb : 1;
    BITFIELD    bCanBeGrabbed : 1;
    BITFIELD    bForceSpied : 1;
    BITFIELD    bQuickGadgetHasBegun : 1;
    BITFIELD    replicateGadgets : 1;
    BITFIELD    bStickyShocking : 1;
    BITFIELD    bGogglesUp : 1;
    BITFIELD    bUsingCamNetwork : 1;
    BITFIELD    bCanBeTerminated : 1;
    BITFIELD    bStickyShockedInTheHead : 1;
    BITFIELD    bReverseRM : 1;
    BITFIELD    bUseAdditionnalPhysicsForRepos : 1;
    BITFIELD    bServerControlsRepos : 1;
    BITFIELD    bLyingOnGround : 1;
};

// SBase.SPAWNDEFENSE
class ASPAWNDEFENSE : public ASBasePawn {
};

// Engine.Controller: 0x3c4 bytes, declared here up to nextController
class AController : public AActor {
public:
    virtual void CheckHearSound(AActor *SoundMaker, INT Id, USound *Sound,
                                const FVector &Parameters, FLOAT Radius, UBOOL bAttenuate,
                                UBOOL bUnused);

    BYTE         unk_2f8[0x310 - 0x2f8];
    BITFIELD     bIsPlayer : 1;
    BYTE         unk_314[0x324 - 0x314];
    AController *nextController;
};

// SBase.SPlayerController
class ASPlayerController : public AController {
public:
    void eventForceRotateTo(FRotator Rot, INT Side, INT Step);
};

// SBase.STazerEmitter: 0x308 bytes
class ASTazerEmitter : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASPAWNDEFENSE *PawnOwner;
    ASBasePawn    *PawnTarget;
    FLOAT          LaserLenghtWithoutPawn;
    FLOAT          fDefaultLength;
};

// SBase.SGadTazerLauncher: 0x368 bytes
class ASGadTazerLauncher : public AActor {
public:
    void execUseBulletSet(FFrame &Stack, void *const Result);
    void eventDamagePawn(APawn *Touched, APawn *PawnDef, FVector HitLocation, FVector StartTrace,
                         INT PillTag);

    BYTE    unk_2f8[0x350 - 0x2f8];
    USound *FireSound;
    UClass *ImpactEffect;
    UClass *ImpactEffectMetal;
    FLOAT   fBulletRange;
    FLOAT   fBulletAngle;
    BYTE    MyDamageType;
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
    INT           unk_30;
    INT           unk_34;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

// Engine.Level
class ULevel : public UObject {
public:
    AActor *SpawnActor(UClass *Class, FName InName, const FVector &Location,
                       const FRotator &Rotation, AActor *Template, UBOOL bNoCollisionFail,
                       UBOOL bRemoteOwned, AActor *Owner, APawn *Instigator);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);

    BYTE             unk_28[0x5c - 0x28];
    TArray<AActor *> DynamicActors;     // name invented
};

typedef char OffsetOfPawnFlags[sizeof(ASBasePawn) == 0xaf4 ? 1 : -1];
typedef char SizeOfTazerLauncher[sizeof(ASGadTazerLauncher) == 0x368 ? 1 : -1];
typedef char SizeOfTazerEmitter[sizeof(ASTazerEmitter) == 0x308 ? 1 : -1];

#endif // VERSUS_TAZER_LAUNCHER_LAYOUT_H
