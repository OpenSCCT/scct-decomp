// pawn_root_motion.cpp -- movement of a pawn by the root bone of its animation
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "pawn_root_motion.h"

enum { LOCKROOT_Rotation = 2 };         // name invented

// ASBasePawn::physRootMotion
void ASBasePawn::physRootMotion(FLOAT DeltaTime)
{
    USkeletalMesh *SkelMesh = Cast<USkeletalMesh>(Mesh);
    USkeletalMeshInstance *Instance = 0;
    if (SkelMesh) {
        SkelMesh->MeshGetInstance(this);
        Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    }
    if (!Instance) {
        Velocity = GMath_Zero;
        Acceleration = GMath_Zero;
        return;
    }

    if (!Instance->bLockRoot)
        Instance->LockRootMotion(iLockRootMotionType);

    FLOAT Now = GetLevel()->TimeSeconds;
    if (Now < fLastRootMotionTimeCalled + 0.0001f)
        return;

    FVector OldLocation = Location;
    UBOOL bOldCollideWorld = bCollideWorld;
    UBOOL bOldCollideActors = bCollideActors;
    FCheckResult Hit(1.f);
    Instance->UpdateRootMotion(this, 0);
    vDeltaMove = Instance->ConsumeDelta();

    if (bUseRootMotionAdditionnalPhysics) {
        FRotator DeltaRotation;
        DeltaRotation = Instance->ConsumeYawDelta();
        switch (RootMotionAdditionnalPhysics) {
        case PHYS_Walking:
            if (iLockRootMotionType & LOCKROOT_Rotation)
                GetLevel()->MoveActor(this, FVector(0.f, 0.f, 0.f), Rotation + DeltaRotation, Hit);
            Rotation.Roll = 0;
            vDeltaMove.Z = 0.f;
            vDeltaMove /= DeltaTime;
            if (!Controller)
                physWalkingSimulated(DeltaTime, 0);
            else
                physWalking(DeltaTime, 0);
            break;
        case PHYS_Falling:
            if (!(iLockRootMotionType & LOCKROOT_Rotation))
                physFallingRotated(DeltaTime, 0, FRotator(0, 0, 0));
            else
                physFallingRotated(DeltaTime, 0, DeltaRotation);
            break;
        case PHYS_Flying:
            physFlying(DeltaTime, 0);
            break;
        case PHYS_OnPipe:
            Acceleration = GMath_Zero;
            physOnPipe(DeltaTime);
            bCollideActors = 0;
            bCollideWorld = 0;
            GetLevel()->MoveActor(this, vDeltaMove, Rotation + DeltaRotation, Hit);
            bCollideActors = bOldCollideActors;
            bCollideWorld = bOldCollideWorld;
            break;
        case PHYS_Linear:
            physLinear(DeltaTime, 0);
            break;
        case PHYS_OnVerticalPlane:
            physOnVerticalPlane(DeltaTime, 0);
            break;
        case PHYS_Ledge:
            physLedge(DeltaTime, 0);
            break;
        case PHYS_Vandamme:
            physVandamme(DeltaTime, 0);
            break;
        case PHYS_OnLadder:
            physOnLadder(DeltaTime);
            break;
        case PHYS_OnPipeH:
            physOnPipeH(DeltaTime);
            break;
        case PHYS_None:
            GetLevel()->MoveActor(this, FVector(0.f, 0.f, vDeltaMove.Z), Rotation, Hit);
            if (iLockRootMotionType & LOCKROOT_Rotation)
                GetLevel()->MoveActor(this, FVector(vDeltaMove.X, vDeltaMove.Y, 0.f),
                                      Rotation + DeltaRotation, Hit);
            else
                GetLevel()->MoveActor(this, FVector(vDeltaMove.X, vDeltaMove.Y, 0.f), Rotation,
                                      Hit);
            break;
        }
    } else {
        SetCollision(0, bBlockActors, bBlockPlayers);
        bCollideWorld = 0;
        if (!(iLockRootMotionType & LOCKROOT_Rotation)) {
            GetLevel()->MoveActor(this, vDeltaMove, Rotation, Hit);
        } else {
            FRotator DeltaRotation;
            DeltaRotation = Instance->ConsumeYawDelta();
            GetLevel()->MoveActor(this, vDeltaMove, Rotation + DeltaRotation, Hit);
        }
        bCollideWorld = bOldCollideWorld;
        SetCollision(bOldCollideActors, bBlockActors, bBlockPlayers);
    }

    if (!bJustTeleported && (Role != ROLE_SimulatedProxy || bUseRootMotionAdditionnalPhysics))
        Velocity = (Location - OldLocation) / (Now - fLastRootMotionTimeCalled);
    fLastRootMotionTimeCalled = Now;
}

void Escape(void *);

// Scaffolding for the link, not part of the unit.
void Driver_RootMotion(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->physRootMotion(DeltaTime);
}
