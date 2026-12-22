// versus_pawn_calc_velocity.cpp -- the velocity step of the native pawn movement code
#include "versus_pawn_physics_layout.h"

// APawn::calcVelocity. Applies acceleration, friction or braking to Velocity over one time step
// and limits the result to MaxSpeed.
void APawn::calcVelocity(const FVector &AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction,
                         INT bFluid, INT bBrake)
{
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
        Velocity = Velocity - (Velocity - Speed * AccelDir) * DeltaTime * Friction;
    }
    Velocity = (1.f - bFluid * DeltaTime * Friction) * Velocity + DeltaTime * Acceleration;
    if (!Controller || !Controller->bIsAPlayerController)
        MaxSpeed *= DesiredSpeed;
    if (Velocity.SizeSquared() > MaxSpeed * MaxSpeed) {
        Velocity = Velocity.SafeNormal();
        Velocity *= MaxSpeed;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_CalcVelocity(APawn *Pawn, FVector *Dir, FLOAT A, FLOAT B, INT C)
{
    Pawn->calcVelocity(*Dir, A, B, 8.f, 0, 1);
    Pawn->calcVelocity(*Dir, A, B, 8.f, C, 0);
}
