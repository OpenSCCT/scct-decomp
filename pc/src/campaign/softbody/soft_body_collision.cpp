// soft_body_collision.cpp -- a soft body against the actors that touch it
#include "../math/particle_motion.h"
#include "soft_body.h"

// UESoftBody::CollideParticle (slot 47): pushes a particle out of an actor's cylinder and gives it part of the
// actor's velocity. Returns whether it was inside. The name is invented.
UBOOL UESoftBody::CollideParticle(INT Index, INT ColliderIndex, FLOAT Radius, FLOAT Height)
{
    FESBCollider &Collider = Colliders(ColliderIndex);
    FESBParticle &Particle = Particles(Index);
    const FVector &Center = Collider.Actor->Location;
    FVector Point = LocalToWorld.TransformFVector(Particle.Location);
    if (PushOutOfCylinder(Point, Center, Radius, Height)) {
        Point = WorldToLocal.TransformFVector(Point);
        Particle.Location = Point;
        AddImpulse(Index, Collider.Velocity * CollRepulse);
        return 1;
    }
    return 0;
}
