// versus_level_move_actor_link.cpp -- bodies ULevel::MoveActor needs in the link
//
// Not a reconstruction and never a unit: the link takes register conventions from these bodies.
#define VERSUS_ROTATOR_ADD_TO_CALLED   // retail calls the copy out of line
#define VERSUS_ROTATOR_EQUAL_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_level_collision_layout.h"

// 0x40ff0 (versus_vd3_item_0156.cpp)
__declspec(noinline) FCoords &FCoords::operator/=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, C, S), FVector(0.f, -S, C));
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.f, -S), GMath_UnitY, FVector(S, 0.f, C));
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, -S, 0.f), FVector(S, C, 0.f), GMath_UnitZ);
    return *this;
}

// 0x411a0 (versus_vd3_item_0156.cpp)
__declspec(noinline) FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}

void DropFromLeaf(ULevel *Level, INT Leaf, AActor *Actor);      // name invented

// FAKEMATCH: the original is 0x90de0, which takes the actor out of the lists of its leaves
__declspec(noinline) void AActor::ClearRenderData()
{
    RenderRevision++;
    if (LatentFloat)
        for (INT i = 0; i < Leaves.Num(); i++)
            DropFromLeaf(XLevel, Leaves(i), this);
}

// 0x92d00 (versus_vd4_item_0338.cpp)
__declspec(noinline) FCoords FCoords::operator*(const FCoords &Coords) const
{
    return FCoords(*this) *= Coords;
}

inline FBox ExpandedBox(const FBox &Box, FLOAT W)
{
    return FBox(Box.Min - FVector(W, W, W), Box.Max + FVector(W, W, W));
}

void EnterActor(FOctreeNode *Node, AActor *Actor, FCollisionOctree *Octree,
                const FOctreeNodeBounds *Bounds, UBOOL bSingleNode);    // name invented

// FAKEMATCH: the original is 0x1198a0, which calls 0x1184c0 or 0x118530 where this calls EnterActor
__declspec(noinline) void FCollisionOctree::AddActor(AActor *Actor)
{
    if (!Actor || Actor->bAutoAlignToTerrain || Actor->bGameRelevant)
        return;
    if (Actor->OctreeNodes.Num() > 0)
        RemoveActor(Actor);
    Actor->OctreeBox = Actor->GetPrimitive()->GetCollisionBoundingBox(Actor);
    Actor->OctreeBox = ExpandedBox(Actor->OctreeBox, 4.2f);
    Actor->OctreeBoxRadii = (Actor->OctreeBox.Max - Actor->OctreeBox.Min) * 0.5f;
    Actor->OctreeBoxCenter = Actor->OctreeBox.Min + Actor->OctreeBoxRadii;
    if (!(Actor->OctreeBox.Max.X < -262144.f || Actor->OctreeBox.Min.X > 262144.f
          || Actor->OctreeBox.Max.Y < -262144.f || Actor->OctreeBox.Min.Y > 262144.f
          || Actor->OctreeBox.Max.Z < -262144.f || Actor->OctreeBox.Min.Z > 262144.f))
        EnterActor(RootNode, Actor, this, &RootNodeBounds, Actor->StaticMesh == 0);
}

// 0x57830 (versus_scene_render_memory.cpp)
__declspec(noinline) void FMemStack::FreeChunks(FTaggedMemory *NewTopChunk)
{
    while (TopChunk != NewTopChunk) {
        FTaggedMemory *RemoveChunk = TopChunk;
        TopChunk = TopChunk->Next;
        RemoveChunk->Next = UnusedChunks;
        UnusedChunks = RemoveChunk;
    }
    if (TopChunk) {
        Top = TopChunk->Data;
        End = Top + TopChunk->DataSize;
    } else {
        Top = 0;
        End = 0;
    }
}

