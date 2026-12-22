// versus_skeletal_root_lock.cpp -- locking an actor to its animation's root bone
#include "versus_skeletal_pose_types.h"

// UpdateRootMotion (descriptive name): 0xb9c40.
void __stdcall UpdateRootMotion(USkeletalMeshInstance *Instance, AActor *Owner, UBOOL bLocked);

// LockRootMotion: starts or ends moving the actor by the animated root bone.
UBOOL USkeletalMeshInstance::LockRootMotion(UBOOL bLock)
{
    bRootDirty = 1;
    bLockRoot = bLock;
    unk_170 = 0;
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    AActor *Owner = GetActor();
    if (!Owner)
        return 0;
    FScale MeshScale(Mesh->Scale * Owner->DrawScale * Owner->DrawScale3D, 0.f, SHEER_None);
    if (unk_74)
        MeshToWorld = GMath.UnitCoords * Owner->Location * Owner->Rotation * MeshScale;
    else
        MeshToWorld = GMath.UnitCoords * (Owner->Location + Owner->PrePivot) * Owner->Rotation
                    * Mesh->RotOrigin * MeshScale;
    if (bLock && Owner->IsA(&APawn::PrivateStaticClass)) {
        ((APawn *)Owner)->vLocationBeforeRM = Owner->Location;
        ((APawn *)Owner)->rRotBeforeRM = Owner->Rotation.Yaw;
    }
    AActor *Actor = GetActor();
    if (Actor)
        UpdateRootMotion(this, Actor, 0);
    OldRootLocation = RootLocation;
    if (bLock) {
        unk_1f0 = unk_250;
        UpdateRootMotion(this, Owner, 1);
    }
    unk_220 = unk_280;
    OldRootRotation = RootRotation;
    unk_1ec = 0;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_RootLock(USkeletalMeshInstance *Instance, UBOOL First, UBOOL Second)
{
    Escape(&GMath);
    Escape(&GMalloc);
    Instance->LockRootMotion(First);
    Instance->LockRootMotion(Second);
}
