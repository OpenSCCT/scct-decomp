// versus_actor_physics_rotation.cpp -- AActor::physicsRotation (Versus)
//
// Member names and offsets come from the script class index. Built with /GL and linked with /LTCG.
#include "versus_actor_turning.h"

// AActor::physicsRotation: turns the actor by RotationRate, freely or as far as DesiredRotation.
void AActor::physicsRotation(FLOAT DeltaTime)
{
    if (!bRotateToDesired && !bFixedRotationDir)
        return;
    if (bRotateToDesired && Rotation == DesiredRotation)
        return;

    FRotator NewRotation = Rotation;
    FRotator DeltaRotation(appTrunc(RotationRate.Pitch * DeltaTime),
                           appTrunc(RotationRate.Yaw * DeltaTime),
                           appTrunc(RotationRate.Roll * DeltaTime));

    if (DeltaRotation.Yaw && (!bRotateToDesired || DesiredRotation.Yaw != NewRotation.Yaw))
        NewRotation.Yaw = fixedTurn(NewRotation.Yaw, DesiredRotation.Yaw, DeltaRotation.Yaw);
    if (DeltaRotation.Pitch && (!bRotateToDesired || DesiredRotation.Pitch != NewRotation.Pitch))
        NewRotation.Pitch = fixedTurn(NewRotation.Pitch, DesiredRotation.Pitch,
                                      DeltaRotation.Pitch);
    if (DeltaRotation.Roll && (!bRotateToDesired || DesiredRotation.Roll != NewRotation.Roll))
        NewRotation.Roll = fixedTurn(NewRotation.Roll, DesiredRotation.Roll, DeltaRotation.Roll);

    if (NewRotation != Rotation) {
        FCheckResult Hit(1.f);
        GetLevel()->MoveActor(this, GMath_Zero, NewRotation, Hit);
    }

    if (bRotateToDesired && Rotation == DesiredRotation)
        eventEndedRotation();
}

// Scaffolding for the link, not part of the unit.
void Driver_PhysicsRotation(AActor *A, AActor *B, FLOAT DeltaTime)
{
    A->physicsRotation(DeltaTime);
    B->physicsRotation(DeltaTime + 1.f);
}
