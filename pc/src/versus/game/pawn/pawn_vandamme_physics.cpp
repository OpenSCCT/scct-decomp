// pawn_vandamme_physics.cpp -- movement of a pawn braced between two walls
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"

// ASBasePawn::physVandamme
void ASBasePawn::physVandamme(FLOAT DeltaTime, INT Iterations)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 87.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;

    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    FRotator NewRotation = Rotation;
    FVector Side = (GMath.UnitCoords / Rotation).XAxis;
    Side = vWallJumpDir ^ Side;
    Side = Side.SafeNormal();
    FVector Facing = Side ^ vWallJumpDir;
    FLOAT DesiredYaw = Facing.Rotation().Yaw;
    NewRotation.Yaw = FixedTurnTo(3000.f, NewRotation.Yaw, (INT)DesiredYaw);
    GetLevel()->MoveActor(this, Delta, NewRotation, Hit);

    Velocity = (Location - OldLocation) * DeltaTime;
    Acceleration = GMath_Zero;
}

void Escape(void *);

// Scaffolding for the link, not part of the unit.
void Driver_Vandamme(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->physVandamme(DeltaTime, 0);
    Pawn->physVandamme(DeltaTime, 1);
}
