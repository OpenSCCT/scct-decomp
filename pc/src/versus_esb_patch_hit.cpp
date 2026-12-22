// versus_esb_patch_hit.cpp -- pushing an ESBPatch around when a bullet hits it
#include "versus_esb_bodies.h"

// UESBPatch::BulletHit: pushes the particles that LineCheck marked, then forgets them
void UESBPatch::BulletHit(const FVector &Momentum)
{
    FVector Impulse = Owner->WorldToLocal().TransformNormal(Momentum * HitDamping);
    Impulse.Normalize(((AESoftBodyActor *)Owner)->BulletHitFactor * 100.f);
    for (INT i = 0; i < 4; i++) {
        if (HitParticles[i] != INDEX_NONE) {
            AddImpulse(HitParticles[i], Impulse);
            HitParticles[i] = INDEX_NONE;
        }
    }
}
