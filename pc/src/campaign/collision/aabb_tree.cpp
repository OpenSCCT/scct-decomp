// aabb_tree.cpp -- AABT, a tree of axis-aligned boxes over the actors and the climbable edges of a level
#include "world_tree_views.h"
#include "../actor/actor.h"
#include "../engine/engine.h"
#include "../level/primitive.h"
#include "../mesh/static_mesh.h"
#include "../core/array_archive.h"
#include "../core/sort.h"
#include "../level/level.h"
#include "geometric_edges.h"

AABT *GSerializedTree;                  // 0x1120b74c, the tree whose leaves an archive stores; name invented

// IntersectBoxes: the box that two boxes share. The result tells whether there is one. The name is invented.
UBOOL IntersectBoxes(FVector &OutMin, FVector &OutMax, const FVector &Min1, const FVector &Max1, const FVector &Min2,
                     const FVector &Max2)
{
    if (Min2.X > Max1.X || Max2.X <= Min1.X || Min2.Y > Max1.Y || Max2.Y <= Min1.Y || Min2.Z > Max1.Z
        || Max2.Z <= Min1.Z) {
        return 0;
    }
    OutMax.X = Min(Max2.X, Max1.X);
    OutMax.Y = Min(Max2.Y, Max1.Y);
    OutMax.Z = Min(Max2.Z, Max1.Z);
    OutMin.X = Max(Min2.X, Min1.X);
    OutMin.Y = Max(Min2.Y, Min1.Y);
    OutMin.Z = Max(Min2.Z, Min1.Z);
    return 1;
}

// ClipLine
//
// Cuts off the part of a line that lies beyond a plane across one axis. Side is 1 or -1. The result is 0 when the
// whole line lies beyond it. The name is invented.
UBOOL ClipLine(FVector &Start, FVector &End, INT Axis, FLOAT Side, FLOAT Plane)
{
    FLOAT StartDist = (Start[Axis] - Plane) * Side;
    FLOAT EndDist = (End[Axis] - Plane) * Side;
    UBOOL bStartIn = StartDist <= 0.0f;
    UBOOL bEndIn = EndDist <= 0.0f;
    if (bStartIn ^ bEndIn) {
        if (bStartIn) {
            FLOAT Alpha = Abs(EndDist) / (Abs(StartDist) + Abs(EndDist));
            FVector Delta;
            Delta = Start - End;
            Delta *= Alpha;
            End = End + Delta;
        } else {
            FLOAT Alpha = Abs(StartDist) / (Abs(StartDist) + Abs(EndDist));
            FVector Delta;
            Delta = End - Start;
            Delta *= Alpha;
            Start = Start + Delta;
        }
        return 1;
    } else if (bStartIn && bEndIn) {
        return 1;
    }
    return 0;
}

// AABTParentNode::CollectLineAcross: goes down on both sides of the plane that the line crosses. The name is invented.
void AABTParentNode::CollectLineAcross(AABT *Tree, const FVector &Start, const FVector &End, INT Axis)
{
    FLOAT StartDist;
    FLOAT EndDist;
    if (Axis == 0) {
        StartDist = Start.X - Plane;
        EndDist = End.X - Plane;
    } else if (Axis == 1) {
        StartDist = Start.Y - Plane;
        EndDist = End.Y - Plane;
    } else {
        StartDist = Start.Z - Plane;
        EndDist = End.Z - Plane;
    }
    UBOOL bStartBelow = StartDist < 0.0f;
    UBOOL bEndBelow = EndDist < 0.0f;
    if (bStartBelow ^ bEndBelow) {
        FLOAT Alpha = Abs(StartDist) / (Abs(StartDist) + Abs(EndDist));
        FVector Middle = (End - Start) * Alpha;
        Middle = Middle + Start;
        if (bStartBelow) {
            if (Children[0]) {
                Children[0]->CollectLine(Tree, Start, Middle);
            }
            if (Children[1]) {
                Children[1]->CollectLine(Tree, Middle, End);
            }
        } else {
            if (Children[1]) {
                Children[1]->CollectLine(Tree, Start, Middle);
            }
            if (Children[0]) {
                Children[0]->CollectLine(Tree, Middle, End);
            }
        }
    } else if (bStartBelow && bEndBelow) {
        if (Children[0]) {
            Children[0]->CollectLine(Tree, Start, End);
        }
    } else {
        if (Children[1]) {
            Children[1]->CollectLine(Tree, Start, End);
        }
    }
}

// AABT::GetMemorySize
INT AABT::GetMemorySize()
{
    INT Size = sizeof(*this) + Objects.ArrayMax * sizeof(AABTObject *);
    for (INT i = 0; i < Objects.Num(); i++) {
        Size += Objects(i)->GetMemorySize();
    }
    if (Root) {
        Size += Root->GetMemorySize();
    }
    return Size;
}

