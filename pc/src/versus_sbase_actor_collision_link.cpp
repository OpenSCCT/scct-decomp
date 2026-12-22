// versus_sbase_actor_collision_link.cpp -- link context, not recorded: AActor::SetCollision with
// what it calls, for the SBase units that call it. The bodies are those of
// versus_sbase_devices_link.cpp, without the setters its users call and these inline.
#include "versus_sbase_devices_layout.h"

FBox GetOctreeBox(AActor *Actor, INT Pass);
void InsertActor(FCollisionHash *Hash, AActor *Actor, FBox *Bounds);

// FAKEMATCH: the original is 0x1198a0; this does only what it does to the registers and the actor
__declspec(noinline) void FCollisionHash::AddActor(AActor *Actor)
{
    if (!Actor || Actor->bPendingDelete)
        return;
    if (Actor->RenderRevision > 0)
        RemoveActor(Actor);
    Actor->OctreeBox = GetOctreeBox(Actor, 0);
    Actor->OctreeBox = GetOctreeBox(Actor, 1);
    if (Actor->OctreeBox.Max.X > 0)
        InsertActor(this, Actor, &Actor->OctreeBox);
    else
        InsertActor(this, Actor, 0);
}

// Memory handed out from chunks and given back all at once.
struct FTaggedMemory;
struct FMemStack {
    BYTE          *Top;
    BYTE          *End;
    INT            DefaultChunkSize;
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
    FMemStack     *Mem;
    BYTE          *Top;
    FTaggedMemory *SavedChunk;
};

// The collision hash with the members the overlap test fills in.
class FCollisionOctree : public FCollisionHash {
public:
    struct FOctreeNode *RootNode;
    INT           OctreeTag;
    FCheckResult *Result;
    FMemStack    *ResultStack;
    BYTE          unk_10[0x58 - 0x10];
    DWORD         ResultTraceFlags;
    DWORD         ResultExtraFlags;
    AActor       *ResultActor;
    FLOAT         unk_64;
    FBox          ResultBox;

    void InsertActor(AActor *Actor);
    void DeleteActor(AActor *Actor);
    FCheckResult *ActorEncroachmentCheck(FMemStack &Mem, AActor *Actor, FVector Location,
                                         FRotator Rotation, DWORD TraceFlags, DWORD ExtraNodeFlags);
};

UBOOL AreActorsJoined(AActor *Actor, AActor *Other);
void TouchPair(AActor *Actor, AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
void FindEncroached(struct FOctreeNode *Node, FCollisionOctree *Octree);
FBox GetActorBox(AActor *Actor);

template<class T> inline void Swap(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

// The overlap test of the collision hash (retail 0x119970)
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
    ResultBox = GetActorBox(Actor);
    if (ResultBox.Min.X - ResultBox.Max.X != 1.0f)
        FindEncroached(RootNode, this);
    Swap(Location, Actor->Location);
    Swap(Rotation, Actor->Rotation);
    return Result;
}

static UBOOL IsTouching(AActor *Actor, AActor *Other)
{
    for (INT i = 0; i < Actor->Touching.Num(); i++)
        if (Actor->Touching(i) == Other)
            return 1;
    return 0;
}

static UBOOL TouchTo(AActor *Actor, AActor *Other, const FVector &HitLocation,
                     const FVector &HitNormal)
{
    if (IsTouching(Actor, Other))
        return 1;
    TouchPair(Actor, Other, HitLocation, HitNormal);
    return IsTouching(Actor, Other);
}

// AActor::BeginTouch (retail 0x909f0)
__declspec(noinline) void AActor::BeginTouch(AActor *Other, const FVector &HitLocation,
                                             const FVector &HitNormal)
{
    if (TouchTo(this, Other, HitLocation, HitNormal))
        TouchTo(Other, this, HitLocation, FVector(-HitNormal.X, -HitNormal.Y, -HitNormal.Z));
}

// AActor::SetCollision (retail 0x90130). The two hash functions are named apart from those above
// so that they stay calls to functions the link does not see.
__declspec(noinline) void AActor::SetCollision(UBOOL NewCollideActors, UBOOL NewBlockActors,
                                               UBOOL NewBlockPlayers)
{
    UBOOL bOldCollideActors = bCollideActors;
    if (bCollideActors && XLevel->Hash)
        ((FCollisionOctree *)XLevel->Hash)->DeleteActor(this);
    if (bCollideActors && !NewCollideActors) {
        for (INT i = 0; i < Touching.Num();) {
            if (Touching(i))
                Touching(i)->EndTouch(this, 0);
            else
                i++;
        }
    }
    bCollideActors = NewCollideActors;
    bBlockActors = NewBlockActors;
    bBlockPlayers = NewBlockPlayers;
    if (bCollideActors && XLevel->Hash)
        ((FCollisionOctree *)XLevel->Hash)->InsertActor(this);
    if (NewCollideActors && !bOldCollideActors) {
        FMemMark Mark(GMem);
        FCheckResult *FirstHit = XLevel->Hash
            ? ((FCollisionOctree *)XLevel->Hash)->ActorEncroachmentCheck(GMem, this, Location,
                                                                        Rotation, 0x9f, 0)
            : 0;
        for (FCheckResult *Test = FirstHit; Test; Test = Test->Next) {
            if (Test->Actor != this && !AreActorsJoined(Test->Actor, this)
                && Test->Actor != (AActor *)Level && !IsBlockedBy(Test->Actor))
                BeginTouch(Test->Actor, Test->Location, Test->Normal);
        }
        Mark.Pop();
    }
    bNetDirty = 1;
}

// Scaffolding for the link.
void Escape(void *);
void Driver_ActorCollision(AActor *A, AActor *B, FVector *V)
{
    Escape(((FCollisionOctree *)A->XLevel->Hash)
               ->ActorEncroachmentCheck(*(FMemStack *)A->Class, A, V[0], A->Rotation, A->NetTag,
                                        B->NetTag));
    A->SetCollision(A->NetTag, B->bNetDirty, B->bCollideActors);
    B->SetCollision(0, B->NetTag, A->bBlockActors);
}
