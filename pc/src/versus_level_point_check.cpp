// versus_level_point_check.cpp -- ULevel::SinglePointCheck, with the bodies its link needs
//
// SinglePointCheck finds the world geometry or actor nearest to a point. MultiPointCheck and the
// memory stack functions are here because the link takes register conventions from their bodies.
#include "versus_level_trace_vector.h"
#include "versus_level_trace_types.h"

struct FBox
{
    FVector Min;
    FVector Max;
    BYTE IsValid;
};

struct FName
{
    INT Index;
    FName() {}
    FName(INT InIndex) : Index(InIndex) {}
};

// Memory allocator / stack (UnMem.h).
class FMalloc
{
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;
extern const TCHAR MemChunk_Tag[];

inline void *appMalloc(INT Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

struct FTaggedMemory
{
    FTaggedMemory *Next;
    INT DataSize;
    BYTE Data[1];
};
extern FTaggedMemory *FMemStack_UnusedChunks;

class FMemStack
{
public:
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
        if (Top > End)
        {
            AllocateNewChunk(AllocSize + Align);
            Result = (BYTE *)(((INT)Top + (Align - 1)) & ~(Align - 1));
            Top = Result + AllocSize;
        }
        return Result;
    }
};

extern FMemStack GMem;

inline void *operator new(unsigned int Size, FMemStack &Mem)
{
    return Mem.PushBytes(Size, 8);
}

class FMemMark
{
public:
    FMemMark(FMemStack &InMem)
    {
        Mem = &InMem;
        Top = Mem->Top;
        SavedChunk = Mem->TopChunk;
    }
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }
private:
    FMemStack *Mem;
    BYTE *Top;
    FTaggedMemory *SavedChunk;
};

class AActor;
class ALevelInfo;
class UPrimitive;
class UMaterial;
class UFunction;
class ULevel;

class UObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *UnusedResult = 0); // +0x10
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();

    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);
};

class UPrimitive : public UObject
{
public:
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, const FVector &Location,
                             const FVector &Extent, DWORD ExtraNodeFlags); // slot 22 (+0x58)
};

struct FBspNode
{
    BYTE unk_00[0x2c];
    INT iSurf;                  // 0x2c
    BYTE unk_30[0x5c - 0x30];
};

struct FBspSurf
{
    BYTE unk_00[0x14];
    DWORD PolyFlags;            // 0x14
    BYTE unk_18[0x2c - 0x18];
};

template <class T> struct TArray
{
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    T &operator()(INT i) { return Data[i]; }
};

class UModel : public UPrimitive
{
public:
    BYTE unk_04[0x54 - 0x04];
    TArray<FBspNode> Nodes;     // 0x54
    BYTE unk_60[0x94 - 0x60];
    TArray<FBspSurf> Surfs;     // 0x94
};

class AActor : public UObject
{
public:
    BYTE unk_04[0x1a4 - 0x04];
    ULevel *XLevel;             // 0x1a4

    void Event_11db70(AActor *SourceActor, FVector HitLocation, FVector HitNormal, FVector Dir);
};

class ALevelInfo : public AActor
{
};

extern FVector *GZeroVector_10ccacc0;
extern DWORD HashConst_10c73c9c;
FBox MakeBox_81ad0(const FVector &A, const FVector &B);
void HashQuery_19360(void *Root, void *Hash, void *ConstPtr);

class FCollisionHash
{
public:
    void *Root;                 // 0x00
    INT Tag;                    // 0x04
    FCheckResult *Result;       // 0x08
    FMemStack *Mem;             // 0x0c
    BYTE unk_10[0x18];
    FVector Location;           // 0x28
    FVector Extent;             // 0x34
    FBox Box;                   // 0x40
    DWORD TraceFlags;           // 0x58
    DWORD ExtraNodeFlags;       // 0x5c

    FCheckResult *ActorOverlapCheck(FMemStack &InMem, const FVector &InLocation,
                                    const FVector &InExtent, DWORD InTraceFlags,
                                    DWORD InExtraNodeFlags, UBOOL bSingleResult);
};

class ULevel
{
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;    // 0x2c
    BYTE unk_38[0x13c - 0x38];
    UModel *Model;              // 0x13c
    BYTE unk_140[0x3a48 - 0x140];
    FCollisionHash *Hash;       // 0x3a48

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }

    UBOOL SinglePointCheck(FCheckResult &Hit, const FVector &Location, const FVector &Extent,
                           DWORD ExtraNodeFlags, ALevelInfo *Level, UBOOL bActors);
    UBOOL EncroachingWorldGeometry(FCheckResult &Hit, const FVector &Location,
                                   const FVector &Extent, DWORD ExtraNodeFlags, ALevelInfo *Level);
    FCheckResult *MultiPointCheck(FMemStack &Mem, const FVector &Location, const FVector &Extent,
                                  DWORD ExtraNodeFlags, ALevelInfo *Level, UBOOL bActors,
                                  UBOOL bOnlyWorld, UBOOL bSingleResult);
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
    FCheckResult *MultiLineCheck(FMemStack &Mem, FVector End, const FVector &Start,
                                 const FVector &Extent, DWORD TraceFlags, AActor *SourceActor,
                                 ALevelInfo *LevelInfo);
};

