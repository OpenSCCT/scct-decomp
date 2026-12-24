// actor_bones.cpp -- the bones of an actor's mesh: what is bound to them, where they are, what a trace hits first
#include "../game/objects/gameplay_coll.h"
#include "../level/check_result.h"
#include "../level/level.h"
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "pawns.h"

// AActor::AnimBlendToAlpha: fades an animation channel within a time. The name is that of the native.
void AActor::AnimBlendToAlpha(INT Channel, FLOAT DestAlpha, FLOAT TweenTime)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        ((USkeletalMeshInstance *)MeshInstance)->AnimBlendToAlpha(Channel, DestAlpha, TweenTime, 1);
    }
}

// AActor::AttachToBone: binds an actor to a bone of this one, or to the bone that an animation of it names. The name is
// that of the native.
UBOOL AActor::AttachToBone(AActor *Attachment, const FName &BoneName, INT DummyAttachIndex, INT Channel, FName DASource,
    FName DATarget, FName DATransition, FVector DATransitionRelPos, FRotator DATransitionRelRot)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        INT BoneIndex = Instance->MatchRefBone(BoneName);
        if ((DummyAttachIndex != -1 || BoneIndex > -1) && Attachment && Attachment->IsValid()) {
            Attachment->AttachmentBone = BoneName;
            Attachment->AttachmentDASource = DASource;
            Attachment->AttachmentDATarget = DATarget;
            Attachment->AttachmentDATransition = DATransition;
            Attachment->AttachmentRelPos = DATransitionRelPos;
            Attachment->AttachmentRelRot = DATransitionRelRot;
            if (BoneIndex == -1 && DummyAttachIndex != BoneIndex) {
                Attachment->AttachmentAnimation = DummyAttachIndex;
                Attachment->AttachmentAnimationChannel = Channel;
                Instance->SaveRootCoords();
            } else {
                Attachment->AttachmentAnimation = -1;
                Attachment->AttachmentAnimationChannel = 0;
            }
            Attachment->SetBase(this);
            return 1;
        }
    }
    return 0;
}

// AActor::DetachFromBone: unbinds an actor from the bone it hangs on. The name is that of the native.
UBOOL AActor::DetachFromBone(AActor *Attachment)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()) && Attachment) {
        Attachment->SetBase(0);
        Attachment->AttachmentBone = NAME_None;
        Attachment->AttachmentAnimation = -1;
        return 1;
    }
    return 0;
}

// AActor::HasAnim: whether the mesh has an animation of a name. The name is invented.
UBOOL AActor::HasAnim(FName Sequence)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        UMeshInstance *Instance = Mesh->MeshGetInstance(this);
        if (Instance && Instance->FindAnim(Sequence)) {
            return 1;
        }
    }
    return 0;
}

// AActor::GetBonePosition: where a bone is. The name is invented.
void AActor::GetBonePosition(FName BoneName, FVector &OutPosition, UBOOL bUpdate)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        OutPosition = ((USkeletalMeshInstance *)MeshInstance)->GetBoneCoords(BoneName, bUpdate).Origin;
    }
}

// AActor::GetBoneCoords: where a bone is and how it is turned, all zero when the mesh lacks it. The name is that of the
// function of the mesh instance behind it.
void AActor::GetBoneCoords(FName BoneName, FCoords &OutCoords, UBOOL bUpdate)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        INT BoneIndex = ((USkeletalMeshInstance *)MeshInstance)->MatchRefBone(BoneName);
        if (BoneIndex >= 0) {
            OutCoords = ((USkeletalMeshInstance *)MeshInstance)->GetBoneCoords(BoneIndex, bUpdate);
        } else {
            OutCoords = FCoords(GDefaultVector, GDefaultVector, GDefaultVector, GDefaultVector);
        }
    }
}

// AActor::TraceBoneCheck
//
// The first thing that a shot along a line hits, with the bone when it is an animated mesh. When a pawn shoots
// (bAsPawn), the trace looks for other things than otherwise. With bGameplayColl the collision helpers of the game count
// as well, and their owner is returned. The names of the function and of the parameters are invented after the native
// TraceBone.
AActor *AActor::TraceBoneCheck(FName &HitBone, FVector &HitLocation, FVector &HitNormal, const FVector &TraceEnd,
    const FVector &TraceStart, UMaterial **Material, UBOOL bGameplayColl, UBOOL bAsPawn)
{
    DWORD TraceFlags;
    if (bAsPawn) {
        if (bIsNPCPawn) {
            ((APawn *)this)->bProjHit = 0;
            TraceFlags = 0x840100;
        } else {
            TraceFlags = 0x40100;
        }
    } else {
        TraceFlags = 0x20100;
    }
    if (bGameplayColl) {
        TraceFlags |= 0x1000;
    }
    if (Material) {
        TraceFlags |= 0x80;
    }
    FCheckResult Hit(1.0f);
    XLevel->SingleLineCheck(Hit, this, TraceEnd, TraceStart, TraceFlags, GDefaultVector, 0, 0);
    if (Hit.Actor) {
        HitLocation = Hit.Location;
        HitNormal = Hit.Normal;
        HitBone = Hit.BoneName;
        if (Material) {
            *Material = Hit.Material;
        }
        if (bGameplayColl && Hit.Actor->IsA(AEGameplayColl::StaticClass())) {
            Hit.Actor = Hit.Actor->Owner;
        }
    }
    return Hit.Actor;
}