// operator<<: stores an object of a tree behind the number of its class.
FArchive &operator<<(FArchive &Ar, AABTObject *&Object)
{
    if (Ar.IsLoading()) {
        BYTE Type;
        Ar << Type;
        switch (Type) {
            case AABT_Pole:
                Object = new (L"GEPole") GEPole;
                break;
            case AABT_Fence:
                Object = new (L"GEFence") GEFence;
                break;
            case AABT_HandOverHand:
                Object = new (L"GEHandOverHand") GEHandOverHand;
                break;
            case AABT_Poutre:
                Object = new (L"GEPoutre") GEPoutre;
                break;
            case AABT_LedgeGrab:
                Object = new (L"GELedgeGrab") GELedgeGrab;
                break;
            case AABT_NarrowLadder:
                Object = new (L"GENarrowLadder") GENarrowLadder;
                break;
            case AABT_Pipe:
                Object = new (L"GEPipe") GEPipe;
                break;
            case AABT_NarrowGap:
                Object = new (L"GENarrowGap") GENarrowGap;
                break;
            case AABT_Rapel:
                Object = new (L"GERapel") GERapel;
                break;
            case AABT_ZipLine:
                Object = new (L"GEZipLine") GEZipLine;
                break;
            case AABT_Actor:
                Object = new (L"CollisionActor") CollisionActor;
                break;
            default:
                return Ar;
        }
    } else {
        BYTE Type = Object->GetType();
        Ar << Type;
    }
    Object->Serialize(Ar);
    return Ar;
}

// AABT::CollectBox: puts the objects that a box may touch on the stack. The name is invented.
UBOOL AABT::CollectBox(const FVector &Min, const FVector &Max)
{
    if (Root) {
        StackTop = StackData;
        FVector ClippedMin;
        FVector ClippedMax;
        if (IntersectBoxes(ClippedMin, ClippedMax, BoundsMin, BoundsMax, Min, Max)) {
            Root->CollectBox(this, ClippedMin, ClippedMax);
        }
    }
    return Root && StackTop != StackData;
}

// ClipLineToBox
//
// Copies the part of a line that lies in a box. The result is 0 when there is none, 1 when it is the whole line and
// 2 when a part was cut off. The name is invented.
INT ClipLineToBox(FVector &OutStart, FVector &OutEnd, const FVector &Min, const FVector &Max, const FVector &Start,
                  const FVector &End)
{
    INT BelowX = 0;
    INT AboveX = 0;
    INT BelowY = 0;
    INT AboveY = 0;
    INT BelowZ = 0;
    INT AboveZ = 0;
    OutStart = Start;
    OutEnd = End;
    if (OutStart.X < Min.X) {
        BelowX = 1;
    }
    if (OutStart.X > Max.X) {
        AboveX = 1;
    }
    if (OutStart.Y < Min.Y) {
        BelowY = 1;
    }
    if (OutStart.Y > Max.Y) {
        AboveY = 1;
    }
    if (OutStart.Z < Min.Z) {
        BelowZ = 1;
    }
    if (OutStart.Z > Max.Z) {
        AboveZ = 1;
    }
    if (OutEnd.X < Min.X) {
        BelowX++;
    }
    if (OutEnd.X > Max.X) {
        AboveX++;
    }
    if (OutEnd.Y < Min.Y) {
        BelowY++;
    }
    if (OutEnd.Y > Max.Y) {
        AboveY++;
    }
    if (OutEnd.Z < Min.Z) {
        BelowZ++;
    }
    if (OutEnd.Z > Max.Z) {
        AboveZ++;
    }
    if (BelowX + AboveX + BelowY + AboveY + BelowZ + AboveZ == 0) {
        return 1;
    }
    if (BelowX == 2 || AboveX == 2 || BelowY == 2 || AboveY == 2 || BelowZ == 2 || AboveZ == 2) {
        return 0;
    }
    if (BelowX && !ClipLine(OutStart, OutEnd, 0, -1.0f, Min.X)) {
        return 0;
    }
    if (AboveX && !ClipLine(OutStart, OutEnd, 0, 1.0f, Max.X)) {
        return 0;
    }
    if (BelowY && !ClipLine(OutStart, OutEnd, 1, -1.0f, Min.Y)) {
        return 0;
    }
    if (AboveY && !ClipLine(OutStart, OutEnd, 1, 1.0f, Max.Y)) {
        return 0;
    }
    if (BelowZ && !ClipLine(OutStart, OutEnd, 2, -1.0f, Min.Z)) {
        return 0;
    }
    if (AboveZ && !ClipLine(OutStart, OutEnd, 2, 1.0f, Max.Z)) {
        return 0;
    }
    return 2;
}

// operator<<: stores which object of the tree a leaf names.
FArchive &operator<<(FArchive &Ar, AABTObjectRef &Ref)
{
    if (Ar.IsLoading()) {
        Ref.Object = GSerializedTree->LoadObject(Ar);
    } else {
        GSerializedTree->SaveObject(Ar, Ref.Object);
    }
    return Ar;
}

