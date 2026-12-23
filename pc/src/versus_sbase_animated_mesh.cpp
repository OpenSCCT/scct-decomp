// versus_sbase_animated_mesh.cpp -- movement of SBase's animated mesh by the root of its animation
#include "versus_sbase_animated_mesh.h"

// The reference GMath_Zero as the pointer it is in memory.
extern const FVector *GMathZero;

enum { PHYS_RootMotion = 5 };

#define MIN_ROOT_MOTION_TIME 0.0003f
#define LOCKROOT_Rotation 2             // name invented

// ASAnimatedMesh::MoveByRootMotion, the part physRootMotion calls last. The name is invented.
void ASAnimatedMesh::MoveByRootMotion(FLOAT DeltaTime)
{
    USkeletalMesh *SkelMesh = Cast<USkeletalMesh>(Mesh);
    if (!SkelMesh) {
        Velocity = *GMathZero;
        Acceleration = *GMathZero;
        return;
    }
    SkelMesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance) {
        Velocity = *GMathZero;
        Acceleration = *GMathZero;
        return;
    }

    if (!Instance->bLockRoot)
        Instance->LockRootMotion(LOCKROOT_Rotation);

    FLOAT Now = GetLevel()->TimeSeconds;
    if (Now < fLastRootMotionTimeCalled + 0.0001f)
        return;

    FVector OldLocation = Location;
    UBOOL bOldCollideWorld = bCollideWorld;
    UBOOL bOldCollideActors = bCollideActors;
    FCheckResult Hit(1.0f, 0);
    Instance->UpdateRootMotion(this, 0);
    FVector Delta = Instance->ConsumeDelta();
    bCollideActors = 0;
    bCollideWorld = 0;
    FRotator DeltaRotation;
    DeltaRotation = Instance->ConsumeYawDelta();
    GetLevel()->MoveActor(this, Delta, Rotation + DeltaRotation, Hit, 0, 0, 0, 0, 0);
    bCollideActors = bOldCollideActors;
    bCollideWorld = bOldCollideWorld;

    if (!bJustTeleported && Role != ROLE_SimulatedProxy)
        Velocity = (Location - OldLocation) / (Now - fLastRootMotionTimeCalled);
    fLastRootMotionTimeCalled = Now;
}

// ASAnimatedMesh::physRootMotion
__declspec(noinline) void ASAnimatedMesh::physRootMotion(FLOAT DeltaTime)
{
    if (DeltaTime < MIN_ROOT_MOTION_TIME || Physics != PHYS_RootMotion)
        return;
    MoveByRootMotion(DeltaTime);
}

// Scaffolding for the link, not part of the unit.
void Escape(const FVector **);
void Driver_AnimatedMesh(ASAnimatedMesh *Mesh, FLOAT DeltaTime)
{
    Escape(&GMathZero);
    Mesh->ASAnimatedMesh::physRootMotion(DeltaTime);
}
