// versus_skeletal_linkup_remap.cpp -- binding a skeletal instance to its mesh
//
// Slots are counted from the vtable at 0x10c0a048.
#include "versus_skeletal_pose_types.h"

// BuildBoneRemap (descriptive name): fills Map with, for each bone of Mesh's reference skeleton,
// the index of the animation bone of the same name, or -1. Returns how many bones matched.
static INT BuildBoneRemap(USkeletalMesh *Mesh, UMeshAnimation *Anim, TArray<INT> &Map)
{
    INT Matched = 0;
    Map.Empty();
    Map.Add(Mesh->RefSkeleton.Num());
    for (INT i = 0; i < Mesh->RefSkeleton.Num(); i++) {
        Map(i) = -1;
        for (INT j = 0; j < Anim->RefBones.Num(); j++) {
            if (Mesh->RefSkeleton(i).Name == Anim->RefBones(j).Name) {
                Map(i) = j;
                Matched++;
                break;
            }
        }
    }
    return Matched;
}

// FindAnimLinkup (descriptive name): index of the linkup that uses Anim, or -1.
INT FindAnimLinkup(TArray<MeshAnimLinkup> &Linkups, UMeshAnimation *Anim)
{
    for (INT i = 0; i < Linkups.Num(); i++)
        if (Linkups(i).Anim == Anim)
            return i;
    return -1;
}

// USkeletalMeshInstance vtable slot 72 (+0x120): rebuilds the bone map of every animation linkup
// whose mesh is not the current one. This is the function the header also declares as
// LinkupsChanged; its name VirtualSlot63 comes from a wrong slot count.
void USkeletalMeshInstance::VirtualSlot63()
{
    for (INT i = 0; i < AnimLinkups.Num(); i++) {
        if (AnimLinkups(i).Anim && AnimLinkups(i).RefMesh != GetMesh()) {
            BuildBoneRemap((USkeletalMesh *)GetMesh(), AnimLinkups(i).Anim,
                           AnimLinkups(i).BoneLinks);
            AnimLinkups(i).RefMesh = (USkeletalMesh *)GetMesh();
        }
    }
}

// USkeletalMeshInstance vtable slot 33 (+0x84): binds the instance to a mesh, which slot 32
// (GetMesh) returns, and drops every cached pose and bone controller.
// FAKEMATCH: the original takes a UMesh and stores it as the mesh. The name SetActor, the parameter
// type and the member name Owner (+0x50) are wrong; the setter of the actor (+0x54) is slot 31.
void USkeletalMeshInstance::SetActor(AActor *NewOwner)
{
    Owner = NewOwner;
    CachedOrientations.Empty();
    CachedPositions.Empty();
    CachedCoords.Empty();
    Scalers.Empty();
    BoneAdjustments.Empty();
    BoneDirections.Empty();
    if (Owner)
        LinkupsChanged();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LinkupRemap(USkeletalMeshInstance *Instance, AActor *First, AActor *Second)
{
    Escape(&GMalloc);
    Instance->USkeletalMeshInstance::VirtualSlot63();
    Instance->USkeletalMeshInstance::VirtualSlot63();
    Instance->USkeletalMeshInstance::SetActor(First);
    Instance->USkeletalMeshInstance::SetActor(Second);
    Escape((void *)FindAnimLinkup(Instance->AnimLinkups, Instance->CurrentSkelAnim(0)));
    Escape((void *)FindAnimLinkup(Instance->AnimLinkups, Instance->CurrentSkelAnim(1)));
}
