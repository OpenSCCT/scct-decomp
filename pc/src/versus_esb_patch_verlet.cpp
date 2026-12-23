// versus_esb_patch_verlet.cpp -- UESBPatch::Verlet
#include "versus_esb_patch.h"

// RVA 0x9b130, vtable slot 40 (LTCG unit)
void UESBPatch::Verlet()
{
    for (INT i = 0; i < NumParticles; i++) {
        FESBParticle &P = Particles[i];
        if (!(P.Flags & 1)) {
            FVector Accel = P.Acceleration * (DeltaTime * DeltaTime);
            FVector Old;
            Old = P.Location;
            P.Location = P.Location * 2.f - P.OldLocation + Accel;
            P.OldLocation = Old;
            // FAKEMATCH: a factor the compiler folds away; what the original multiplied is unknown
            P.OldLocation += (P.Location - P.OldLocation) * (1.f * Damping);
            P.Location = P.Location.BoundToCube(1000.f);
            P.OldLocation = P.OldLocation.BoundToCube(1000.f);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_Verlet(UESBPatch *P)
{
    Escape((void *)&GMath_Zero);
    P->UESBPatch::Verlet();
}
