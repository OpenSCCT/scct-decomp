// versus_pawn_reposition_physics.cpp -- moves a pawn towards the place its next animation needs
#define PAWN_VECTOR_PLAIN_COPY
#define PAWN_ZERO_THROUGH_POINTER
#include "versus_pawn_physics_layout.h"

INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current);

inline void AController::eventTopSynchro()
{
    ProcessEvent(FindFunctionChecked(NAME_TopSynchro, 0), 0, 0);
}

// Yaw in the range 0 to 0xffff. The name is invented.
inline INT NormalizeYaw(INT Yaw)
{
    Yaw &= 0xffff;
    if (Yaw < 0)
        Yaw += 0x10000;
    return Yaw;
}

// ASBasePawn::physReposition. The name is invented, after fPhysReposLinearSpeed.
void ASBasePawn::physReposition(FLOAT DeltaTime)
{
    FLOAT Speed = fPhysReposLinearSpeed;
    ULevel *TimeLevel = XLevel;
    FLOAT Now = TimeLevel->TimeSeconds;
    if (Now < fLastRootMotionTimeCalled)
        return;
    fLastRootMotionTimeCalled = Now + DeltaTime;

    FVector Delta = vVandammePos - Location;
    if (appFabs(Delta.Z) < 5.f || bUseAdditionnalPhysicsForRepos)
        Delta.Z = 0.f;
    FLOAT Distance = Delta.Size();
    FVector Step = Delta.SafeNormal() * (Speed * DeltaTime);
    FVector Move;
    if (Step.Size() < Distance && Distance > 0.1f)
        Move = Step;
    else
        Move = Delta;

    FCheckResult Hit(1.f);
    FRotator NewRotation = Rotation;
    INT Yaw = (INT)(appAtan2(vWallJumpDir.Y, vWallJumpDir.X) * (65535.f / (2.f * 3.1415927f)));
    NewRotation.Yaw = FixedTurnTo(Yaw, 3000.f, NewRotation.Yaw);
    NewRotation.Pitch = 0;
    NewRotation.Roll = 0;
    FVector OldLocation = Location;
    ULevel *MoveLevel = XLevel;
    if (bUseAdditionnalPhysicsForRepos) {
        MoveLevel->MoveActor(this, FVector(0.f, 0.f, 0.f), NewRotation, Hit);
        vDeltaMove = Move;
        Rotation.Roll = 0;
        vDeltaMove.Z = 0.f;
        vDeltaMove *= 1.f / DeltaTime;
        VirtualSlot78(DeltaTime, 0);
    } else {
        bCollideWorld = 0;
        MoveLevel->MoveActor(this, Move, NewRotation, Hit);
        bCollideWorld = 1;
    }
    Velocity = (Location - OldLocation) / DeltaTime;

    Yaw = NormalizeYaw(Yaw);
    Delta = vVandammePos - Location;
    if (bUseAdditionnalPhysicsForRepos)
        Delta.Z = 0.f;
    if (appFabs(Delta.Z) < 5.f)
        Delta.Z = 0.f;
    if (Delta.Size() < 1.f && NewRotation.Yaw == Yaw)
        Controller->eventTopSynchro();
    Acceleration = GMath_Zero;
}

// Scaffolding for the link, not part of the unit. Another object holds the pointer's address.
void Escape(void *);

void Driver_PhysReposition(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape(&GMath_ZeroPtr);
    Pawn->physReposition(DeltaTime);
}
