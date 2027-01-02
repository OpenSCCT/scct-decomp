// soft_body_link_collision.cpp -- the links of a soft body against the actors that touch it
#include "../math/app_math.h"
#include "soft_body.h"

// FAKEMATCH: the original is FVector::operator*(FLOAT), which stands in line here. Our build calls the operator of
// math/core_math.h behind this many conditions.
static __forceinline FVector Scaled(const FVector &V, FLOAT Scale)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

// UESoftBody::CollideLink (slot 48): moves both ends of a link when its middle is inside of an actor's cylinder, by the
// shortest way: up, down or to the side. The ends get part of the actor's velocity. Returns whether it was inside. The
// name is invented.
UBOOL UESoftBody::CollideLink(INT A, INT B, INT ColliderIndex, FLOAT Height, FLOAT Radius)
{
    FESBParticle &First = Particles(A);
    FESBCollider &Collider = Colliders(ColliderIndex);
    const FVector &Center = Collider.Actor->Location;
    FESBParticle &Second = Particles(B);
    if (First.IsFixed() && Second.IsFixed())
        return 0;

    FVector FirstPlace = LocalToWorld.TransformFVector(First.Location);
    FVector SecondPlace = LocalToWorld.TransformFVector(Second.Location);
    FVector Middle = (FirstPlace + SecondPlace) * 0.5f;
    FLOAT Top = Center.Z + Height - 20.f;
    FLOAT Bottom = Center.Z - Height;
    FVector Delta(Middle.X - Center.X, Middle.Y - Center.Y, 0.f);
    FLOAT Distance = Delta.Size2D();
    if (Middle.Z < Top && Middle.Z > Bottom && Distance < Radius) {
        FLOAT Inside = Radius - Distance;
        FLOAT Up = Top - Middle.Z;
        FLOAT Down = Middle.Z - Bottom;
        if (Up < Inside && Up < Down) {
            if (!First.IsFixed())
                FirstPlace.Z += Up;
            if (!Second.IsFixed())
                SecondPlace.Z += Up;
        } else if (Down < Inside && Down < Up) {
            if (!First.IsFixed())
                FirstPlace.Z -= Down;
            if (!Second.IsFixed())
                SecondPlace.Z -= Down;
        } else {
            if (!First.IsFixed())
                FirstPlace += Scaled(Delta.SafeNormal(), Inside);
            if (!Second.IsFixed())
                SecondPlace += Scaled(Delta.SafeNormal(), Inside);
        }
        First.Location = WorldToLocal.TransformFVector(FirstPlace);
        Second.Location = WorldToLocal.TransformFVector(SecondPlace);
        AddImpulse(A, Collider.Velocity * CollRepulse * 0.5f);
        AddImpulse(B, Collider.Velocity * CollRepulse * 0.5f);
        return 1;
    }
    return 0;
}
