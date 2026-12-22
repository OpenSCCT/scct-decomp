// versus_client_move_layout.h -- the parts of the player controller, its pawn and the level that the
// client uses while it moves the player and tells the server
//
// Member names, types and offsets are those the retail script packages record. Everything the
// movement code does not touch is left out as an unk_ range. The header stands alone: never include
// another layout header beside it.
#ifndef VERSUS_CLIENT_MOVE_LAYOUT_H
#define VERSUS_CLIENT_MOVE_LAYOUT_H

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

template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const;
    FVector operator*(FLOAT Scale) const;
    FVector operator/(FLOAT Scale) const;
    friend FVector operator*(FLOAT Scale, const FVector &V);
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
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Actor.EPhysics
enum EPhysics { PHYS_None };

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

    BYTE        unk_28[0x8c - 0x28];
    FVector     Velocity;
    FVector     Acceleration;
    BYTE        unk_a4[0x1a0 - 0xa4];
    ALevelInfo *Level;
    ULevel     *XLevel;
    BYTE        unk_1a8[0x2d8 - 0x1a8];
    BYTE        Physics;
    BYTE        unk_2d9[0x2f8 - 0x2d9];

    ULevel *GetLevel() const { return XLevel; }
};

class APawn : public AActor {
public:
    BYTE unk_2f8[0x4b0 - 0x2f8];
};

class ASBasePawn : public APawn {
public:
    BYTE     unk_4b0[0xab2 - 0x4b0];
    BYTE     ZoneConfig;
    BYTE     unk_ab3[0xaf0 - 0xab3];
    BITFIELD unk_af0 : 16;
    BITFIELD bActionsSendByServerMove : 1;
};

class ALevelInfo : public AActor {
public:
    BYTE  unk_2f8[0x3b0 - 0x2f8];
    FLOAT TimeSeconds;
};

class ASPlayerController : public AActor {
public:
    void execMyReplicateMove(FFrame &Stack, RESULT_DECL);
    void MoveOnServer(FLOAT DeltaTime, BYTE bNewJump, FVector NewAccel);  // name invented
    void SendMove(FLOAT TimeStamp, FLOAT DeltaTime, FVector &InAccel, FVector Velocity,
                  BYTE DiversInfos);                                      // name invented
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
    BYTE        unk_300[0x5f0 - 0x300];
    BITFIELD    unk_5f0 : 2;
    BITFIELD    bPressedJump : 1;
    BYTE        unk_5f4[0x774 - 0x5f4];
    ASBasePawn *SBPawn;
    BYTE        unk_778[0x780 - 0x778];
    BYTE        SPawnType;
    BYTE        unk_781[0x940 - 0x781];
    FVector     vPendingAccel;
    BYTE        unk_94c[0x9b4 - 0x94c];
    FLOAT       fPendingDeltaTime;
    BYTE        unk_9b8[0xb2c - 0x9b8];
    FLOAT       fTimeWhenHit;
    FLOAT       AdrenalineTime;
    BYTE        unk_b34[0xb70 - 0xb34];
    FLOAT       fLeftTimeForSecondPhysics;
    BYTE        unk_b74[0xc30 - 0xb74];
    BYTE        ePendingPhysics;
    BYTE        PendingDiversInfo;
    BYTE        unk_c32[0xc38 - 0xc32];
    BITFIELD    unk_c38 : 12;
    BITFIELD    bIsCharging : 1;
    BITFIELD    unk_c39 : 19;
    BITFIELD    unk_c3c : 22;
    BITFIELD    bPhysicsChangeWithinPhysics : 1;
};

class UNetDriver;

class UNetConnection : public UObject {
public:
    BYTE        unk_28[0x68 - 0x28];
    UNetDriver *Driver;
    BYTE        unk_6c[0xb8 - 0x6c];
    INT         QueuedBits;           // name invented
};

class UNetDriver : public UObject {
public:
    BYTE            unk_28[0x38 - 0x28];
    UNetConnection *ServerConnection;
    BYTE            unk_3c[0xf8 - 0x3c];
    INT             MaxQueuedBits;    // name invented
};

class ULevel : public UObject {
public:
    BYTE        unk_28[0xec - 0x28];
    UNetDriver *NetDriver;
};

typedef char OffsetOfActionsWord[sizeof(ASBasePawn) == 0xaf4 ? 1 : -1];
typedef char OffsetOfPendingPhysics[
    (INT)&((ASPlayerController *)0)->ePendingPhysics == 0xc30 ? 1 : -1];
typedef char SizeOfASPlayerController[sizeof(ASPlayerController) == 0xc40 ? 1 : -1];

#endif // VERSUS_CLIENT_MOVE_LAYOUT_H
