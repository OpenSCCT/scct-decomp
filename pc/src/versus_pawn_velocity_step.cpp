// versus_pawn_velocity_step.cpp -- APawn::calcVelocity (Versus)
#include "versus_pawn_velocity.h"

// APawn::calcVelocity: braking or acceleration of Velocity over one step, limited to MaxSpeed.
void APawn::calcVelocity(FVector AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction,
                         INT bFluid, INT bBrake)
{
    UBOOL bWalking = bIsWalking || bIsCrouched;
    FVector OldVelocity = Velocity;
    if (bBrake && Acceleration == FVector(0.f, 0.f, 0.f)) {
        FVector OldVel = Velocity;
        FVector SumVel = *GMath_Zero;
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
            Velocity = *GMath_Zero;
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
    if (IsProbing(NAME_ModifyVelocity))
        eventModifyVelocity(DeltaTime, OldVelocity);
    if (bWalking && Velocity.SizeSquared() > MaxSpeed * MaxSpeed * WalkingPct * WalkingPct) {
        Velocity = Velocity.SafeNormal();
        Velocity *= MaxSpeed * WalkingPct;
    } else if (Velocity.SizeSquared() > MaxSpeed * MaxSpeed) {
        Velocity = Velocity.SafeNormal();
        Velocity *= MaxSpeed;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_CalcVelocity(APawn *Pawn, FVector *Dir, FLOAT A, FLOAT B, INT C)
{
    Escape(&GMath_Zero);
    Pawn->calcVelocity(*Dir, A, B, 8.f, 0, 1);
    Pawn->calcVelocity(*Dir, A, B, 8.f, C, 0);
}