// ULevel::SinglePointCheck
UBOOL ULevel::SinglePointCheck(FCheckResult &Hit, const FVector &Location, const FVector &Extent,
                               DWORD ExtraNodeFlags, ALevelInfo *Level, UBOOL bActors)
{
    FMemMark Mark(GMem);
    FCheckResult *Hits = MultiPointCheck(GMem, Location, Extent, ExtraNodeFlags, Level, bActors, 0, 0);
    if (!Hits)
    {
        Mark.Pop();
        return 1;
    }
    Hit = *Hits;
    for (Hits = Hits->GetNext(); Hits != 0; Hits = Hits->GetNext())
    {
        if ((Hits->Location - Location).SizeSquared() < (Hit.Location - Location).SizeSquared())
            Hit = *Hits;
    }
    Mark.Pop();
    return 0;
}

__declspec(noinline) BYTE *FMemStack::AllocateNewChunk(INT MinSize)
{
    FTaggedMemory *Chunk = 0;
    for (FTaggedMemory **Link = &FMemStack_UnusedChunks; *Link; Link = &(*Link)->Next)
    {
        if ((*Link)->DataSize >= MinSize)
        {
            Chunk = *Link;
            *Link = (*Link)->Next;
            break;
        }
    }
    if (!Chunk)
    {
        INT DataSize = Max(MinSize, DefaultChunkSize - (INT)sizeof(FTaggedMemory));
        Chunk = (FTaggedMemory *)appMalloc(DataSize + sizeof(FTaggedMemory), MemChunk_Tag);
        Chunk->DataSize = DataSize;
    }
    Chunk->Next = TopChunk;
    TopChunk = Chunk;
    Top = Chunk->Data;
    End = Top + Chunk->DataSize;
    return Top;
}

__declspec(noinline) void FMemStack::FreeChunks(FTaggedMemory *NewTopChunk)
{
    while (TopChunk != NewTopChunk)
    {
        FTaggedMemory *RemoveChunk = TopChunk;
        TopChunk = TopChunk->Next;
        RemoveChunk->Next = FMemStack_UnusedChunks;
        FMemStack_UnusedChunks = RemoveChunk;
    }
    if (TopChunk)
    {
        Top = TopChunk->Data;
        End = Top + TopChunk->DataSize;
    }
    else
    {
        Top = 0;
        End = 0;
    }
}

__declspec(noinline) FCheckResult::FCheckResult(const FCheckResult &Other)
{
    Next = Other.Next;
    Actor = Other.Actor;
    Location = Other.Location;
    Normal = Other.Normal;
    Primitive = Other.Primitive;
    Time = Other.Time;
    Item = Other.Item;
    Material = Other.Material;
    Field30 = Other.Field30;
    bNonBlocking = Other.bNonBlocking;
}

__declspec(noinline) FCheckResult *FCollisionHash::ActorOverlapCheck(
    FMemStack &InMem, const FVector &InLocation, const FVector &InExtent,
    DWORD InTraceFlags, DWORD InExtraNodeFlags, UBOOL bSingleResult)
{
    Tag++;
    Mem = &InMem;
    Result = 0;
    Location = InLocation;
    Extent = InExtent;
    ExtraNodeFlags = InExtraNodeFlags;
    TraceFlags = InTraceFlags;
    if (bSingleResult)
        TraceFlags |= 0x200;
    Box = MakeBox_81ad0(Location - Extent, Location - Extent);
    HashQuery_19360(Root, this, &HashConst_10c73c9c);
    return Result;
}

// FAKEMATCH: MultiPointCheck uses FCheckResult(1.f) itself. The retail link kept that call out of
// line here and expanded it in other callers. This stand-in keeps the call.
struct FPointCheckHit : public FCheckResult
{
    FPointCheckHit(FLOAT InTime);
};

__declspec(noinline) FPointCheckHit::FPointCheckHit(FLOAT InTime)
{
    Next = 0;
    Actor = 0;
    Location = *GZeroVector_10ccacc0;
    Normal = *GZeroVector_10ccacc0;
    Primitive = 0;
    Time = InTime;
    Item = -1;
    Material = 0;
    bNonBlocking = 0;
}

// ULevel::MultiPointCheck
__declspec(noinline) FCheckResult *ULevel::MultiPointCheck(FMemStack &Mem, const FVector &Location,
                                      const FVector &Extent, DWORD ExtraNodeFlags,
                                      ALevelInfo *Level, UBOOL bActors, UBOOL bOnlyWorld,
                                      UBOOL bSingleResult)
{
    FCheckResult *Result = 0;
    if (Level != 0)
    {
        FPointCheckHit Hit(1.0f);
        if (Level->XLevel->Model->PointCheck(Hit, 0, Location, Extent, 0) == 0)
        {
            Hit.Next = Result;
            Result = new(Mem) FCheckResult(Hit);
            Result->Actor = Level;
            if (bSingleResult)
                return Result;
        }
    }
    if (bActors && Hash)
    {
        Result = Hash->ActorOverlapCheck(Mem, Location, Extent, bOnlyWorld ? 0x86 : 0x9f,
                                         ExtraNodeFlags, bSingleResult);
    }
    return Result;
}
