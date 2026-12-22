// versus_splayer_wall_jump_layout.h -- what the check for a jump between two walls works with
//
// Member names, types and offsets are those the retail script packages record for each class.
// Everything else keeps its offset or slot as its name. The header stands alone: never include
// another layout of these classes beside it.
#ifndef VERSUS_SPLAYER_WALL_JUMP_LAYOUT_H
#define VERSUS_SPLAYER_WALL_JUMP_LAYOUT_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return ((FLOAT)sqrt(Value)); }

class UObject;
class UClass;
class UProperty;
class AActor;
class ULevel;
struct FFrame;

#define RESULT_DECL void *const Result

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];       // indexed by bytecode token

// What the last variable expression addressed.
extern BYTE      *GPropAddr;
extern UObject   *GPropObject;
extern UProperty *GProperty;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
    FVector SafeNormal() const;
};

extern const FVector &GMath_Zero;

template<class T> class TArray {
public:
    T   *Data;
    INT  ArrayNum;
    INT  ArrayMax;

    T &operator()(INT Index) { return Data[Index]; }
};

// Core.Object
class UObject {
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
    virtual void NetDirty(UProperty *Property);

    BYTE    unk_4[0x24 - 0x4];
    UClass *Class;

    UClass *GetClass() const { return Class; }
};

class UClass : public UObject {
public:
    BYTE         unk_28[0xac - 0x28];
    TArray<BYTE> Defaults;      // the shipped editor asserts Defaults.Num() before it is indexed

    UObject *GetDefaultObject() { return (UObject *)&Defaults(0); }
    AActor *GetDefaultActor();
};

// The state of one executing script function.
struct FFrame {
    void    *VTable;
    void    *Node;              // the function or state being executed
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
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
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

// Engine.Material, as far as the traces need it.
class UMaterial : public UObject {
public:
    BYTE unk_28[0x34 - 0x28];
    INT  bNoSplitJump;
};

// Engine.Actor
class AActor : public UObject {
public:
    BYTE    unk_28[0x80 - 0x28];
    FVector Location;           // +0x80
    BYTE    unk_8c[0xbc - 0x8c];
    FVector PrePivot;           // +0xbc
    BYTE    unk_c8[0x1a0 - 0xc8];
    AActor *Level;              // +0x1a0
    ULevel *XLevel;             // +0x1a4
    BYTE    unk_1a8[0x268 - 0x1a8];
    FLOAT   CollisionRadius;    // +0x268
    FLOAT   CollisionHeight;    // +0x26c
    BYTE    unk_270[0x2d8 - 0x270];
    BYTE    Physics;            // +0x2d8

    ULevel *GetLevel() const { return XLevel; }
};

inline AActor *UClass::GetDefaultActor() { return (AActor *)GetDefaultObject(); }

// Engine.Pawn: this check uses only what it has from the actor.
class APawn : public AActor {
};

// SBase.SBasePawn
class ASBasePawn : public APawn {
public:
    BYTE    unk_2dc[0x5b0 - 0x2dc];
    FVector vVandammePos;       // +0x5b0
    BYTE    unk_5bc[0xa44 - 0x5bc];
    INT     nJumpNumber;        // +0xa44
};

// SBase.SPlayerController
class ASPlayerController : public AActor {
public:
    void execCheckWallJump(FFrame &Stack, RESULT_DECL);
    INT TraceWall(FVector &HitLocation, FVector &HitNormal, const FVector &End,
                  const FVector &Start);        // 0x1a57e0, name invented
    INT FindWall(FVector &Direction);           // 0x1a5910, name invented

    BYTE        unk_2dc[0x2fc - 0x2dc];
    APawn      *Pawn;           // +0x2fc
    BYTE        unk_300[0x774 - 0x300];
    ASBasePawn *SBPawn;         // +0x774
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
    UMaterial    *Material;
    INT           unk_30;
    INT           unk_34;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0)
        : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
          Time(InTime), Item(-1), Material(0), unk_34(0)
    {}
};

class ULevel {
public:
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

#endif // VERSUS_SPLAYER_WALL_JUMP_LAYOUT_H
