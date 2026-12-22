// versus_actor_projectile_physics.cpp -- AActor::physProjectile (0x12ef10): flies an actor along its
// velocity, bouncing it off what it hits.
#include "versus_actor_physics_inlines.h"

// AActor::physProjectile, 0x12ef10
void AActor::physProjectile(FLOAT DeltaTime, INT Iterations)
{
    if (!bIgnoreOutOfWorld && Region.ZoneNumber == 0) {
        GetLevel()->DestroyActor(this, 0);
        return;
    }

    FLOAT RemainingTime = DeltaTime;
    FVector OldLocation = Location;
    INT NumBounces = 0;
    bJustTeleported = 0;
    FCheckResult Hit(1.f);

    while (RemainingTime > 0.f) {
        Iterations++;
        if (!Acceleration.IsZero()) {
            Velocity = Velocity + Acceleration * RemainingTime;
            BoundProjectileVelocity();
        }
        FLOAT TimeTick = RemainingTime;
        RemainingTime = 0.f;
        FVector Delta = Velocity * DeltaTime;
        Hit.Time = 1.f;
        GetLevel()->MoveActor(this, Delta, Rotation, Hit);
        if (Hit.Time < 1.f && !bDeleteMe && !bJustTeleported) {
            AActor *HitActor = Hit.Actor;
            if (ShrinkHitActor(HitActor)) {
                RemainingTime = TimeTick * (1.f - Hit.Time);
            } else {
                eventHitWall(Hit.Normal, HitActor);
                if (bBounce) {
                    if (NumBounces < 2)
                        RemainingTime = TimeTick * (1.f - Hit.Time);
                    NumBounces++;
                    if (Physics == PHYS_Falling)
                        physFalling(RemainingTime, Iterations);
                }
            }
        }
    }

    if (!bBounce && !bJustTeleported)
        Velocity = (Location - OldLocation) / DeltaTime;
}

// Scaffolding for the link, not part of the unit.
void Driver_12ef10(AActor *Actor, FLOAT DeltaTime)
{
    Actor->physProjectile(DeltaTime, 0);
    Actor->physProjectile(DeltaTime, 1);
}
