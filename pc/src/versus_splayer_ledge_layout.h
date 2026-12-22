// versus_splayer_ledge_layout.h -- what the player controller's ledge check works with
//
// Member names, types and offsets are those the retail script packages record for each class. Only
// the members the check reads are declared. A virtual function is named only where it is
// identified, otherwise by its slot. The header stands alone: never include unreal_object.h or
// unreal_actor.h beside it. The names of the element class and of its members are invented.
#ifndef VERSUS_SPLAYER_LEDGE_LAYOUT_H
#define VERSUS_SPLAYER_LEDGE_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return ((FLOAT)sqrt(Value)); }

class UFunction;
class ULevel;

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

struct FCoords;
struct FVector;

// Written in assembly (0x40ab0).
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared2D() const { return X * X + Y * Y; }
    UBOOL Normalize();
    FVector SafeNormal() const;
    FVector TransformVectorBy(const FCoords &Coords) const
    {
        FVector Temp;
        ASMTransformVector(Coords, *this, Temp);
        return Temp;
    }
};

// Retail calls this body (0x4f7a0) from functions whose loads around the call show that the
// compiler had it at hand, as for an inline function it chose not to expand.
__declspec(noinline) inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FVector Vector();
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords &operator/=(const FRotator &Rot);
    FCoords operator/(const FRotator &Rot) const { return FCoords(*this) /= Rot; }
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;
__declspec(dllimport) extern const FVector GMath_Zero;   // the zero vector

inline FVector FRotator::Vector() { return (GMath.UnitCoords / *this).XAxis; }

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

    BYTE unk_4[0x28 - 0x4];

    UFunction *FindFunctionChecked(FName InName, INT Global);
};

// Engine.Actor: 0x2f8 bytes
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
    virtual FCoords ToLocal() const;

    BYTE     unk_28[0x80 - 0x28];
    FVector  Location;
    FVector  Velocity;
    BYTE     unk_98[0xe0 - 0x98];
    FRotator Rotation;
    BYTE     unk_ec[0x1a4 - 0xec];
    ULevel  *XLevel;
    BYTE     unk_1a8[0x268 - 0x1a8];
    FLOAT    CollisionRadius;
    FLOAT    CollisionHeight;
    BYTE     unk_270[0x2d8 - 0x270];
    BYTE     Physics;
    BYTE     unk_2d9[0x2f8 - 0x2d9];

    ULevel *GetLevel() const { return XLevel; }
};

// Engine.Pawn: 0x4b0 bytes
class APawn : public AActor {
public:
    BYTE     unk_2f8[0x400 - 0x2f8];
    FLOAT    CrouchHeight;
    BYTE     unk_404[0x4a8 - 0x404];
    BITFIELD initSlowReplication : 1;
    BITFIELD bJustLanded : 1;
    BITFIELD bIsWalking : 1;
    BITFIELD bWarping : 1;
    BITFIELD bWantsToCrouch : 1;
    BITFIELD bIsCrouched : 1;
    BYTE     unk_4ac[0x4b0 - 0x4ac];
};

// SBase.SBasePawn: 0xb60 bytes, declared here up to ZoneConfig
class ASBasePawn : public APawn {
public:
    BYTE    unk_4b0[0x4f0 - 0x4b0];
    FVector m_LedgeGrabArmsZone;
    BYTE    unk_4fc[0x6d8 - 0x4fc];
    FLOAT   ZCDecal[16];
    BYTE    unk_718[0xab2 - 0x718];
    BYTE    ZoneConfig;
};

class FGeometricElement;

// SBase.SPlayerController: 0xc70 bytes, declared here up to the flags at 0xc3c
class ASPlayerController : public AActor {
public:
    // The arms found a ledge. Name invented.
    UBOOL CheckLedge(FGeometricElement *Element, FGeometricElement *Second);
    void eventLedge();
    void eventWaistLedge(UBOOL bStanding);      // the parameter's name is invented
    void eventAutoFeetLedge();

    BYTE        unk_2f8[0x2fc - 0x2f8];
    APawn      *Pawn;
    BYTE        unk_300[0x774 - 0x300];
    ASBasePawn *SBPawn;
    BYTE        unk_778[0xc3c - 0x778];
    BITFIELD    bRemindDrawWeapon : 1;
    BITFIELD    bBlockControlForJump : 1;
    BITFIELD    bUsingNow : 1;
    BITFIELD    bTeamVoiceChatState : 1;
    BITFIELD    btoCought : 1;
    BITFIELD    bTestBackFeetGrab : 1;
};

// The value of Engine.Actor.EPhysics the check uses.
enum { PHYS_Walking = 1 };

// A ledge, ladder, pipe or the like, as the level's geometry index keeps it.
class FGeometricElement {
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
    virtual void Project(FVector &Closest, FVector &Direction, const FVector &Point);
    virtual void GetEnds(FVector &First, FVector &Second);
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
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

typedef char OffsetOfZoneConfig[sizeof(ASBasePawn) == 0xab4 ? 1 : -1];
typedef char OffsetOfFlags[sizeof(ASPlayerController) == 0xc40 ? 1 : -1];

#endif // VERSUS_SPLAYER_LEDGE_LAYOUT_H
