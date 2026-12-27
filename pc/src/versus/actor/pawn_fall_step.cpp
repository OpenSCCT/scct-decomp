// pawn_fall_step.cpp -- APawn::physFalling: a pawn in the air
#include "../game/pawn/pawn_fall_step.h"

#define MINFLOORZ 0.7f                  // names invented
#define TERMINALSPEED 2500.f

// APawn::eventModifyVelocity
inline void APawn::eventModifyVelocity(FLOAT DeltaTime, FVector OldVelocity)
{
    struct FModifyVelocityParms {
        FLOAT   DeltaTime;
        FVector OldVelocity;
    } Parms;
    if (IsProbing(NAME_ModifyVelocity)) {
        Parms.DeltaTime = DeltaTime;
        Parms.OldVelocity = OldVelocity;
        ProcessEvent(FindFunctionChecked(NAME_ModifyVelocity), &Parms);
    }
}

// APawn::physFalling
void APawn::physFalling(FLOAT DeltaTime, INT Iterations)
{
    FLOAT BoundSpeed = 0.f;             // name invented
    FVector OldAcceleration = Acceleration;
    FCheckResult Hit(1.f);
    FLOAT Control = AirControl;

    Acceleration.Z = 0.f;
    if (Control > 0.05f) {
        // no steering into a wall
        FVector TestWalk = (Control * AccelRate * Acceleration.SafeNormal() + Velocity) * DeltaTime;
        TestWalk.Z = 0.f;
        GetLevel()->SingleLineCheck(Hit, this, Location + TestWalk, Location, 0x286,
                                    FVector(CollisionRadius, CollisionRadius, CollisionHeight));
        if (Hit.Actor)
            Control = 0.f;
    }

    FLOAT MaxAccel = Control * AccelRate;
    FVector Velocity2D = Velocity;
    Velocity2D.Z = 0.f;
    FLOAT Speed2D = Velocity2D.Size();
    if (Speed2D < 10.f && Control > 0.f) {
        MaxAccel += (10.f - Speed2D) / DeltaTime;
    } else if (Speed2D >= GroundSpeed) {
        if (Control <= 0.05f)
            MaxAccel = 1.f;
        else
            BoundSpeed = Speed2D;
    }
    if (Acceleration.SizeSquared() > MaxAccel * MaxAccel) {
        Acceleration = Acceleration.SafeNormal();
        Acceleration *= MaxAccel;
    }

    FLOAT RemainingTime = DeltaTime;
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
        FVector OldVelocity = Velocity;
        const FVector Gravity(0.f, 0.f, -1500.f);
        Velocity = OldVelocity + (Acceleration + Gravity + ConstantAcceleration) * 0.5f * TimeTick;
        if (IsProbing(NAME_ModifyVelocity))
            eventModifyVelocity(TimeTick, OldVelocity);
        // FAKEMATCH: the original has more source before the slide than its code shows. What it is
        // has not been found. Without this disabled second call, which leaves no code, the three
        // products of Slide | Delta below load in another order.
        if (0) {
            if (IsProbing(NAME_ModifyVelocity))
                eventModifyVelocity(TimeTick, OldVelocity);
        }

        if (Controller && Controller->bNotifyApex && Velocity.Z <= 0.f) {
            bJustTeleported = 1;
            Controller->bNotifyApex = 0;
            Controller->eventNotifyJumpApex();
            Controller->bJumpOverWall = 0;
        }

        if (BoundSpeed != 0.f) {
            // keep the horizontal speed the fall began with
            FVector Velocity2D = Velocity;
            Velocity2D.Z = 0.f;
            if (Velocity2D.SizeSquared() > BoundSpeed * BoundSpeed) {
                Velocity2D = Velocity2D.SafeNormal();
                Velocity2D = Velocity2D * BoundSpeed;
                Velocity2D.Z = Velocity.Z;
                Velocity = Velocity2D;
            }
        }

        FVector Delta = Velocity * TimeTick;
        GetLevel()->MoveActor(this, Delta, Rotation, Hit);
        if (bDeleteMe)
            return;

        if (Hit.Time < 1.f) {
            if (Hit.Normal.Z >= MINFLOORZ) {
                RemainingTime += TimeTick * (1.f - Hit.Time);
                if (!bJustTeleported && Hit.Time > 0.1f && Hit.Time * TimeTick > 0.003f)
                    Velocity = (Location - OldLocation) / (Hit.Time * TimeTick);
                processLanded(Hit.Normal, Hit.Actor, RemainingTime, Iterations);
                return;
            } else {
                processHitWall(Hit.Normal, Hit.Actor);
                FVector OldHitNormal = Hit.Normal;
                FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
                if ((Slide | Delta) >= 0.f) {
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

        if (!bJustTeleported) {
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
void Driver_APawn_physFalling(APawn *Pawn, FLOAT DeltaTime)
{
    Pawn->APawn::physFalling(DeltaTime, 0);
    Pawn->APawn::physFalling(DeltaTime, 1);
}
