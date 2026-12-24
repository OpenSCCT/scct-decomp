// actor_overlap.cpp -- whether an actor is a brush, and whether two actors overlap
#include "../level/check_result.h"
#include "../level/primitive.h"
#include "../object/class.h"
#include "level_infos.h"
#include "projector.h"
#include "volumes.h"

// AActor::IsBrush: whether the actor is a brush with a model. The name is that of the Versus function.
UBOOL AActor::IsBrush() const
{
    return Brush && IsA(ABrush::StaticClass());
}

// AActor::IsVolumeBrush: whether the actor is a volume with a model. The name is that of the Versus function.
UBOOL AActor::IsVolumeBrush() const
{
    return Brush && IsA(AVolume::StaticClass());
}

// AActor::IsOverlapping: whether two actors overlap. A projector or a volume is tested with its own shape, all others
// as cylinders. When this actor is the projector or the volume, the test uses its own place in both parts, so it
// finds itself. The name is that of the Versus function.
UBOOL AActor::IsOverlapping(AActor *Other, FCheckResult *Hit)
{
    if (IsBrush() && Other->IsBrush()) {
        return 0;
    }
    if (Other == Level) {
        return 0;
    }

    FCheckResult Result;
    if (IsA(AProjector::StaticClass()) || IsVolumeBrush()) {
        return GetPrimitive()->PointCheck(Result, this, Location, GetCylinderExtent(), 0) == 0;
    }
    if (Other->IsA(AProjector::StaticClass()) || Other->IsVolumeBrush()) {
        return Other->GetPrimitive()->PointCheck(Result, Other, Location, GetCylinderExtent(), 0) == 0;
    }
    return Square(Location.Z - Other->Location.Z) < Square(CollisionHeight + Other->CollisionHeight)
        && Square(Location.X - Other->Location.X) + Square(Location.Y - Other->Location.Y)
            < Square(CollisionRadius + Other->CollisionRadius);
}
