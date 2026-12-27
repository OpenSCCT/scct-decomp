// projectile.h -- AProjectile
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// ShrinkHitActor.
#ifndef VERSUS_ACTOR_PROJECTILE_H
#define VERSUS_ACTOR_PROJECTILE_H

#include "actor.h"

// Engine.Projectile, 0x324 bytes
class AProjectile : public AActor {
public:
    virtual ~AProjectile();
    virtual void BoundProjectileVelocity();
    virtual UBOOL ShrinkHitActor(AActor *HitActor);
    virtual void ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal);
    virtual void Explode(const FVector &HitLocation, const FVector &HitNormal);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execExplode(FFrame &Stack, void *const Result);
    void execNativeTouch(FFrame &Stack, void *const Result);

    FLOAT ProjectileSpeed;
    FLOAT MaxSpeed;
    FLOAT TossZ;
    FLOAT ExploWallOut;
    FLOAT Damage;
    FLOAT DamageRadius;
    FLOAT MomentumTransfer;
    USound *SpawnSound;
    USound *ImpactSound;
    BYTE MyDamageType;
    BITFIELD bSwitchToZeroCollision : 1;
};

#endif
