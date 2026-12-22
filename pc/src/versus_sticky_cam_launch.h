// versus_sticky_cam_launch.h -- what the sticky camera launcher works with
//
// Member names, types and offsets are those the retail script packages record for each class. Only
// the members the launcher reads are declared. A virtual function is named only where it is
// identified, otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it.
#ifndef VERSUS_STICKY_CAM_LAUNCH_H
#define VERSUS_STICKY_CAM_LAUNCH_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double Value);
extern "C" double __cdecl atan2(double Y, double X);
#pragma intrinsic(sqrt, atan2)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }

class AActor;
class UClass;
class UFunction;
class UMeshInstance;
class UObject;
class USound;
struct FFrame;
struct FRotator;

#define RESULT_DECL void *const Result

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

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

    FName(EName N) : Index(N) {}
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FRotator Rotation();
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FVector Vector();
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
    FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY, const FVector &InZ)
        : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ) {}
    FCoords &operator*=(const FCoords &Other);
    FCoords &operator/=(const FRotator &Rot);
    FCoords operator/(const FRotator &Rot) const;
};

struct FGlobalMath {
    FCoords UnitCoords;

    void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos);
};
extern FGlobalMath GMath;
extern const FVector &GMath_Zero;       // the zero vector
extern const FVector &GMath_UnitZ;      // (0, 0, 1)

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

    BYTE    unk_4[0x24 - 0x4];
    UClass *Class;

    UBOOL IsA(UClass *SomeBase) const;
    UFunction *FindFunctionChecked(FName InName, INT Global);
};

class UClass : public UObject {
public:
    BYTE  unk_28[0x10c - 0x28];
    DWORD Prime;                // name invented
    DWORD PrimeProduct;         // name invented
};

// The state of one executing script function.
struct FFrame {
    void    *VTable;
    UObject *Node;              // the function or state being executed
    UObject *Object;            // the object it executes on
    BYTE    *Code;              // next bytecode to read

    // Executes one bytecode expression and stores its value in Result.
    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Engine.Material, declared here up to bNoStickyCam
class UMaterial : public UObject {
public:
    BYTE unk_28[0x38 - 0x28];
    INT  bNoStickyCam;
};

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *InOwner);
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    INT FindBoneIndex(FName BoneName);
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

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

class UEngine : public UObject {
public:
    BYTE             unk_28[0x34 - 0x28];
    UAudioSubsystem *Audio;
};

// What a trace hit.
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

    FCheckResult() : Material(0), unk_30(0), bNonBlocking(0) {}
    FCheckResult *GetNext() const { return Next; }
};

// Engine.Level
class ULevel : public UObject {
public:
    BYTE     unk_28[0xf0 - 0x28];
    UEngine *Engine;

    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

class ALevelInfo;

// Engine.Actor: 0x2f8 bytes
class AActor : public UObject {
public:
    BYTE           unk_28[0x80 - 0x28];
    FVector        Location;
    BYTE           unk_8c[0x104 - 0x8c];
    AActor        *Owner;
    BYTE           unk_108[0x1a0 - 0x108];
    ALevelInfo    *Level;
    ULevel        *XLevel;
    BYTE           unk_1a8[0x1bc - 0x1a8];
    UMesh         *Mesh;
    BYTE           unk_1c0[0x1d4 - 0x1c0];
    UMeshInstance *MeshInstance;
    BYTE           unk_1d8[0x2e8 - 0x1d8];
    BITFIELD       bMustInitNetChannels : 1;
    BITFIELD       bPerPixelLight : 1;
    BITFIELD       bSpecialLit : 1;
    BITFIELD       bActorShadows : 1;
    BITFIELD       bCorona : 1;
    BITFIELD       bLightingVisibility : 1;
    BITFIELD       bTorchLightHack : 1;
    BITFIELD       bUseDynamicLights : 1;
    BITFIELD       bLightChanged : 1;
    BITFIELD       bAffectOwnZoneOnly : 1;
    BITFIELD       bSideFadeEffect : 1;
    BITFIELD       bStatic : 1;
    BITFIELD       bHidden : 1;
    BITFIELD       bHideInNormalVision : 1;
    BITFIELD       bNoDelete : 1;
    BITFIELD       bDeleteMe : 1;
    BITFIELD       bTicked : 1;
    BITFIELD       bDynamicLight : 1;
    BITFIELD       bTimerLoop : 1;
    BITFIELD       bOnlyOwnerSee : 1;
    BITFIELD       bHighDetail : 1;
    BITFIELD       bSuperHighDetail : 1;
    BITFIELD       bOnlyDrawIfAttached : 1;
    BITFIELD       bStasis : 1;
    BITFIELD       bWorldGeometry : 1;
    BYTE           unk_2ec[0x2f8 - 0x2ec];

    ULevel *GetLevel() const { return XLevel; }
};

// Engine.LevelInfo, declared here up to TimeSeconds
class ALevelInfo : public AActor {
public:
    BYTE  unk_2f8[0x3b0 - 0x2f8];
    FLOAT TimeSeconds;
};

class ABlockingVolume : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ASLaserProjector : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ASBasicGamePlayObject : public AActor {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL eventAcceptStickableGPO();
};

// SBase.SBasePawn, declared here up to WeaponLoaded
class ASBasePawn : public AActor {
public:
    BYTE    unk_2f8[0xa84 - 0x2f8];
    AActor *MyWeapon;
    BYTE    unk_a88[0xab4 - 0xa88];
    BYTE    WeaponLoaded;
};

// SBase.SGadget: 0x350 bytes
class ASGadget : public AActor {
public:
    BYTE      unk_2f8[0x330 - 0x2f8];
    INT       Charge;
    BYTE      unk_334[0x33c - 0x334];
    FLOAT     RefireRate;
    FLOAT     LastUsed;
    BYTE      unk_344[0x348 - 0x344];
    USound   *SND_EmptyCharge;
    BYTE      unk_34c[0x350 - 0x34c];
};

// SBase.SGadStickyCam: 0x38c bytes
class ASGadStickyCam : public ASGadget {
public:
    UClass *StickyCamClass;
    FLOAT   MaxLaunchDist;
    BYTE    unk_358[0x380 - 0x358];
    INT     iNbSmokeChargeForCurrentSticky;
    INT     iCanUse[2];

    void execUseStickyCam(FFrame &Stack, RESULT_DECL);
    void eventSpawnCam(UClass *CamClass, ASBasePawn *P, FVector Loc, FRotator Rot,
                       INT NbGasCharge, AActor *HitActor);
};

// The game's saved state.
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

typedef char OffsetOfWeaponLoaded[sizeof(ASBasePawn) == 0xab8 ? 1 : -1];
typedef char SizeOfASGadStickyCam[sizeof(ASGadStickyCam) == 0x38c ? 1 : -1];

#endif // VERSUS_STICKY_CAM_LAUNCH_H
