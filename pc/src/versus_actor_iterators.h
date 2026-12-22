// versus_actor_iterators.h -- declarations for the actor iterators of the script (Versus)
//
// Member offsets are those the iterator natives use; member names come from the script class
// index, the native registration table and the functions' own roles.
#ifndef VERSUS_ACTOR_ITERATORS_H
#define VERSUS_ACTOR_ITERATORS_H

typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;

#define NULL 0
#define RESULT_DECL void *const Result
#define MAX_SIMPLE_RETURN_VALUE_SIZE 32

enum EExprToken {
    EX_IteratorPop  = 0x30,
    EX_IteratorNext = 0x31,
};

enum ETraceFlags {
    TRACE_Actors       = 0x9f,      // name invented: what TraceActors looks for
    TRACE_World        = 0x86,
    TRACE_VisibleWorld = 0x286,     // name invented: TRACE_World and bit 0x200
};

struct FName {
    INT Index;
};

struct FVector {
    FLOAT X;
    FLOAT Y;
    FLOAT Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector SafeNormal() const;
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

extern const FVector *GMath_Zero;

inline FLOAT Square(FLOAT Value) { return Value * Value; }

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

class __single_inheritance UObject;
class UClass;
class UStruct;
class UProperty;
class UModel;
class ULevel;
class AActor;
class AZoneInfo;
class ALevelInfo;
struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);

extern Native GNatives[];       // 0x10c819d8
extern BYTE *GPropAddr;         // 0x10c78b9c
extern UObject *GPropObject;    // 0x10c78ba4
extern UProperty *GProperty;    // 0x10c78b64

struct FFrame {
    void *VfTable;
    UStruct *Node;              // +0x04
    UObject *Object;            // +0x08
    BYTE *Code;                 // +0x0c

    __forceinline void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }

    __forceinline INT ReadWord()
    {
        INT Result = *(WORD *)Code;
        Code += sizeof(WORD);
        return Result;
    }
};

class UObject {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20();
    virtual void NetDirty(UProperty *Property);     // +0x54

    BYTE unk_4[0x24 - 0x4];
    UClass *Class;                                  // +0x24

    inline UBOOL IsA(const UClass *SomeBase) const;
};

class UStruct : public UObject {
public:
    BYTE unk_28[0x3c - 0x28];
    TArray<BYTE> Script;                            // +0x3c
};

class UClass : public UStruct {
public:
    BYTE unk_48[0x10c - 0x48];
    DWORD ParentDivisor;                            // +0x10c
    DWORD ClassProduct;                             // +0x110
};

inline UBOOL UObject::IsA(const UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->ClassProduct % SomeBase->ParentDivisor == 0;
}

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
    UBOOL         bNonBlocking;

    FCheckResult() {}
    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

// A stack of memory chunks that is given back in reverse order.
struct FMemStack {
    struct FTaggedMemory {
        FTaggedMemory *Next;
        INT DataSize;
        BYTE Data[1];
    };

    BYTE *Top;
    BYTE *End;
    INT DefaultChunkSize;
    FTaggedMemory *TopChunk;

    BYTE *AllocateNewChunk(INT MinSize);
    void FreeChunks(FTaggedMemory *NewTopChunk);

    BYTE *PushBytes(INT AllocSize, INT Align)
    {
        BYTE *Result = (BYTE *)(((INT)Top + (Align - 1)) & ~(Align - 1));
        Top = Result + AllocSize;
        if (Top > End) {
            AllocateNewChunk(AllocSize + Align);
            Result = (BYTE *)(((INT)Top + (Align - 1)) & ~(Align - 1));
            Top = Result + AllocSize;
        }
        return Result;
    }
};

extern FMemStack GMem;          // 0x10c78bb0

// The position of a memory stack at one moment.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}

    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }

private:
    FMemStack *Mem;
    BYTE *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

class FCollisionOctree {
public:
    FCheckResult *ActorRadiusCheck(FMemStack &Mem, const FVector &Location, FLOAT Radius,
                                   DWORD ExtraNodeFlags);
    FCheckResult *ActorLineCheck(FMemStack &Mem, const FVector &End, const FVector &Start,
                                 const FVector &Extent, DWORD TraceFlags, DWORD ExtraNodeFlags,
                                 AActor *SourceActor);
};

// An actor list of the level: a transacted array with its owner.
struct FActorList : public TArray<AActor *> {
    UObject *Owner;
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    FActorList Actors;                              // +0x2c
    BYTE unk_3c[0x5c - 0x3c];
    FActorList Pawns;                               // +0x5c
    FActorList PlayerControllers;                   // +0x6c
    FActorList GamePlayObjects;                     // +0x7c
    FActorList Infos;                               // +0x8c
    FActorList Alarms;                              // +0x9c
    FActorList Projectiles;                         // +0xac
    FActorList Movers;                              // +0xbc
    FActorList Objectives;                          // +0xcc
    BYTE unk_dc[0x13c - 0xdc];
    UModel *Model;                                  // +0x13c
    BYTE unk_140[0x3a48 - 0x140];
    FCollisionOctree *Hash;                         // +0x3a48
    BYTE unk_3a4c[0x3a5c - 0x3a4c];
    INT iFirstDynamicActor;                         // +0x3a5c

    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
    FCheckResult *MultiLineCheck(FMemStack &Mem, FVector End, const FVector &Start,
                                 const FVector &Extent, DWORD TraceFlags, AActor *SourceActor,
                                 ALevelInfo *LevelInfo);
};

