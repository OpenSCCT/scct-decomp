// actor_to_world_inline.h -- the body of AActor::ToWorld(const FVector &), for the sources that had it in view
//
// VIEW: part of class AActor, to be joined with actor.h. Retail keeps one shared copy of the function (0x2ece0), which
// shows that a header held it.
#ifndef CAMPAIGN_ACTOR_ACTOR_TO_WORLD_INLINE_H
#define CAMPAIGN_ACTOR_ACTOR_TO_WORLD_INLINE_H

#include "actor.h"
#include "../math/coords_rotator_inline.h"

// Takes a place beside the actor to the place in the level.
inline FVector AActor::ToWorld(const FVector &Local) const
{
    return Local.TransformVectorBy(GMath.UnitCoords * Rotation) + Location;
}

#endif // CAMPAIGN_ACTOR_ACTOR_TO_WORLD_INLINE_H
