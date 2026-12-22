// versus_pawn_calc_velocity_link.cpp -- APawn::calcVelocity (retail 0x12bce0), linked in as context
//
// Applies acceleration, friction or braking to Velocity over one time step and limits the result to
// MaxSpeed. Its callers rely on the registers it takes its arguments in and on those it leaves
// alone.
#include "versus_actor_physics_inlines.h"

// FAKEMATCH: the original is the script event Engine.Pawn.ModifyVelocity (0x12f5c0), which takes
// DeltaTime first and OldVelocity second. versus_actor_physics_layout.h declares it under this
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
// identical. The matched one is in versus_pawn_velocity_step.cpp.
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
