// versus_sbase_devices_link.cpp -- link context, not recorded: the small functions the units of
// the SBase devices call, so that link-time code generation gives each retail's convention
#include "versus_sbase_devices_layout.h"

void AnyMemory(FCheckResult Hit);

// FVector::Normalize (retail 0x4f7a0): the callers' register use depends on the link seeing it.
__declspec(noinline) UBOOL FVector::Normalize()
{
    FLOAT S = X * X + Y * Y + Z * Z;
    if (S >= 0.0001f) {
        FLOAT Scale = 1.0f / appSqrt(S);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// ULevel::SingleLineCheck (retail 0x11d200): keeps no address it is given.
__declspec(noinline) UBOOL ULevel::SingleLineCheck(FCheckResult &Hit, AActor *SourceActor,
                                                   const FVector &End, const FVector &Start,
                                                   DWORD TraceFlags, const FVector &Extent)
{
    AnyMemory(Hit);
    if (TraceFlags)
        return DynamicActors.Num();
    Hit.Actor = SourceActor;
    Hit.Location.X = End.X + Extent.X;
    Hit.Location.Y = Start.Y + Extent.Y;
    Hit.Location.Z = End.Z + Start.Z;
    AnyMemory(Hit);
    return 0;
}

void InsertActor(FCollisionHash *Hash, AActor *Actor, INT Index);

// FCollisionHash::AddActor: only what it does to the registers and to the actor.
__declspec(noinline) void FCollisionHash::AddActor(AActor *Actor)
{
    if (!Actor || Actor->bPendingDelete)
        return;
    if (Actor->RenderRevision > 0)
        RemoveActor(Actor);
    for (INT i = 0; i < Actor->NetTag; i++)
        InsertActor(this, Actor, i);
}

// AActor::SetDrawType (retail 0x90440)
__declspec(noinline) void AActor::SetDrawType(BYTE NewDrawType)
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    DrawType = NewDrawType;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

// AActor::SetDrawScale3D (retail 0x904a0)
__declspec(noinline) void AActor::SetDrawScale3D(FVector NewScale3D)
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    DrawScale3D = NewScale3D;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

void RefreshLightBatches(AActor *Actor, INT Index);

// AActor::SetStaticMesh (retail 0x903d0); its last step is the function at retail 0x90de0.
__declspec(noinline) void AActor::SetStaticMesh(UStaticMesh *NewStaticMesh)
{
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    StaticMesh = NewStaticMesh;
    if (bCollideActors && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
    RenderRevision++;
    if (StaticMeshInstance)
        RefreshLightBatches(this, RenderRevision);
}

AActor *SpawnElsewhere(ULevel *Level, FName Name, UBOOL bNoCollisionFail, UBOOL bRemoteOwned,
                       AActor *Owner, APawn *Instigator);
extern INT   GSpawnedIndex;
extern FLOAT GSpawnedX;

// ULevel::SpawnActor (retail 0x11a3d0): only the arguments it reads first,
// and that it keeps no address.
__declspec(noinline) AActor *ULevel::SpawnActor(UClass *Class, FName InName,
                                                const FVector &InLocation,
                                                const FRotator &InRotation, AActor *Template,
                                                UBOOL bNoCollisionFail, UBOOL bRemoteOwned,
                                                AActor *InOwner, APawn *InInstigator)
{
    if (Template)
        GSpawnedIndex = Template->Index;
    if (Class)
        GSpawnedIndex = Class->Index;
    GSpawnedX = InLocation.X;
    AActor *Actor = SpawnElsewhere(this, InName, bNoCollisionFail, bRemoteOwned, InOwner,
                                   InInstigator);
    GSpawnedIndex = InRotation.Yaw;
    return Actor;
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

struct ASMinePiegeSpy_eventDetectedPawn_Parms {
    ASBasePawn *HitActor;
};

// ASMinePiegeSpy::eventDetectedPawn (retail 0x1b5820)
__declspec(noinline) void ASMinePiegeSpy::eventDetectedPawn(ASBasePawn *HitActor)
{
    ASMinePiegeSpy_eventDetectedPawn_Parms Parms;
    Parms.HitActor = HitActor;
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawn, 0), &Parms, 0);
}

struct AController_eventPawnTakeDamage_Parms {
    INT     Damage;
    APawn  *EventInstigator;
    FVector HitLocation;
    FVector Momentum;
    BYTE    DamageType;
    INT     PillTag;
    INT     PercentDamageRefillable;
};

// AController::eventPawnTakeDamage (retail 0x1861c0)
__declspec(noinline) void AController::eventPawnTakeDamage(INT Damage, APawn *EventInstigator,
                                                           FVector HitLocation, FVector Momentum,
                                                           BYTE DamageType, INT PillTag,
                                                           INT PercentDamageRefillable)
{
    AController_eventPawnTakeDamage_Parms Parms;
    Parms.Damage = Damage;
    Parms.EventInstigator = EventInstigator;
    Parms.HitLocation = HitLocation;
    Parms.Momentum = Momentum;
    Parms.DamageType = DamageType;
    Parms.PillTag = PillTag;
    Parms.PercentDamageRefillable = PercentDamageRefillable;
    ProcessEvent(FindFunctionChecked(NAME_PawnTakeDamage, 0), &Parms, 0);
}

extern void *GModelFastLineCheckNodes;
BYTE FastLineCheckNode(INT iNode, FVector End, const FVector &Start, BYTE Outside);

// UModel::FastLineCheck (retail 0x141ef0)
__declspec(noinline) BYTE UModel::FastLineCheck(const FVector &End, const FVector &Start)
{
    GModelFastLineCheckNodes = &Nodes(0);
    if (Nodes.Num())
        return FastLineCheckNode(0, End, Start, RootOutside);
    return RootOutside;
}

// Scaffolding for the link.
void Escape(void *);
void Driver_DevicesLink(AActor *A, AActor *B, UModel *Model, FVector *V, ASMinePiegeSpy *Mine,
                        AController *C)
{
    Escape(A->XLevel->SpawnActor(B->Class, B->Tag, V[0], B->Rotation, B, A->NetTag, B->NetTag, A,
                                 (APawn *)B));
    Escape(((FCollisionOctree *)A->XLevel->Hash)
               ->ActorEncroachmentCheck(*(FMemStack *)A->Class, A, V[0], A->Rotation, A->NetTag,
                                        B->NetTag));
    A->SetCollision(A->NetTag, B->bNetDirty, B->bCollideActors);
    B->SetCollision(0, B->NetTag, A->bBlockActors);
    FCheckResult Hit(V[2].X, 0);
    Escape((void *)A->XLevel->SingleLineCheck(Hit, B, V[0], V[1], A->NetTag, V[2]));
    AnyMemory(Hit);
    UBOOL (ULevel::*Check)(FCheckResult &, AActor *, const FVector &, const FVector &, DWORD,
                           const FVector &) = &ULevel::SingleLineCheck;
    Escape(&Check);
    A->SetStaticMesh(B->StaticMesh);
    B->SetStaticMesh(A->StaticMesh);
    Mine->eventDetectedPawn((ASBasePawn *)A);
    C->eventPawnTakeDamage(A->NetTag, (APawn *)B, V[0], V[1], (BYTE)B->NetTag, A->NetTag, 0);
    C[1].eventPawnTakeDamage(0, (APawn *)B, V[0], V[1], (BYTE)B->NetTag, A->NetTag, 0);
    A->SetDrawType(1);
    B->SetDrawType((BYTE)A->NetTag);
    A->SetDrawScale3D(V[0]);
    B->SetDrawScale3D(V[1]);
    A->NetTag = Model->FastLineCheck(V[2], V[3]) + Model[1].FastLineCheck(V[4], V[5]);
}
