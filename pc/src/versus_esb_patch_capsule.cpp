// versus_esb_patch_capsule.cpp -- UESBPatch::CollideCapsule
#include "versus_esb_patch.h"

// RVA 0x9b4a0, vtable slot 44 (LTCG unit)
UBOOL UESBPatch::CollideCapsule(INT ParticleIndex, INT ColliderIndex, const FVector &Start, const FVector &End, FLOAT Radius)
{
    FVector &Loc = Particles[ParticleIndex].Location;
    FLOAT T = 0.f;
    if (PointSegmentDist_52400(Start, End, Loc, T) < Radius) {
        FVector Closest = Start + (End - Start) * T;
        if (Loc != Closest)
            Loc = Closest + (Loc - Closest).UnsafeNormal() * Radius;
        else
            Loc.X += 0.1f;
        Loc = Loc.BoundToCube(1000.f);
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_Capsule(UESBPatch *P, INT A, INT B, const FVector *V, FLOAT R)
{
    Escape((void *)&GMath_Zero);
    P->UESBPatch::CollideCapsule(A, B, V[0], V[1], R);
}