// AABT::CollectLine: puts the objects that a line may touch on the stack. The name is invented.
UBOOL AABT::CollectLine(const FVector &Start, const FVector &End)
{
    if (Root) {
        StackTop = StackData;
        FVector ClippedStart;
        FVector ClippedEnd;
        if (ClipLineToBox(ClippedStart, ClippedEnd, BoundsMin, BoundsMax, Start, End)) {
            Root->CollectLine(this, ClippedStart, ClippedEnd);
        }
    }
    return Root && StackTop != StackData;
}

// AABT::AABT
AABT::AABT()
{
    Root = 0;
    BoundsMin = FVector(0, 0, 0);
    BoundsMax = FVector(0, 0, 0);
    unk_2c = 1.0f;
    unk_30 = 100.0f;
    StackTop = StackData = (AABTObjectRef *)GMalloc->Malloc(sizeof(AABTObjectRef), L"AABT");
    StackEnd = StackData + 1;
}

// AABT::~AABT
AABT::~AABT()
{
    delete Root;
    for (INT i = 0; i < Objects.Num(); i++) {
        GMalloc->Free(Objects(i));
    }
    GMalloc->Free(StackData);
}

// operator<<: stores a box of a tree behind the number of its class.
FArchive &operator<<(FArchive &Ar, AABTNode *&Node)
{
    if (Ar.IsLoading()) {
        BYTE Type;
        Ar << Type;
        switch (Type) {
            case 2:
                Node = new (L"AABTParentNodeX") AABTParentNodeX;
                break;
            case 4:
                Node = new (L"AABTParentNodeY") AABTParentNodeY;
                break;
            case 8:
                Node = new (L"AABTParentNodeZ") AABTParentNodeZ;
                break;
            case 16:
                Node = new (L"AABTLeafNode") AABTLeafNode;
                break;
            case 1:
                return Ar;
            default:
                return Ar;
        }
    } else if (Node) {
        BYTE Type = Node->GetType();
        Ar << Type;
    } else {
        BYTE Type = 1;
        Ar << Type;
        return Ar;
    }
    Node->Serialize(Ar);
    return Ar;
}

// AABTParentNode::Serialize
void AABTParentNode::Serialize(FArchive &Ar)
{
    Ar << Plane;
    Ar << Children[0];
    Ar << Children[1];
}

// operator<<: stores a tree with its objects.
FArchive &operator<<(FArchive &Ar, AABT &Tree)
{
    GSerializedTree = &Tree;
    if (Ar.IsLoading()) {
        Tree.Empty();
    }
    Ar << Tree.BoundsMin << Tree.BoundsMax;
    Ar << Tree.Objects;
    Ar << Tree.Root;
    if (Ar.IsLoading()) {
        if (Tree.Root) {
            Tree.Root->SortObjects();
        }
        Tree.VirtualSlot0();
    }
    GSerializedTree = 0;
    return Ar;
}

INT CompareObjects(const void *A, const void *B);       // 0x1e26f0

// AABT::GetObjects: lists all objects in a box, each once. The name is invented.
void AABT::GetObjects(const FVector &Min, const FVector &Max, TArray<AABTObjectRef> &Found)
{
    if (CollectBox(Min, Max)) {
        for (AABTObjectRef *Object = StackData; Object != StackTop; Object++) {
            AABTObjectRef Ref = *Object;
            Found.AddItem(Ref);
        }
    }
    appQsort(Found.Data, Found.Num(), sizeof(AABTObjectRef), CompareObjects);
}

// CollisionActor::GetBounds: the box around the actor and the shapes that stand for it
void CollisionActor::GetBounds(FVector &Min, FVector &Max)
{
    FBox Box = Actor->GetPrimitive(1)->GetCollisionBoundingBox(Actor);
    if (Actor->CollisionPrimitive) {
        Box += Actor->CollisionPrimitive->GetCollisionBoundingBox(Actor);
    }
    if (Actor->bUseSimpleCol && Actor->XLevel->Engine) {
        Box += Actor->XLevel->Engine->Cylinder->GetCollisionBoundingBox(Actor);
    }
    Min = Box.Min;
    Max = Box.Max;
}

// CollisionActor::Intersect
UBOOL CollisionActor::Intersect(FVector &OutMin, FVector &OutMax, const FVector &Min, const FVector &Max)
{
    FBox Box = Actor->GetPrimitive(1)->GetCollisionBoundingBox(Actor);
    if (Actor->CollisionPrimitive) {
        Box += Actor->CollisionPrimitive->GetCollisionBoundingBox(Actor);
    }
    if (Actor->bUseSimpleCol && Actor->XLevel->Engine) {
        Box += Actor->XLevel->Engine->Cylinder->GetCollisionBoundingBox(Actor);
    }
    return IntersectBoxes(OutMin, OutMax, Box.Min, Box.Max, Min, Max);
}

// AABT::AddActor: puts an actor into the list of objects. The name is invented.
void AABT::AddActor(AActor *Actor)
{
    CollisionActor *Object = new (L"CollisionActor") CollisionActor;
    Object->Actor = Actor;
    Objects.AddItem(Object);
}
