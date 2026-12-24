// pawn_flying_physics.cpp -- APawn::physFlying: a pawn that flies

#include "actor_physics_inlines.h"

// APawn::physFlying
void APawn::physFlying(FLOAT DeltaTime, INT Iterations)
{
    if (bCollideWorld && Region.ZoneNumber == 0 && !bIgnoreOutOfWorld) {
        // outside the world
        if (!Controller || !Controller->bIsPlayer)
            GetLevel()->DestroyActor(this, 0);
        return;
    }

    FVector AccelDir;
    if (Acceleration.IsZero())
        AccelDir = Acceleration;
    else
        AccelDir = Acceleration.SafeNormal();
    calcVelocity(AccelDir, DeltaTime, AirSpeed, 0.f, 1, 0);

    FVector OldLocation = Location;
    bJustTeleported = 0;
    FVector ZoneVelocity;
    ZoneVelocity = GMath_Zero;
    FVector Delta = (Velocity + ZoneVelocity) * DeltaTime;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    if (Hit.Time < 1.f) {
        Floor = Hit.Normal;
        FVector GravDir = GDownVector;
        FVector DesiredDir = Delta.SafeNormal();
        FVector VelDir = Velocity.SafeNormal();
        FLOAT UpDown = GravDir | VelDir;
        if (Abs(Hit.Normal.Z) < 0.2f && UpDown < 0.5f && UpDown > -0.2f) {
            FLOAT StepZ = Location.Z;
            stepUp(GravDir, DesiredDir, Delta * (1.f - Hit.Time), Hit);
            OldLocation.Z = Location.Z + (OldLocation.Z - StepZ);
        } else {
            processHitWall(Hit.Normal, Hit.Actor);
            FVector OldHitNormal = Hit.Normal;
            FVector Slide = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
            if ((Slide | Delta) >= 0.f) {
                GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                if (Hit.Time < 1.f) {
                    processHitWall(Hit.Normal, Hit.Actor);
                    TwoWallAdjust(DesiredDir, Slide, Hit.Normal, OldHitNormal, Hit.Time);
                    GetLevel()->MoveActor(this, Slide, Rotation, Hit);
                }
            }
        }
    } else {
        Floor = GMath_UnitZ;
    }

    if (!bJustTeleported && !bNoVelocityUpdate)
        Velocity = (Location - OldLocation) / DeltaTime;
    bNoVelocityUpdate = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_APawn_physFlying(APawn *Pawn, FLOAT DeltaTime)
{
    Pawn->physFlying(DeltaTime, 0);
    Pawn->physFlying(DeltaTime, 1);
}

// Applies acceleration, friction or braking to Velocity over one time step and limits the result to
// MaxSpeed. Its callers rely on the registers it takes its arguments in and on those it leaves
// alone.

// The link reads the functions below as context. Other sources record them.

// FAKEMATCH: the original is the script event Engine.Pawn.ModifyVelocity (0x12f5c0), which takes
// DeltaTime first and OldVelocity second. actor/actor_physics_layout.h declares it under this
// invented name with the two the other way round.
__declspec(noinline) void AActor::eventPhysicsVolumeProbe(FVector OldVelocity, FLOAT DeltaTime)
{
    struct FParms {
        FVector OldVelocity;
        FLOAT   DeltaTime;
    } Parms;
    if (IsProbing(NAME_ModifyVelocity)) {
        Parms.OldVelocity = OldVelocity;
        Parms.DeltaTime = DeltaTime;
        ProcessEvent(FindFunctionChecked(NAME_ModifyVelocity, 0), &Parms, 0);
    }
}

// FAKEMATCH: the original is APawn::calcVelocity (0x12bce0). This body is close to it, not
// identical. The matched one is in actor/pawn_velocity_step.cpp.
__declspec(noinline) void APawn::calcVelocity(FVector AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed,
                                              FLOAT Friction, INT bFluid, INT bBrake)
{
    UBOOL bWalking = bIsWalking || bIsCrouched;
    FVector OldVelocity = Velocity;
    if (bBrake && Acceleration.IsZero()) {
        FVector OldVel = Velocity;
        FVector SumVel = GMath_Zero;
        FLOAT RemainingTime = DeltaTime;
        while (RemainingTime > 0.03f) {
            Velocity = Velocity - (2.f * Velocity) * 0.03f * Friction;
            if ((Velocity | OldVel) > 0.f)
                SumVel += 0.03f * Velocity / DeltaTime;
            RemainingTime -= 0.03f;
        }
        Velocity = Velocity - (2.f * Velocity) * RemainingTime * Friction;
        if ((Velocity | OldVel) > 0.f)
            SumVel += RemainingTime * Velocity / DeltaTime;
        Velocity = SumVel;
        if ((OldVel | Velocity) < 0.f || Velocity.SizeSquared() < 100.f)
            Velocity = GMath_Zero;
    } else {
        FLOAT Speed = Velocity.Size();
        if (bWalking) {
            if (Acceleration.SizeSquared() > AccelRate * AccelRate * WalkingPct * WalkingPct)
                Acceleration = AccelDir * AccelRate * WalkingPct;
        } else if (Acceleration.SizeSquared() > AccelRate * AccelRate) {
            Acceleration = AccelDir * AccelRate;
        }
        Velocity = Velocity - (Velocity - AccelDir * Speed) * DeltaTime * Friction;
    }
    Velocity = (1.f - bFluid * DeltaTime * Friction) * Velocity + DeltaTime * Acceleration;
    if (!Controller || !Controller->bIsAPlayerController)
        MaxSpeed *= DesiredSpeed;
    eventPhysicsVolumeProbe(OldVelocity, DeltaTime);
    if (bWalking && Velocity.SizeSquared() > MaxSpeed * MaxSpeed * WalkingPct * WalkingPct) {
        Velocity = Velocity.SafeNormal();
        Velocity *= MaxSpeed * WalkingPct;
    } else if (Velocity.SizeSquared() > MaxSpeed * MaxSpeed) {
        Velocity = Velocity.SafeNormal();
        Velocity *= MaxSpeed;
    }
}
