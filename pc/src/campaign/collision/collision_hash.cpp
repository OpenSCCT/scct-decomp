// collision_hash.cpp -- FCollisionHash: puts actors into the cells of the world and finds them again
#include "collision_hash.h"
#include "../core/app_memory.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../math/app_round.h"
#include "../mesh/static_mesh.h"

INT appRand();                              // 0x3cac00

// Links in use in all hashes. Only a variable of this file stays in a register over RemoveActor's loops.
static INT NumLinks;                        // 0x11223760

// FCollisionHash::Tick: clears the counts of a frame
void FCollisionHash::Tick()
{
    NumActors = NumAdded = NumChecks = 0;
}

// FCollisionHash::GetCrossing: when a line crosses the next side of a cell along one axis
FLOAT FCollisionHash::GetCrossing(INT Cell, FLOAT Direction, FLOAT Start, INT Size)
{
    if (Direction == 0.0f)
        return 256000.0f;
    if (Direction > 0.0f)
        return ((Cell + 0.5f) * Size - 262144.0 - Start) / Direction;
    return ((Cell - 0.5f) * Size - 262144.0 - Start) / Direction;
}

// Exchange: changes the places of two entries of a table
template void Exchange(_WORD &, _WORD &);

// FCollisionHash::GetCell: the cell that a place lies in
void FCollisionHash::GetCell(FVector Place, INT &X, INT &Y, INT &Z)
{
    X = Clamp(appRound((Place.X + 262144.0) * (1.0 / 256.0)), 0, HASH_Cells - 1);
    Y = Clamp(appRound((Place.Y + 262144.0) * (1.0 / 256.0)), 0, HASH_Cells - 1);
    Z = Clamp(appRound((Place.Z + 262144.0) * (1.0 / 256.0)), 0, HASH_Cells - 1);
}

// FCollisionHash::GetActorCells: the cells that the box around an actor and the shapes that stand for it touches
void FCollisionHash::GetActorCells(AActor *Actor, INT &MinX, INT &MaxX, INT &MinY, INT &MaxY, INT &MinZ, INT &MaxZ,
                                   FBox *OutBox)
{
    FBox Box = Actor->GetPrimitive(1)->GetCollisionBoundingBox(Actor);
    if (Actor->CollisionPrimitive) {
        Box += Actor->CollisionPrimitive->GetCollisionBoundingBox(Actor);
    }
    if (Actor->bUseSimpleCol) {
        ULevel *Level = Actor->XLevel;
        if (Level->Engine)
            Box += Level->Engine->Cylinder->GetCollisionBoundingBox(Actor);
    }
    GetCell(Box.Min, MinX, MinY, MinZ);
    GetCell(Box.Max, MaxX, MaxY, MaxZ);
    if (OutBox)
        *OutBox = Box;
}

// FCollisionHash::RemoveActor: takes an actor out of all cells it touches
void FCollisionHash::RemoveActor(AActor *Actor)
{
    if (Actor->bDeleteMe)
        return;
    INT MinX, MaxX, MinY, MaxY, MinZ, MaxZ;
    GetActorCells(Actor, MinX, MaxX, MinY, MaxY, MinZ, MaxZ, 0);
    for (INT X = MinX; X <= MaxX; X++) {
        for (INT Y = MinY; Y <= MaxY; Y++) {
            for (INT Z = MinZ; Z <= MaxZ; Z++) {
                INT Location;
                FCollisionLink **Link = &GetList(X, Y, Z, Location);
                while (*Link) {
                    if ((*Link)->Actor != Actor) {
                        Link = &(*Link)->Next;
                    } else {
                        FCollisionLink *Free = *Link;
                        *Link = Free->Next;
                        Free->Next = Available;
                        Available = Free;
                        NumLinks--;
                    }
                }
            }
        }
    }
}

// FCollisionHash::FCollisionHash: an empty hash. The first one fills the three tables.
FCollisionHash::FCollisionHash() : Available(0)
{
    if (!bTablesMade) {
        bTablesMade = 1;
        INT i;
        for (i = 0; i < HASH_Cells; i++) {
            TableX[i] = TableY[i] = TableZ[i] = i;
        }
        for (i = 0; i < HASH_Cells; i++) {
            Exchange(TableX[i], TableX[appRand() % HASH_Cells]);
            Exchange(TableY[i], TableY[appRand() % HASH_Cells]);
            Exchange(TableZ[i], TableZ[appRand() % HASH_Cells]);
        }
    }
    for (INT j = 0; j < HASH_Cells; j++)
        Lists[j] = 0;
}

// FCollisionHash::~FCollisionHash: frees the links
FCollisionHash::~FCollisionHash()
{
    for (INT i = 0; i < Blocks.Num(); i++)
        GMalloc->Free(Blocks(i));
}

// FCollisionHash::AddActor: puts an actor into all cells it touches and remembers where it was then. Actors that do
// not move lie in a tree of their own outside the editor.
void FCollisionHash::AddActor(AActor *Actor)
{
    if (Actor->bDeleteMe || Actor->bPendingDelete)
        return;
    if ((Actor->bStatic || Actor->bIsVolume) && !GIsEditor)
        return;
    NumActors++;
    INT MinX, MaxX, MinY, MaxY, MinZ, MaxZ;
    GetActorCells(Actor, MinX, MaxX, MinY, MaxY, MinZ, MaxZ, 0);
    for (INT X = MinX; X <= MaxX; X++) {
        for (INT Y = MinY; Y <= MaxY; Y++) {
            for (INT Z = MinZ; Z <= MaxZ; Z++) {
                INT Location;
                FCollisionLink *&List = GetList(X, Y, Z, Location);
                if (!Available) {
                    Available = (FCollisionLink *)GMalloc->Malloc(HASH_LinksPerBlock * sizeof(FCollisionLink),
                                                                 L"FCollisionLink");
                    Blocks.AddItem(Available);
                    for (INT i = 0; i < HASH_LinksPerBlock - 1; i++)
                        Available[i].Next = &Available[i + 1];
                    Available[HASH_LinksPerBlock - 1].Next = 0;
                }
                FCollisionLink *Link = Available;
                Available = Available->Next;
                Link->Actor = Actor;
                Link->Next = List;
                Link->Location = Location;
                List = Link;
                NumLinks++;
                NumAdded++;
            }
        }
    }
    Actor->ColLocation = Actor->Location;
    Actor->ColRotation = Actor->Rotation;
}

