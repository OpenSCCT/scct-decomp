// versus_projectile_velocity_shrink.cpp -- a projectile's speed limit and its answer to a touch
#include "versus_actor_tick_layout.h"

// AProjectile::BoundProjectileVelocity, 0x12f370
void AProjectile::BoundProjectileVelocity()
{
    if (Velocity.SizeSquared() > MaxSpeed * MaxSpeed) {
        Velocity = Velocity.SafeNormal();
        Velocity *= MaxSpeed;
    }
}

// AProjectile::ShrinkHitActor, 0x12d180: gives up the projectile's own cylinder when it is what
// keeps the projectile from passing HitActor.
UBOOL AProjectile::ShrinkHitActor(AActor *HitActor)
{
    if (bSwitchToZeroCollision && (CollisionHeight != 0.f || CollisionRadius != 0.f)) {
        AStaticMeshActor *MeshActor;
        if (!HitActor->bBlockZeroExtentTraces
                || ((MeshActor = Cast<AStaticMeshActor>(HitActor)) != 0
                    && MeshActor->bExactProjectileCollision)) {
            SetCollisionSize(0.f, 0.f);
            return 1;
        }
    }
    return 0;
}

// AProjectile::ProcessTouch, 0x131f80: anything but the pawn that fired it sets the projectile off.
void AProjectile::ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal)
{
    if (Other != Instigator)
        Explode(HitLocation, HitNormal);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Projectile(AProjectile *Projectile, AActor *Other)
{
    Escape(&AStaticMeshActor::PrivateStaticClass);
    Projectile->AProjectile::BoundProjectileVelocity();
    Projectile->AProjectile::ShrinkHitActor(Other);
}
