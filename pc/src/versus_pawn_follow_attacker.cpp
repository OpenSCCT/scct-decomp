// versus_pawn_follow_attacker.cpp -- how a grabbed pawn is carried along
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_action_layout.h"
#include "versus_pawn_actions.h"

// ASBasePawn::physFollowParent -- moves the pawn to where the pawn that grabbed it
// holds it. Returns whether the move was possible, or had been made at this time already.
UBOOL ASBasePawn::physFollowParent(FLOAT DeltaTime, INT Iterations, UBOOL bTest)
{
    FLOAT CurrentTime = XLevel->TimeSeconds;
    if (CurrentTime < fLastRootMotionTimeCalled + .0001f)
        return 1;
    if (!m_AttackedBy)
        return 0;
    FVector OldLocation;
    OldLocation = Location;
    m_AttackedBy->Rotation.Roll = 0;
    m_AttackedBy->Rotation.Pitch = 0;
    FRotator NewRotation = m_AttackedBy->Rotation;
    FCoords Coords = m_AttackedBy->ToWorld();
    FVector NewLocation = vGrabOffset.TransformVectorBy(Coords) + m_AttackedBy->Location;
    FVector Delta = NewLocation - Location;
    SetBase(m_AttackedBy->Base, GMath_UnitZ, 1);
    FCheckResult Hit(1.f);
    UBOOL bMoved = GetLevel()->MoveActor(this, Delta, NewRotation, Hit, bTest);
    if (Role == ROLE_SimulatedProxy)
        ReceivedRotation = NewRotation;
    if (!bTest) {
        Velocity = (Location - OldLocation) / DeltaTime;
        if (Velocity.Size() < 2.f)
            Velocity = GMath_Zero;
    }
    fLastRootMotionTimeCalled = CurrentTime;
    return bMoved;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_physFollowParent(ASBasePawn *Pawn, ASBasePawn *Other, FLOAT DeltaTime, INT Iterations)
{
    return Pawn->physFollowParent(DeltaTime, Iterations, 1)
        && Other->physFollowParent(DeltaTime, 1, 0);
}
