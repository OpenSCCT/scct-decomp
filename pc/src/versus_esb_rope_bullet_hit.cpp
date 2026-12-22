// versus_esb_rope_bullet_hit.cpp -- the push that a bullet gives to a rope
#include "versus_esb_classes.h"

// UESBRope::BulletHit: pushes the two particles that the last line check hit
void UESBRope::BulletHit(const FVector &Momentum)
{
    if (HitParticles[0] != INDEX_NONE && HitParticles[1] != INDEX_NONE) {
        FVector Impulse = Owner->WorldToLocal().TransformNormal(Momentum * HitDamping);
        Impulse.Normalize(((AESoftBodyActor *)Owner)->BulletHitFactor * 1000.0f);
        AddImpulse(HitParticles[0], Impulse);
        AddImpulse(HitParticles[1], Impulse);
        HitParticles[0] = INDEX_NONE;
        HitParticles[1] = INDEX_NONE;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_EsbBulletHit(EInternal *Memory) { Escape(new (Memory) UESBRope); }
