// pawn_velocity_step.cpp -- APawn::calcVelocity (Versus)
#include "../game/pawn/pawn_velocity.h"
#include "controller.h"

// FAKEMATCH: the original uses the members of FVector here. These stand-ins do the same work and make
// their temporaries in the order that retail's x87 code shows. The names are invented.
inline FVector &AddTo(FVector &Sum, const FVector &V)
{
    Sum.X += V.X;
    Sum.Y += V.Y;
    Sum.Z += V.Z;
    return Sum;
}

inline FVector DividedBy(const FVector &V, FLOAT Scale)
{
    return V * (1.f / Scale);
}

inline FLOAT SquaredLength(const FVector &V)
{
    return V | V;
}

inline FLOAT Length(const FVector &V)
{
    return (FLOAT)sqrt(V.X * V.X + V.Y * V.Y + V.Z * V.Z);
}

// APawn::calcVelocity: braking or acceleration of Velocity over one step, limited to MaxSpeed.
void APawn::calcVelocity(FVector AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction,
                         INT bFluid, INT bBrake)
{
    UBOOL bWalking = bIsWalking || bIsCrouched;
    FVector OldVelocity = Velocity;
    if (bBrake && Acceleration == FVector(0.f, 0.f, 0.f)) {
        FVector OldVel = Velocity;
        FVector SumVel = GMath_Zero;
        FLOAT RemainingTime = DeltaTime;
        while (RemainingTime > 0.03f) {
            Velocity = Velocity - (2.f * Velocity) * 0.03f * Friction;
            if ((Velocity | OldVel) > 0.f)
                AddTo(SumVel, DividedBy(0.03f * Velocity, DeltaTime));
            RemainingTime -= 0.03f;
        }
        Velocity = Velocity - (2.f * Velocity) * RemainingTime * Friction;
        if ((Velocity | OldVel) > 0.f)
            AddTo(SumVel, DividedBy(RemainingTime * Velocity, DeltaTime));
        Velocity = SumVel;
        if ((OldVel | Velocity) < 0.f || SquaredLength(Velocity) < 100.f)
            Velocity = GMath_Zero;
    } else {
        FLOAT Speed = Length(Velocity);
        if (bWalking) {
            if (SquaredLength(Acceleration) > AccelRate * AccelRate * WalkingPct * WalkingPct)
                Acceleration = AccelDir * AccelRate * WalkingPct;
        } else if (SquaredLength(Acceleration) > AccelRate * AccelRate) {
            Acceleration = AccelDir * AccelRate;
        }
        Velocity = Velocity - (Velocity - AccelDir * Speed) * DeltaTime * Friction;
    }
    Velocity = (1.f - bFluid * DeltaTime * Friction) * Velocity + DeltaTime * Acceleration;
    if (!Controller || !Controller->bIsAPlayerController)
        MaxSpeed *= DesiredSpeed;
    if (IsProbing(NAME_ModifyVelocity))
        eventModifyVelocity(DeltaTime, OldVelocity);
    if (bWalking && SquaredLength(Velocity) > MaxSpeed * MaxSpeed * WalkingPct * WalkingPct) {
        Velocity = Velocity.SafeNormal();
        Velocity *= MaxSpeed * WalkingPct;
    } else if (SquaredLength(Velocity) > MaxSpeed * MaxSpeed) {
        Velocity = Velocity.SafeNormal();
        Velocity *= MaxSpeed;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_CalcVelocity(APawn *Pawn, FVector *Dir, FLOAT A, FLOAT B, INT C)
{
    Escape((void *)&GMath_Zero);
    Pawn->calcVelocity(*Dir, A, B, 8.f, 0, 1);
    Pawn->calcVelocity(*Dir, A, B, 8.f, C, 0);
}