struct FPointRegion {
    AZoneInfo *Zone;
    INT iLeaf;
    BYTE ZoneNumber;
};

class AActor : public UObject {
public:
    static UClass PrivateStaticClass;               // 0x10cc52a8
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_28[0x80 - 0x28];
    FVector Location;                               // +0x80
    BYTE unk_8c[0x104 - 0x8c];
    AActor *Owner;                                  // +0x104
    AActor *Base;                                   // +0x108
    BYTE unk_10c[0x1a0 - 0x10c];
    ALevelInfo *Level;                              // +0x1a0
    ULevel *XLevel;                                 // +0x1a4
    BYTE unk_1a8[0x1ac - 0x1a8];
    FPointRegion Region;                            // +0x1ac
    BYTE unk_1b8[0x1dc - 0x1b8];
    TArray<AActor *> Touching;                      // +0x1dc
    BYTE unk_1e8[0x2bc - 0x1e8];
    FName Tag;                                      // +0x2bc
    BYTE unk_2c0[0x2e8 - 0x2c0];
    BITFIELD unk_2e8 : 12;                          // +0x2e8
    BITFIELD bHidden : 1;

    ULevel *GetLevel() const { return XLevel; }
    UBOOL IsInZone(const AZoneInfo *Other) const
    {
        return (const void *)Region.Zone != Level ? Region.Zone == Other : 1;
    }

    void eventBulletWentTru(AActor *SourceActor, FVector HitLocation, FVector HitNormal,
                            FVector Dir);

    void IterateAllActors(TArray<AActor *> &ActorArray, FFrame &Stack, RESULT_DECL);
    void IterateDynamicActors(TArray<AActor *> &ActorArray, INT FirstIndex, FFrame &Stack,
                              RESULT_DECL);
    void IterateVisibleActors(TArray<AActor *> &ActorArray, FFrame &Stack, RESULT_DECL);

    void execAllActors(FFrame &Stack, RESULT_DECL);
    void execAllPawns(FFrame &Stack, RESULT_DECL);
    void execAllPlayerControllers(FFrame &Stack, RESULT_DECL);
    void execAllObjectives(FFrame &Stack, RESULT_DECL);
    void execAllInfos(FFrame &Stack, RESULT_DECL);
    void execDynamicActors(FFrame &Stack, RESULT_DECL);
    void execDynamicPawns(FFrame &Stack, RESULT_DECL);
    void execDynamicPlayerControllers(FFrame &Stack, RESULT_DECL);
    void execDynamicInfos(FFrame &Stack, RESULT_DECL);
    void execBasedActors(FFrame &Stack, RESULT_DECL);
    void execTouchingActors(FFrame &Stack, RESULT_DECL);
    void execTraceActors(FFrame &Stack, RESULT_DECL);
    void execVisibleActors(FFrame &Stack, RESULT_DECL);
    void execVisiblePawns(FFrame &Stack, RESULT_DECL);
    void execVisibleProjectiles(FFrame &Stack, RESULT_DECL);
    void execVisibleMovers(FFrame &Stack, RESULT_DECL);
    void execVisibleCollidingActors(FFrame &Stack, RESULT_DECL);
    void execCollidingActors(FFrame &Stack, RESULT_DECL);
};

class AZoneInfo : public AActor {
public:
    void execZoneActors(FFrame &Stack, RESULT_DECL);
};

// Readers of a script native's parameters. A _REF parameter is the caller's own variable.
#define P_GET_OBJECT(cls, var) \
    cls *var = NULL; \
    Stack.Step(Stack.Object, &var);

#define P_GET_UBOOL_OPTX(var, def) \
    UBOOL var = def; \
    Stack.Step(Stack.Object, &var);

#define P_GET_FLOAT(var) \
    FLOAT var = 0.f; \
    Stack.Step(Stack.Object, &var);

#define P_GET_VECTOR(var) \
    FVector var; \
    Stack.Step(Stack.Object, &var);

#define P_GET_VECTOR_OPTX(var, def) \
    FVector var = def; \
    Stack.Step(Stack.Object, &var);

#define P_GET_OBJECT_REF(cls, var) \
    cls *var##T = NULL; \
    GPropAddr = 0; \
    Stack.Step(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    cls *&var = GPropAddr ? *(cls **)GPropAddr : var##T;

#define P_GET_VECTOR_REF(var) \
    FVector var##T; \
    GPropAddr = 0; \
    Stack.Step(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FVector &var = GPropAddr ? *(FVector *)GPropAddr : var##T;

#define P_FINISH \
    Stack.Code++;

// The body between these two runs once for each step of a script foreach loop.
#define PRE_ITERATOR \
    INT wEndOffset = Stack.ReadWord(); \
    BYTE B = 0, Buffer[MAX_SIMPLE_RETURN_VALUE_SIZE]; \
    BYTE *StartCode = Stack.Code; \
    do {

#define POST_ITERATOR \
        while ((B = *Stack.Code) != EX_IteratorPop && B != EX_IteratorNext) \
            Stack.Step(Stack.Object, Buffer); \
        if (*Stack.Code++ == EX_IteratorNext) \
            Stack.Code = StartCode; \
    } while (B != EX_IteratorPop);

#endif
