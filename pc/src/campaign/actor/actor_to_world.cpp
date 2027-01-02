// actor_to_world.cpp -- AActor: a place in the axes of an actor
#include "../math/core_math.h"
#include "actor.h"

// AActor::ToWorld: the world place of a place in the axes of the actor. The name is that of the script native that calls
// it.
FVector AActor::ToWorld(const FVector &Local) const
{
    return Local.TransformVectorBy(GMath.UnitCoords * Rotation) + Location;
}
