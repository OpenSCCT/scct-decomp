// skeletal_system.cpp -- UEHkSkeletalSystem: an actor whose bones are bodies of the physics world

#include "ragdoll_actor_views.h"

#include "../lib/havok/timer_stream.h"

// The place of a body in units of the game, with its turn the other way round (0x8a9e0). The name is invented.
void GetUnrealMatrix(const hkTransform &Place, FLOAT Scale, FMatrix &Result);

// UEHkSkeletalSystem::PostLoad: the bodies of a loaded ragdoll get their actor and a listener. Slot 8 of the vtable.
void UEHkSkeletalSystem::PostLoad()
{
    if (!GIsEditor && Owner) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Owner->MeshInstance;
        if (Instance && Instance->RagdollBodies.Num()) {
            for (INT i = 0; i < Instance->RagdollBodies.Num(); i++) {
                SetShapeOwner(Instance->RagdollBodies(i).Body, Owner);
            }
            new(L"UnrealEntityListener") UnrealEntityListener(Instance->RagdollBodies, Owner);
        }
    }
}

// GetRagdollBody: a body of the ragdoll by its number, or 0. The name is invented.
hkRigidBody *GetRagdollBody(USkeletalMeshInstance *Instance, INT Index)
{
    if (Index >= Instance->RagdollBodies.Num()) {
        return 0;
    }
    return Instance->RagdollBodies(Index).Body;
}

// GetBoneTransform: where the physics library has to put a bone so that the box of a body lies at Body. The name is
// invented.
hkTransform GetBoneTransform(const hkTransform &Body, USkeletalMesh *Mesh, INT Bone)
{
    FCoords Coords;
    {
        FMatrix Matrix;
        GetUnrealMatrix(Body, 100.0f, Matrix);
        Coords = Matrix.Coords();
    }
    FVector Offset(0.0f, 0.0f, 0.0f);
    for (INT i = 0; i < Mesh->RagdollBoxes.Num(); i++) {
        if (Mesh->RagdollBoxes(i).Bone == Bone) {
            Offset = Mesh->RagdollBoxes(i).Offset;
            break;
        }
    }
    Coords.Origin -= Offset.TransformVectorBy(GMath.UnitCoords * Coords.OrthoRotation());
    {
        hkTransform Result;
        GetHavokTransform(Coords.Origin, Coords.OrthoRotation(), HAVOK_SCALE, Result);
        return Result;
    }
}

// AHavokActor::DeactivateRagdoll: puts the bodies of the ragdoll to sleep. The name is invented.
void AHavokActor::DeactivateRagdoll()
{
    ULevel *Level = GetLevel();
    UEHkSkeletalSystem *System = Cast<UEHkSkeletalSystem>(HavokData);
    if (System) {
        USkeletalMesh *SkelMesh = Mesh ? Cast<USkeletalMesh>(Mesh) : 0;
        for (INT i = System->RigidBodyRootBoneIndex; i <= System->RigidBodyLastBoneIndex; i++) {
            hkRigidBody *Body = HAVOK_DATA(Level)->FindRagdollBody(i, System->RigidBodySystemNumber);
            if (Body) {
                Body->deactivate();
            }
        }
    }
}

// AActor::VirtualSlot36: takes the ragdoll of the actor out of the physics world. Slot 36 of the vtable.
void AActor::VirtualSlot36()
{
    UEHkSkeletalSystem *System = Cast<UEHkSkeletalSystem>(HavokData);
    if (System) {
        USkeletalMesh *SkelMesh = 0;
        if (Mesh) {
            SkelMesh = Cast<USkeletalMesh>(Mesh);
        }
        USkeletalMeshInstance *Instance = SkelMesh->MeshGetInstance(this);
        INT i;
        for (i = 0; i < SkelMesh->RagdollLooseBones.Num(); i++) {
            if (i < Instance->BoneUses.Num()) {
                Instance->BoneUses(SkelMesh->RagdollLooseBones(i).Bone).bRagdoll = 0;
            }
        }
        Instance->SeparatedPairs.Empty();
        if (bUseCollision && GetLevel()->Hash) {
            GetLevel()->Hash->RemoveActor(this);
        }
        UHkLevelData *Data = HAVOK_DATA(GetLevel());
        if (Data && Data->World) {
            for (i = 0; i < Instance->RagdollHinges.Num(); i++) {
                hkConstraint *Constraint = Instance->RagdollHinges(i);
                Constraint->removeReference();
                Data->World->removeConstraint(Constraint);
            }
            Instance->RagdollHinges.Empty();
            for (i = 0; i < Instance->RagdollJoints.Num(); i++) {
                hkConstraint *Constraint = Instance->RagdollJoints(i);
                Constraint->removeReference();
                Data->World->removeConstraint(Constraint);
            }
            Instance->RagdollJoints.Empty();
            for (i = 0; i < Instance->RagdollBodies.Num(); i++) {
                FSkeletonBody &Part = Instance->RagdollBodies(i);
                Part.Body->removeReference();
                Data->World->removeEntity(Part.Body);
            }
            Instance->RagdollBodies.Empty();
            Data->RemoveRagdoll(System->RigidBodySystemNumber);
            Data->RemoveRagdollActor(this);
        }
        System->CachedLastRigidBodyRootBoneIndex = System->RigidBodyRootBoneIndex + 1;
        System->RigidBodySystemNumber = 0;
        System->RigidBodyRootBoneIndex = 0;
        System->RigidBodyLastBoneIndex = 0;
        bCollides = 1;
        if (bUseCollision && GetLevel()->Hash) {
            GetLevel()->Hash->AddActor(this);
        }
    }
}

// UHkLevelData::SyncBonesToBodies: puts the bodies of a ragdoll where the animation has the bones. The name follows the
// text of its timer.
void UHkLevelData::SyncBonesToBodies(AActor *Actor)
{
    HK_TIMER_BEGIN("UE: Sync Bones2Phys");
    UEHkSkeletalSystem *System = Cast<UEHkSkeletalSystem>(Actor->HavokData);
    if (!System) {
        HK_TIMER_END();
        return;
    }
    USkeletalMesh *SkelMesh = 0;
    if (Actor->Mesh) {
        SkelMesh = Cast<USkeletalMesh>(Actor->Mesh);
    }
    USkeletalMeshInstance *Instance = SkelMesh->MeshGetInstance(Actor);
    for (INT i = 0; i < Instance->RagdollBodies.Num(); i++) {
        FSkeletonBody &Part = Instance->RagdollBodies(i);
        hkRigidBody *Body = Part.Body;
        FVector Offset(0.0f, 0.0f, 0.0f);
        for (INT j = 0; j < SkelMesh->RagdollBoxes.Num(); j++) {
            FRagdollBox &Box = SkelMesh->RagdollBoxes(j);
            if (Box.Bone == Part.Bone) {
                Offset = Box.Offset;
                break;
            }
        }
        FCoords Coords = Instance->BoneCoords(Part.Bone);
        FCoords PlaceCoords = Coords * Instance->RootCoords;
        FVector Place = PlaceCoords.Origin;
        FCoords TurnCoords = Coords.Transpose() * Instance->RootCoords;
        FVector Location = Offset.TransformVectorBy(TurnCoords.Transpose()) + Place;
        FRotator Turn = TurnCoords.OrthoRotation();
        hkTransform Transform;
        GetHavokTransform(Location, Turn, HAVOK_SCALE, Transform);
        ((hkPlacedBody *)Body)->setTransform(Transform);
    }
    HK_TIMER_END();
}
