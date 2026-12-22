// versus_server_move_layout.h -- the parts of the player controller, its pawn and the level that the
// server uses while it takes a client's movement
//
// Member names, types and offsets are those the retail script packages record. Everything the
// movement code does not touch is left out as an unk_ range. The header stands alone: never include
// another layout header beside it.
#ifndef VERSUS_SERVER_MOVE_LAYOUT_H
#define VERSUS_SERVER_MOVE_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

class UObject;
class UFunction;
class UStruct;
struct FFrame;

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

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    UBOOL IsZero() const;
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result);

    BYTE unk_4[0x28 - 0x4];

    UFunction *FindFunctionChecked(FName InName, INT Global);
};

// Executes the bytecode of one script function.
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

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Actor.EPhysics
enum EPhysics {
    PHYS_None, PHYS_Walking, PHYS_Falling, PHYS_Rotating, PHYS_Projectile, PHYS_RootMotion,
    PHYS_OnPipe, PHYS_Linear, PHYS_OnVerticalPlane, PHYS_Ledge, PHYS_Vandamme,
    PHYS_Repositionnal, PHYS_FollowParent,
    PHYS_OnLadder, PHYS_OnPipeH, PHYS_MovingBrush, PHYS_Flying
};

class ALevelInfo;
class ULevel;
class APawn;
class ASBasePawn;

class AActor : public UObject {
public:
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
    virtual void performPhysics(FLOAT DeltaTime);

    BYTE        unk_28[0x80 - 0x28];
    FVector     Location;
    FVector     Velocity;
    FVector     Acceleration;
    BYTE        unk_a4[0x108 - 0xa4];
    AActor     *Base;
    BYTE        unk_10c[0x1a0 - 0x10c];
    ALevelInfo *Level;
    ULevel     *XLevel;
    BYTE        unk_1a8[0x2d8 - 0x1a8];
    BYTE        Physics;
    BYTE        unk_2d9[0x2f4 - 0x2d9];
    BITFIELD    unk_2f4 : 14;
    BITFIELD    bIsAMover : 1;
};

class APawn : public AActor {
public:
    BYTE unk_2f8[0x40c - 0x2f8];
    INT  Health;
    BYTE unk_410[0x4b0 - 0x410];
};

class ASBasePawn : public APawn {
public:
    BYTE  unk_4b0[0x6d8 - 0x4b0];
    FLOAT ZCDecal[16];
    BYTE  unk_718[0xa54 - 0x718];
    INT   iYawPitchFromView;
    BYTE  unk_a58[0xab2 - 0xa58];
    BYTE  ZoneConfig;
};

class ALevelInfo : public AActor {
public:
    BYTE   unk_2f8[0x3b0 - 0x2f8];
    FLOAT  TimeSeconds;
    BYTE   unk_3b4[0x410 - 0x3b4];
    AActor *Pauser;
};

class UPlayer : public UObject {
public:
    BYTE unk_28[0x44 - 0x28];
    INT  CurrentNetSpeed;
};

class ASPlayerController : public AActor {
public:
    void execMyServerMoveWithPCRot(FFrame &Stack, RESULT_DECL);
    void MoveOnServer(BYTE bNewJump, FLOAT DeltaTime, FVector NewAccel);  // name invented
    void eventScriptMyShortClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
                                                FLOAT ClientLocY, FLOAT ClientLocZ,
                                                AActor *ClientBase);
    void eventScriptMyClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX, FLOAT ClientLocY,
                                           FLOAT ClientLocZ, FLOAT ClientVelX, FLOAT ClientVelY,
                                           FLOAT ClientVelZ, AActor *ClientBase);
    void eventReinitPawnBecauseOfDivergences();
    void eventScriptMyProcessMove(FLOAT DeltaTime, FVector newAccel)
    {
        struct {
            FLOAT DeltaTime;
            FVector newAccel;
        } Parms;
        Parms.DeltaTime = DeltaTime;
        Parms.newAccel = newAccel;
        ProcessEvent(FindFunctionChecked(NAME_ScriptMyProcessMove, 0), &Parms, 0);
    }

    BYTE        unk_2f8[0x2fc - 0x2f8];
    APawn      *Pawn;
    BYTE        unk_300[0x4a4 - 0x300];
    UPlayer    *Player;
    FLOAT       MaxResponseTime;
    BYTE        unk_4ac[0x534 - 0x4ac];
    FLOAT       CurrentTimeStamp;
    FLOAT       LastUpdateTime;
    FLOAT       ServerTimeStamp;
    FLOAT       TimeMargin;
    FLOAT       ClientUpdateTime;
    FLOAT       MaxTimeMargin;
    BYTE        unk_54c[0x5f0 - 0x54c];
    BITFIELD    unk_5f0 : 2;
    BITFIELD    bPressedJump : 1;
    BYTE        unk_5f4[0x774 - 0x5f4];
    ASBasePawn *SBPawn;
    BYTE        unk_778[0x994 - 0x778];
    FLOAT       fLastTimePhysicsChecked;
    BYTE        unk_998[0xc38 - 0x998];
    BITFIELD    unk_c38 : 9;
    BITFIELD    bWaitingForReinit : 1;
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

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest, UBOOL bIgnorePawns, UBOOL bIgnoreBases,
                    UBOOL bNoFail, UBOOL bExtra);
};

typedef char OffsetOfZoneConfig[(INT)&((ASBasePawn *)0)->ZoneConfig == 0xab2 ? 1 : -1];
typedef char OffsetOfPauser[(INT)&((ALevelInfo *)0)->Pauser == 0x410 ? 1 : -1];
typedef char OffsetOfPhysicsChecked[
    (INT)&((ASPlayerController *)0)->fLastTimePhysicsChecked == 0x994 ? 1 : -1];
typedef char SizeOfASPlayerController[sizeof(ASPlayerController) == 0xc3c ? 1 : -1];

#endif // VERSUS_SERVER_MOVE_LAYOUT_H
