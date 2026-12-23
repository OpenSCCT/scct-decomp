// versus_esb_patch_collision.cpp -- UESBPatch::CollideCylinder
#include "versus_esb_patch.h"

// RVA 0x9b310, vtable slot 43 (LTCG unit)
UBOOL UESBPatch::CollideCylinder(INT ParticleIndex, INT ColliderIndex, FLOAT HalfHeight, FLOAT Radius)
{
    FESBCollider &C = Colliders[ColliderIndex];
    FVector &ActorVelocity = C.Velocity;
    FVector &Loc = Particles[ParticleIndex].Location;
    FLOAT Top = C.Location.Z + HalfHeight;
    FLOAT Bottom = C.Location.Z - HalfHeight;
    FVector Delta(Loc.X - C.Location.X, Loc.Y - C.Location.Y, 0.f);
    FLOAT Dist = appSqrt(Delta.X * Delta.X + Delta.Y * Delta.Y);
    if (Loc.Z < Top && Loc.Z > Bottom && Dist < Radius) {
        FLOAT DistRadial = Radius - Dist;
        FLOAT DistTop = Top - Loc.Z;
        FLOAT DistBottom = Loc.Z - Bottom;
        if (DistTop < DistRadial && DistTop < DistBottom)
            Loc.Z += DistTop;
        else if (DistBottom < DistRadial && DistBottom < DistTop)
            Loc.Z -= DistBottom;
        else
            Loc += Delta.SafeNormal() * DistRadial;
        Loc = Loc.BoundToCube(1000.f);
        NotifyCollision(ParticleIndex, ActorVelocity);
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_Collide(UESBPatch *P, INT A, INT B, FLOAT H, FLOAT R)
{
    Escape((void *)&GMath_Zero);
    P->UESBPatch::CollideCylinder(A, B, H, R);
}
