// versus_actor_falling_physics.cpp -- AActor::physFalling (0x12df70): drops an actor under gravity,
// bouncing it, sliding it along walls or landing it on a floor.
#include "versus_actor_physics_inlines.h"

// Engine.Decoration; members as the script package records them.
class ADecoration : public AActor {
public:
    static UClass PrivateStaticClass;

    UClass  *EffectWhenDestroyed;
    BITFIELD bPushable : 1;
    BITFIELD bDamageable : 1;
    BITFIELD bPushSoundPlaying : 1;
    BITFIELD bSplash : 1;
    USound  *PushSound;
    USound  *EndPushSound;
    INT      numLandings;
};

#define MINFLOORZ 0.7f                  // names invented
#define TERMINALSPEED 2500.f

// AActor::physFalling, 0x12df70
void AActor::physFalling(FLOAT DeltaTime, INT Iterations)
{
    FVector OldAcceleration = Acceleration;
    FCheckResult Hit(1.f);
    INT NumBounces = 0;
    FLOAT RemainingTime = DeltaTime;
    FVector OldVelocity = Velocity;
    FVector Delta;
    FVector OldLocation;

    while (RemainingTime > 0.f && Iterations < 8) {
        Iterations++;
        FLOAT TimeTick;
        if (RemainingTime > 0.05f)
            TimeTick = Min(0.05f, RemainingTime * 0.5f);
        else
            TimeTick = RemainingTime;
        RemainingTime -= TimeTick;

        OldLocation = Location;
        bJustTeleported = 0;
        const FVector Gravity(0.f, 0.f, -1500.f);
        Velocity = OldVelocity + (Acceleration + Gravity) * 0.5f * TimeTick;
        Delta = Velocity * TimeTick;
        GetLevel()->MoveActor(this, Delta, Rotation, Hit);
        if (bDeleteMe)
            return;

        if (Hit.Time < 1.f && ShrinkHitActor(Hit.Actor)) {
            // FAKEMATCH: the original reads Delta here in a way the code no longer shows. This copy is
            // never used; without it the products of Delta and the wall normal load the other way round.
            FVector OldDelta = Delta;
            TimeTick *= 1.f - Hit.Time;
            Delta = Velocity * TimeTick;
            GetLevel()->MoveActor(this, Delta, Rotation, Hit);
        }
        if (Hit.Time < 1.f) {
            AActor *HitActor = Hit.Actor;
            ADecoration *Decoration = Cast<ADecoration>(this);
            if (Decoration && HitActor->IsA(APawn::StaticClass()))
                Decoration->numLandings = Max(0, Decoration->numLandings - 1);

            if (bBounce) {
                eventHitWall(Hit.Normal, HitActor);
                if (Physics == PHYS_None)
                    return;
                if (NumBounces < 2)
                    RemainingTime += TimeTick * (1.f - Hit.Time);
                NumBounces++;
            } else if (Hit.Normal.Z >= MINFLOORZ) {
                RemainingTime += TimeTick * (1.f - Hit.Time);
                if (!bJustTeleported && Hit.Time > 0.1f && Hit.Time * TimeTick > 0.003f)
                    Velocity = (Location - OldLocation) / (Hit.Time * TimeTick);
                processLanded(Hit.Normal, HitActor, RemainingTime, Iterations);
                return;
            } else {
                processHitWall(Hit.Normal, HitActor);
                FVector OldHitNormal = Hit.Normal;
                FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
                if ((Slide | Delta) >= 0.f) {
                    if (Slide.Z > 0.f)
                        Slide *= 0.5f;
                    GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                    if (Hit.Time < 1.f) {
                        if (Hit.Normal.Z >= MINFLOORZ) {
                            processLanded(Hit.Normal, Hit.Actor, 0.f, Iterations);
                            return;
                        }
                        processHitWall(Hit.Normal, Hit.Actor);
                        FVector DesiredDir = Delta.SafeNormal();
                        TwoWallAdjust(DesiredDir, Slide, Hit.Normal, OldHitNormal, Hit.Time);
                        // between two slopes that face each other
                        UBOOL bDitch = OldHitNormal.Z > 0.f && Hit.Normal.Z > 0.f && Slide.Z == 0.f
                                       && (Hit.Normal | OldHitNormal) < 0.f;
                        GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                        if (bDitch || Hit.Normal.Z >= MINFLOORZ) {
                            processLanded(Hit.Normal, Hit.Actor, 0.f, Iterations);
                            return;
                        }
                    }
                }
                FLOAT OldVelocityZ = OldVelocity.Z;
                OldVelocity = (Location - OldLocation) / TimeTick;
                OldVelocity.Z = OldVelocityZ;
            }
        }

        if (!bBounce && !bJustTeleported) {
            Velocity = (Location - OldLocation) / TimeTick;
            if (Velocity.Z < OldVelocity.Z || OldVelocity.Z >= 0.f)
                Velocity = 2.f * Velocity - OldVelocity;
            if (Velocity.SizeSquared() > TERMINALSPEED * TERMINALSPEED) {
                Velocity = Velocity.SafeNormal();
                Velocity *= TERMINALSPEED;
            }
        }
    }
    Acceleration = OldAcceleration;
}

// Scaffolding for the link, not part of the unit.
void Driver_12df70(AActor *Actor, FLOAT DeltaTime)
{
    Actor->AActor::physFalling(DeltaTime, 0);
    Actor->AActor::physFalling(DeltaTime, 1);
}