// FCollisionHash::ActorPointCheck: the actors that a box at a place touches
FCheckResult *FCollisionHash::ActorPointCheck(FMemStack &Mem, FVector Location, FVector Extent, DWORD TraceFlags,
                                              AActor *SourceActor)
{
    FVector Min = Location - Extent;
    FVector Max = Location + Extent;
    FCheckResult *Result = 0;
    UBOOL bProjHit = 0;
    INT MinX, MaxX, MinY, MaxY, MinZ, MaxZ;
    TraceFlags |= 0x400;
    GetCell(Min, MinX, MinY, MinZ);
    GetCell(Max, MaxX, MaxY, MaxZ);
    Query++;
    for (INT X = MinX; X <= MaxX; X++) {
        for (INT Y = MinY; Y <= MaxY; Y++) {
            for (INT Z = MinZ; Z <= MaxZ; Z++) {
                INT Place;
                for (FCollisionLink *Link = GetList(X, Y, Z, Place); Link; Link = Link->Next) {
                    if (Link->Actor->CollisionTag != Query && Link->Location == Place) {
                        Link->Actor->CollisionTag = Query;
                        UPrimitive *Primitive = Link->Actor->ShouldBeTraceBy(SourceActor, TraceFlags, bProjHit);
                        if (Primitive) {
                            FCheckResult Hit(1.0f);
                            if (!Primitive->PointCheck(Hit, Link->Actor, Location, Extent, TraceFlags)) {
                                FCheckResult *New = new (GMem) FCheckResult;
                                *New = Hit;
                                New->Next = Result;
                                Result = New;
                            }
                        }
                    }
                }
            }
        }
    }
    TArray<AActor *> &Found = GetTree()->GetActors(Min, Max);
    for (INT i = 0; i < Found.Num(); i++) {
        UPrimitive *Primitive = Found(i)->ShouldBeTraceBy(SourceActor, TraceFlags, bProjHit);
        if (Primitive) {
            FCheckResult Hit(1.0f);
            if (!Primitive->PointCheck(Hit, Found(i), Location, Extent, TraceFlags)) {
                FCheckResult *New = new (GMem) FCheckResult;
                *New = Hit;
                New->Next = Result;
                Result = New;
            }
        }
    }
    return Result;
}

// Whether two boxes touch. The name is invented.
inline UBOOL BoxesTouch(const FBox &A, const FBox &B)
{
    if (A.Min.X > B.Max.X || B.Min.X > A.Max.X)
        return 0;
    if (A.Min.Y > B.Max.Y || B.Min.Y > A.Max.Y)
        return 0;
    if (A.Min.Z > B.Max.Z || B.Min.Z > A.Max.Z)
        return 0;
    return 1;
}

// FCollisionHash::ActorBoxCheck: the actors whose boxes touch a box
FCheckResult *FCollisionHash::ActorBoxCheck(FMemStack &Mem, const FVector &Center, const FVector &Extent)
{
    FFoundActor *Result = 0;
    FBox Box(Center - Extent, Center + Extent);
    INT MinX, MaxX, MinY, MaxY, MinZ, MaxZ;
    GetCell(Box.Min, MinX, MinY, MinZ);
    GetCell(Box.Max, MaxX, MaxY, MaxZ);
    Query++;
    for (INT X = MinX; X <= MaxX; X++) {
        for (INT Y = MinY; Y <= MaxY; Y++) {
            for (INT Z = MinZ; Z <= MaxZ; Z++) {
                INT Place;
                for (FCollisionLink *Link = GetList(X, Y, Z, Place); Link; Link = Link->Next) {
                    if (Link->Actor->CollisionTag != Query && Link->Location == Place) {
                        Link->Actor->CollisionTag = Query;
                        if (BoxesTouch(Box, Link->Actor->GetPrimitive(0)->GetCollisionBoundingBox(Link->Actor))) {
                            FFoundActor *New = new (GMem) FFoundActor;
                            New->Actor = Link->Actor;
                            New->Next = Result;
                            Result = New;
                        }
                    }
                }
            }
        }
    }
    TArray<AActor *> &Found = GetTree()->GetActors(Box.Min, Box.Max);
    for (INT i = 0; i < Found.Num(); i++) {
        if (BoxesTouch(Box, Found(i)->GetPrimitive(0)->GetCollisionBoundingBox(Found(i)))) {
            FFoundActor *New = new (GMem) FFoundActor;
            New->Actor = Found(i);
            New->Next = Result;
            Result = New;
        }
    }
    return (FCheckResult *)Result;
}

// AABTActorTree::GetActors and GetLineActors stand in the class; so does FCollisionHash::GetList.
TArray<AActor *> &(AABTActorTree::*GGetActors)(const FVector &, const FVector &) = &AABTActorTree::GetActors;
TArray<AActor *> &(AABTActorTree::*GGetLineActors)(const FVector &, const FVector &) = &AABTActorTree::GetLineActors;
FCollisionLink *&(FCollisionHash::*GGetList)(INT, INT, INT, INT &) = &FCollisionHash::GetList;
