// versus_pawn_set_collision_link.cpp -- AActor::SetCollision, linked in as context
//
// Never a unit of its own: the function's unit is versus_actor_set_collision.cpp. This copy is on
// the pawn header's classes, whose IsA has no body in sight. Retail calls IsA.
#include "versus_pawn_action_layout.h"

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

enum { TRACE_AllColliding = 0x9f };

// The octree with the members the encroachment check uses.
class FCollisionOctree : public FCollisionOctreeA {
public:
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

    FCheckResult *ActorEncroachmentCheck(FMemStack &Mem, AActor *Actor, FVector Location,
                                         FRotator Rotation, DWORD TraceFlags, DWORD ExtraNodeFlags);
};
inline FCollisionOctree *GetHash(AActor *Actor) { return (FCollisionOctree *)GetHash(Actor); }

// The array of actors an actor touches.
class FTouchingArray : public TArray<AActor *> {
public:
    UBOOL ContainsItem(AActor *const &Item) const
    {
        for (INT Index = 0; Index < ArrayNum; Index++) {
            if (((AActor **)Data)[Index] == Item)
                return 1;
        }
        return 0;
    }
};
inline FTouchingArray &Touched(AActor *Actor) { return (FTouchingArray &)Actor->Touching; }

UBOOL ActorsRelated_91680(AActor *A, AActor *B);

// AActor::SetCollision
void AActor::SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors, UBOOL NewBlockPlayers)
{
    UBOOL bOldCollideActors = bCollideActors;
    if (bCollideActors && GetHash(this))
        GetHash(this)->RemoveActor(this);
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
    if (bCollideActors && GetHash(this))
        GetHash(this)->AddActor(this);
    if (NewCollideActors && !bOldCollideActors) {
        FMemMark Mark(GMem);
        FCheckResult *FirstHit = GetHash(this)
            ? GetHash(this)->ActorEncroachmentCheck(GMem, this, Location, Rotation,
                                                        TRACE_AllColliding, 0)
            : 0;
        for (FCheckResult *Test = FirstHit; Test; Test = Test->Next) {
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
class UCollisionPrimitive : public UPrimitive {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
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
// FAKEMATCH: the original is the encroachment check of the collision octree. Its unit is elsewhere.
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
    ResultBox = ((UCollisionPrimitive *)Actor->GetPrimitive())->GetCollisionBoundingBox(Actor);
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
// FAKEMATCH: the original is AActor::BeginTouch. Its unit is elsewhere.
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
    Escape(GetHash(Actor)->ActorEncroachmentCheck(*(FMemStack *)Actor->Class, Actor,
                                                       Actor->Velocity, Actor->Rotation, C, B));
}