// 0x81810 (versus_vd3_item_0307.cpp)
__declspec(noinline) FRotationMatrix::FRotationMatrix(const FRotator &Rot)
{
    FLOAT SR, SP, SY, CR, CP, CY;
    GMath.SinCos(Rot.Yaw, &SY, &CY);
    GMath.SinCos(Rot.Pitch, &SP, &CP);
    GMath.SinCos(Rot.Roll, &SR, &CR);

    M[0][0] = CP * CY;
    M[0][1] = CP * SY;
    M[0][2] = SP;
    M[0][3] = 0.f;

    M[1][0] = SR * SP * CY - CR * SY;
    M[1][1] = SR * SP * SY + CR * CY;
    M[1][2] = -SR * CP;
    M[1][3] = 0.f;

    M[2][0] = -(CR * SP * CY + SR * SY);
    M[2][1] = CY * SR - CR * SP * SY;
    M[2][2] = CR * CP;
    M[2][3] = 0.f;

    M[3][0] = 0.f;
    M[3][1] = 0.f;
    M[3][2] = 0.f;
    M[3][3] = 1.f;
}

// 0x11dc50 (versus_vd6_item_0389.cpp)
struct AActor_eventEncroachingOn_Parms {
    AActor *Other;
    UBOOL   ReturnValue;
};

__declspec(noinline) UBOOL AActor::eventEncroachingOn(AActor *Other)
{
    AActor_eventEncroachingOn_Parms Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_EncroachingOn)) {
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_EncroachingOn, 0), &Parms, 0);
    }
    return Parms.ReturnValue;
}

// 0x91680 (versus_vd3_item_0331.cpp)
__declspec(noinline) UBOOL ActorsRelated_91680(AActor *A, AActor *B)
{
    for (; A; A = A->Base) {
        if (A == B)
            return 1;
        if (A && B && A->JoinedTag == B->JoinedTag && A->JoinedTag)
            return 1;
    }
    return 0;
}

// 0x11dd40 (versus_vd6_item_0389.cpp)
__declspec(noinline) UBOOL FRotator::operator==(const FRotator &R) const
{
    return Pitch == R.Pitch && Yaw == R.Yaw && Roll == R.Roll;
}

// 0x40910 (versus_vd3_item_0154.cpp)
__declspec(noinline) FRotator FRotator::operator+=(const FRotator &R)
{
    Pitch += R.Pitch;
    Yaw += R.Yaw;
    Roll += R.Roll;
    return *this;
}

// 0x406b0 (versus_vd3_item_0152.cpp)
__declspec(noinline) FVector FVector::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}

// 0xc20f0 (versus_pawn_emitter_casts.cpp)
template<> __declspec(noinline) APawn *Cast<APawn>(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == &APawn::PrivateStaticClass)
                return (APawn *)Object;
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_MoveActorLink(AActor *Actor, FCollisionOctree *Octree, FCoords *Coords)
{
    Actor[0].ClearRenderData();
    Escape(Actor);
    Actor[1].ClearRenderData();
    Octree[0].AddActor(Actor);
    Escape(Octree);
    Octree[1].AddActor(Actor + 1);
    if (Actor[0].Rotation == Actor[1].Rotation)
        Escape(Actor);
    if (Actor[1].Rotation == Actor[2].Rotation)
        Escape(Actor);
    Actor[0].Rotation += Actor[1].Rotation;
    Escape(Actor);
    Actor[1].Rotation += Actor[2].Rotation;
    Actor[0].Location -= Actor[1].Location;
    Escape(Actor);
    Actor[1].Location -= Actor[2].Location;
    Escape(Cast<APawn>(Actor));
    Escape(Cast<APawn>(Actor + 1));
    Coords[0] = Coords[1] * Coords[2];
    Escape(Coords);
    Coords[3] = Coords[4] * Coords[5];
    new(Coords) FRotationMatrix(Actor[0].Rotation);
    Escape(Coords);
    new(Coords + 2) FRotationMatrix(Actor[1].Rotation);
    if (Actor[0].eventEncroachingOn(Actor + 1))
        Escape(Actor);
    if (Actor[1].eventEncroachingOn(Actor))
        Escape(Actor);
    if (ActorsRelated_91680(Actor, Actor + 1))
        Escape(Actor);
    if (ActorsRelated_91680(Actor + 1, Actor))
        Escape(Actor);
}

void Driver_FreeChunks(FMemStack *Mem, FMemStack::FTaggedMemory *Chunk)
{
    Escape(&FMemStack::UnusedChunks);
    Mem->FreeChunks(Chunk);
}
