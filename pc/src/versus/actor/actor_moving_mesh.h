// actor_moving_mesh.h -- AActor::IsMovingMesh in line
#ifndef VERSUS_ACTOR_ACTOR_MOVING_MESH_H
#define VERSUS_ACTOR_ACTOR_MOVING_MESH_H

#include "actor.h"

// Whether the actor is a mover with a mesh that others can touch.
inline UBOOL AActor::IsMovingMesh() const
{
    return bCollideActors && StaticMesh && bIsAMover;
}

#endif
