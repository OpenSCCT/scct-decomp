// rope_shape.cpp -- the points of a rope and the bounds around them
#include "../script/script_frame.h"
#include "../core/array_archive.h"
#include "../level/level.h"
#include "rope_actor.h"

// UERope::VirtualSlot32: gives the points back. The slot has no known name.
void UERope::VirtualSlot32()
{
    if (Points)
        GMalloc->Free(Points);
}

// UERope::GetRenderBoundingBox
FBox UERope::GetRenderBoundingBox(const AActor *Owner)
{
    return BoundingBox;
}

// UERope::GetRenderBoundingSphere
FSphere UERope::GetRenderBoundingSphere(const AActor *Owner)
{
    return BoundingSphere;
}

// UERope::GetCollisionBoundingBox
FBox UERope::GetCollisionBoundingBox(const AActor *Owner)
{
    return BoundingBox.TransformBy(Owner->LocalToWorld());
}

// UERope::PostLoad
void UERope::PostLoad()
{
    UObject::PostLoad();
    BoundingBox.Init();
    for (INT i = 0; i < NumLinks + 1; i++)
        BoundingBox += Points[i];
    BoundingSphere = FSphere(BoundingBox.GetCenter(), BoundingBox.GetExtent().Size());
}

// UERope::SetPoints: takes the points over from the world into the space of the actor. The name is invented.
void UERope::SetPoints(AERopeActor *Owner, const FVector *WorldPoints)
{
    FMatrix WorldToLocal = Owner->WorldToLocal();
    for (INT i = 0; i < NumLinks + 1; i++)
        Points[i] = WorldToLocal.TransformFVector(WorldPoints[i]);
    BoundingBox.Init();
    for (INT i = 0; i < NumLinks + 1; i++)
        BoundingBox += Points[i];
    BoundingSphere = FSphere(BoundingBox.GetCenter(), BoundingBox.GetExtent().Size());
    Owner->ClearRenderData();
    BuildRenderData(Owner);
}

// UERope::Serialize
void UERope::Serialize(FArchive &Ar)
{
    UPrimitive::Serialize(Ar);
    Ar << NumLinks;
    if (NumLinks > 0 && !Points)
        AllocatePoints();
    for (INT i = 0; i <= NumLinks; i++)
        Ar << Points[i];
    if (!Ar.IsSaving() && !Ar.IsLoading())
        Ar << VertexStream << IndexBuffer;
}

// AERopeActor::SetPoints: hands the points on to the rope. The name is invented.
void AERopeActor::SetPoints(const FVector *WorldPoints)
{
    if (Rope)
        Rope->SetPoints(this, WorldPoints);
}

// AERopeActor::Spawned: makes the rope.
void AERopeActor::Spawned()
{
    Rope = new(XLevel) UERope(nbSeg);
}

// AERopeActor::execIsRolledNative
void AERopeActor::execIsRolledNative(FFrame &Stack, void *const Result)
{
    P_FINISH;
    *(UBOOL *)Result = Rope ? Rope->IsRolled() : 0;
}

// UERope::UERope: the class makes its default object with this one.
void MakeDefaultRope(void *Place)
{
    new (Place) UERope;
}
