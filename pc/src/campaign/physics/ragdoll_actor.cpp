// ragdoll_actor.cpp -- how an actor becomes a ragdoll

#include "ragdoll_actor_views.h"

#include "../actor/level_infos.h"
#include "../lib/havok/timer_stream.h"
#include "../object/name.h"
#include "actor_slot_views.h"

// AHavokActor::InitRagdoll: lists the bodies of the actor's ragdoll at the level, finds the first and the last bone that
// have one and marks the bones that the ragdoll moves. Slot 32 of the vtable of AActor.
bool AHavokActor::InitRagdoll()
{
    ULevel *MyLevel;
    if (!bDeleteMe && (MyLevel = GetLevel()) != 0 && HAVOK_DATA(MyLevel)) {
        if (GIsEditor) {
            return true;
        }
        UEHkSkeletalSystem *System = Cast<UEHkSkeletalSystem>(HavokData);
        if (!System) {
            return false;
        }
        USkeletalMesh *SkelMesh = Cast<USkeletalMesh>(Mesh);
        if (!SkelMesh) {
            return false;
        }
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)SkelMesh->MeshGetInstance(this);
        if (!Instance->IsA(USkeletalMeshInstance::StaticClass())) {
            return false;
        }
        HK_TIMER_BEGIN("UE: Init Ragdoll Actor");
        if (bStatic) {
            bStatic = 0;
        }
        INT NumBones = SkelMesh->RefSkeleton.Num();
        if (Instance->NumChannels && !((AActorSlotView *)this)->VirtualSlot158()) {
            Instance->BoneDirections.Empty(0);
        }
        {
            INT NumFrameBones = 0;
            Instance->GetFrame(this, 0, 0, 0, NumFrameBones, 2);
        }
        FRagdollSystem *Ragdoll = new(HAVOK_DATA(MyLevel)->Ragdolls) FRagdollSystem;
        System->RigidBodySystemNumber = HAVOK_DATA(MyLevel)->Ragdolls.Num();
        Instance->InitRagdoll();
        for (INT i = 0; i < Instance->RagdollBodies.Num(); i++) {
            FSkeletonBody &Bone = Instance->RagdollBodies(i);
            hkRigidBody *Body = Bone.Body;
            FRagdollPart *Part = new(Ragdoll->Bodies) FRagdollPart;
            Part->Body = Body;
            Body->addReference();
            Part->BoneName = *SkelMesh->RefSkeleton(Bone.Bone).Name;
            Part->Bone = Bone.Bone;
        }
        SetCollision(0);
        UBOOL bFirst = 1;
        hkArray<UBOOL> Moved;
        Moved.setSize(NumBones);
        for (INT i = 0; i < NumBones; i++) {
            FName BoneName(*SkelMesh->RefSkeleton(i).Name, FNAME_Add);
            const TCHAR *NameText = *BoneName;
            hkRigidBody *Body = HAVOK_DATA(MyLevel)->FindRagdollBody(NameText, System->RigidBodySystemNumber);
            if (!Body) {
                Moved[i] = bFirst;
            } else {
                if (bFirst) {
                    System->RigidBodyRootBoneIndex = i;
                }
                HAVOK_DATA(MyLevel)->SetRagdollBone(Body, i, System->RigidBodySystemNumber);
                System->RigidBodyLastBoneIndex = i;
                if (bFirst) {
                    INT Parent = i;
                    while (Parent) {
                        Parent = SkelMesh->RefSkeleton(Parent).ParentIndex;
                    }
                    bFirst = 0;
                }
                Moved[i] = 1;
            }
        }
        for (INT i = 0; i < NumBones; i++) {
            if (Moved[i]) {
                INT Parent = SkelMesh->RefSkeleton(i).ParentIndex;
                while (Parent > 0 && !Moved[Parent]) {
                    Parent = SkelMesh->RefSkeleton(Parent).ParentIndex;
                }
            }
        }
        for (INT i = 0; i < SkelMesh->RagdollLooseBones.Num(); i++) {
            Instance->BoneUses(SkelMesh->RagdollLooseBones(i).Bone).bRagdoll = 1;
        }
        SetCollision(1);
        PrePivot = GDefaultVector;
        bCollides = 0;
        ColFlagPlayer = 0;
        ColFlagNPC = 0;
        ColFlagProj = 3;
        HAVOK_DATA(MyLevel)->AddRagdollActor(this);
        HK_TIMER_END();
        return true;
    }
    return false;
}
