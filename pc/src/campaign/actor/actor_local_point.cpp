// actor_local_point.cpp -- a point of the level as an actor sees it
#include "actor.h"

// AActor::ToLocal
FVector AActor::ToLocal(const FVector &Point) const
{
    return (Point - Location).TransformVectorBy(GMath.UnitCoords / Rotation);
}
