// versus_actor_set_collision.cpp -- AActor::SetCollision
#include "versus_engine_math.h"
#include "versus_actor_touching.h"

// Memory handed out from chunks and given back all at once.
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

    void FreeChunks(FTaggedMemory *NewTopChunk);
};
extern FMemStack GMem;

// Remembers the top of a memory stack.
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

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;

    FCheckResult *GetNext() const { return Next; }
};

enum { TRACE_AllColliding = 0x9f };

// The octree that finds the actors near a place. Two units declare it under different names.
class FCollisionOctreeA {
public:
    void AddActor(AActor *Actor);
    void RemoveActor(AActor *Actor);

    struct FOctreeNode *RootNode;
    INT OctreeTag;
    FCheckResult *Result;
    FMemStack *ResultStack;
    BYTE unk_10[0x58 - 0x10];
    DWORD ResultTraceFlags;
    DWORD ResultExtraFlags;
    AActor *ResultActor;
    FLOAT unk_64;
    FBox ResultBox;
};
class FCollisionOctree : public FCollisionOctreeA {
public:
    FCheckResult *ActorEncroachmentCheck(FMemStack &Mem, AActor *Actor, FVector Location,
                                         FRotator Rotation, DWORD TraceFlags, DWORD ExtraNodeFlags);
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x3a48 - 0x28];
    FCollisionOctree *Hash;
};

UBOOL ActorsRelated_91680(AActor *A, AActor *B);

// AActor::SetCollision
void AActor::SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers)
{
    UBOOL bOldCollideActors = bCollideActors;
    if (bCollideActors && GetLevel()->Hash)
        GetLevel()->Hash->RemoveActor(this);
    if (bCollideActors && !NewCollideActors) {
        for (INT i = 0; i < Touching.ArrayNum;) {
            if (Touched(this)(i))
                Touched(this)(i)->EndTouch(this, 0);
            else
                i++;
        }
    }
    bCollideActors = NewCollideActors;
    bBlockActors = NewBlockActors;
    bBlockPlayers = NewBlockPlayers;
    if (bCollideActors && GetLevel()->Hash)
        GetLevel()->Hash->AddActor(this);
    if (NewCollideActors && !bOldCollideActors) {
        FMemMark Mark(GMem);
        FCheckResult *FirstHit = GetLevel()->Hash
            ? GetLevel()->Hash->ActorEncroachmentCheck(GMem, this, Location, Rotation,
                                                        TRACE_AllColliding, 0)
            : 0;
        for (FCheckResult *Test = FirstHit; Test; Test = Test->GetNext()) {
            if (Test->Actor != this && !ActorsRelated_91680(Test->Actor, this)
                && Test->Actor != (AActor *)Level && !IsBlockedBy(Test->Actor))
                BeginTouch(Test->Actor, Test->Location, Test->Normal);
        }
        Mark.Pop();
    }
    bNetDirty = 1;
}

// Scaffolding for the link, not part of the unit. ActorEncroachmentCheck and BeginTouch have
// stand-in bodies that take the registers of the retail functions.
void Escape(void *);
class UPrimitive : public UObject {
public:
    virtual void PointCheck();
    virtual void LineCheck();
    virtual void GetRenderBoundingBox();
    virtual void GetRenderBoundingSphere();
    virtual FBox GetCollisionBoundingBox(const AActor *Owner) const;
};
struct FOctreeNodeBounds {
    FVector Center;
    FLOAT HalfExtent;
};
extern FOctreeNodeBounds RootNodeBounds;
struct FOctreeNode {
    void ActorEncroachmentCheck(FCollisionOctree *Octree, FOctreeNodeBounds *Bounds);
};
template<class T> inline void Swap(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}
__declspec(noinline) FCheckResult *FCollisionOctree::ActorEncroachmentCheck(
    FMemStack &Mem, AActor *Actor, FVector Location, FRotator Rotation, DWORD TraceFlags,
    DWORD ExtraNodeFlags)
{
    ResultStack = &Mem;
    ResultTraceFlags = TraceFlags;
    ResultExtraFlags = ExtraNodeFlags;
    Result = 0;
    ResultActor = Actor;
    OctreeTag++;
    Swap(Location, Actor->Location);
    Swap(Rotation, Actor->Rotation);
    ResultBox = Actor->GetPrimitive()->GetCollisionBoundingBox(Actor);
    if (ResultBox.Min.X - ResultBox.Max.X != 1.0f)
        RootNode->ActorEncroachmentCheck(this, &RootNodeBounds);
    Swap(Location, Actor->Location);
    Swap(Rotation, Actor->Rotation);
    return Result;
}
static UBOOL TouchTo(AActor *Actor, AActor *Other, const FVector &HitLocation,
                     const FVector &HitNormal)
{
    if (Touched(Actor).ContainsItem(Other))
        return 1;
    Escape(&Actor->Touching);
    Actor->eventTouch(Other, HitLocation, HitNormal);
    return Touched(Actor).ContainsItem(Other);
}
__declspec(noinline) void AActor::BeginTouch(AActor *Other, const FVector &HitLocation,
                                             const FVector &HitNormal)
{
    if (TouchTo(this, Other, HitLocation, HitNormal))
        TouchTo(Other, this, HitLocation,
                FVector(-HitNormal.X, -HitNormal.Y, -HitNormal.Z));
}
void Driver_SetCollision(AActor *Actor, UBOOL C, UBOOL B, UBOOL P)
{
    Escape(&GMem);
    Escape(&RootNodeBounds);
    Actor->SetCollision(C, B, P);
    Escape(Actor->XLevel->Hash->ActorEncroachmentCheck(*(FMemStack *)Actor->Class, Actor,
                                                       Actor->Velocity, Actor->Rotation, C, B));
}
