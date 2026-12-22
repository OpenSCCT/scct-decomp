// versus_pawn_fall_step.h -- the actor, pawn and level members APawn::physFalling uses
//
// Member names and offsets are those the retail script packages record. The header stands alone:
// never include another actor layout beside it.
#ifndef VERSUS_PAWN_FALL_STEP_H
#define VERSUS_PAWN_FALL_STEP_H

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned __int64 QWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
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
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size2D() const { return appSqrt(X * X + Y * Y); }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FVector SafeNormal() const;
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

extern const FVector &GMath_Zero;           // the zero vector

enum EName {
    NAME_PROBEMIN       = 300,
    NAME_ModifyVelocity = 338,
    NAME_PROBEMAX       = 364,
    NAME_NotifyJumpApex = 3654
};

class FName {
public:
    INT Index;

    FName(EName N) : Index(N) {}
};

#pragma pack(push, 4)
// The frame of an object that runs state code.
struct FStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;                        // +0x1c
};
#pragma pack(pop)

class UFunction;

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

    BYTE         unk_4[0xc - 0x4];
    FStateFrame *StateFrame;                // +0x0c, set while the object runs state code
    BYTE         unk_10[0x28 - 0x10];

    UFunction *FindFunctionChecked(FName InName, INT Global);
    UBOOL IsProbing(FName ProbeName) const
    {
        return ProbeName.Index < NAME_PROBEMIN || ProbeName.Index >= NAME_PROBEMAX || !StateFrame
            || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_PROBEMIN)));
    }
};

class AActor;
class ULevel;

// The result of a trace against the level.
struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    void         *Primitive;
    FLOAT         Time;
    INT           Item;
    void         *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult() {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0)
        : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
          Time(InTime), Item(-1), Material(0), bNonBlocking(0)
    {
    }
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
    virtual void processHitWall(FVector &HitNormal, AActor *HitActor);
    virtual void processLanded(const FVector &HitNormal, AActor *HitActor, FLOAT RemainingTime,
                               INT Iterations);
    virtual void physFalling(FLOAT DeltaTime, INT Iterations);

    BYTE     unk_28[0x80 - 0x28];
    FVector  Location;                      // +0x80
    FVector  Velocity;                      // +0x8c
    FVector  Acceleration;                  // +0x98
    BYTE     unk_a4[0xe0 - 0xa4];
    FRotator Rotation;                      // +0xe0
    BYTE     unk_ec[0x1a4 - 0xec];
    ULevel  *XLevel;                        // +0x1a4
    BYTE     unk_1a8[0x268 - 0x1a8];
    FLOAT    CollisionRadius;               // +0x268
    FLOAT    CollisionHeight;               // +0x26c
    BYTE     unk_270[0x2e8 - 0x270];
    BITFIELD unk_2e8_0 : 15;                // +0x2e8
    BITFIELD bDeleteMe : 1;
    BITFIELD unk_2e8_16 : 16;
    BITFIELD unk_2ec;
    BITFIELD unk_2f0_0 : 30;                // +0x2f0
    BITFIELD bJustTeleported : 1;
    BITFIELD unk_2f0_31 : 1;
    BITFIELD unk_2f4;

    ULevel *GetLevel() const { return XLevel; }
    // No evidence is recorded for the name TwoWallAdjust.
    void TwoWallAdjust(const FVector &DesiredDir, FVector &Delta, const FVector &HitNormal,
                       const FVector &OldHitNormal, FLOAT HitTime);
    // The script event at 0x12f5c0.
    void eventModifyVelocity(FLOAT DeltaTime, FVector OldVelocity)
    {
        struct FModifyVelocityParms {
            FLOAT   DeltaTime;
            FVector OldVelocity;
        } Parms;
        if (IsProbing(NAME_ModifyVelocity)) {
            Parms.DeltaTime = DeltaTime;
            Parms.OldVelocity = OldVelocity;
            ProcessEvent(FindFunctionChecked(NAME_ModifyVelocity, 0), &Parms, 0);
        }
    }
};

class AController : public AActor {
public:
    BYTE     unk_2f8[0x310 - 0x2f8];
    BITFIELD unk_310_0 : 9;                 // +0x310
    BITFIELD bNotifyApex : 1;
    BITFIELD unk_310_10 : 1;
    BITFIELD bJumpOverWall : 1;

    void eventNotifyJumpApex() { ProcessEvent(FindFunctionChecked(NAME_NotifyJumpApex, 0), 0, 0); }
};

class APawn : public AActor {
public:
    virtual void physFalling(FLOAT DeltaTime, INT Iterations);

    FVector      ConstantAcceleration;      // +0x2f8
    BYTE         unk_304[0x38c - 0x304];
    AController *Controller;                // +0x38c
    BYTE         unk_390[0x3cc - 0x390];
    FLOAT        GroundSpeed;               // +0x3cc
    BYTE         unk_3d0[0x3d8 - 0x3d0];
    FLOAT        AccelRate;                 // +0x3d8
    FLOAT        JumpZ;                     // +0x3dc
    FLOAT        AirControl;                // +0x3e0
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

#endif // VERSUS_PAWN_FALL_STEP_H
