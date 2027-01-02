// skeletal_instance_state.cpp -- how an instance of a skeletal mesh is made, stored and given to an actor
#include "skeletal_views.h"
#include "../actor/actor.h"

// VIEW: part of UEHkObject, to be joined with physics/havok_bodies.h.
class UEHkObject : public UObject {
public:
    DWORD hkInitCalled : 1;                 // 0x28

    virtual ~UEHkObject() { ConditionalDestroy(); }
    virtual void VirtualSlot24();           // tells the library about a change; the name is open

    DECLARE_LAZY_CLASS_IN(UEHkObject, L"Engine")
};

// USkeletalMeshInstance::USkeletalMeshInstance
USkeletalMeshInstance::USkeletalMeshInstance()
{
    AimSpeed = 8.f;
    AimReturnSpeed = 8.f;
    FrameTime = -1;
    unk_128 = FCoords(FVector(0.f, 0.f, 0.f));
    unk_10c = 0;
    Character = 0;
    CharacterState = 0;
    Pose = 0;
    StepDampingTarget = 0.f;
    unk_1dc.X = 0.f;
    unk_1dc.Y = 0.f;
    unk_1dc.Z = 0.f;
    StepDamping = 0.f;
    unk_350 = 0;
}

// USkeletalMeshInstance::Serialize
void USkeletalMeshInstance::Serialize(FArchive &Ar)
{
    ULodMeshInstance::Serialize(Ar);
    if (!Ar.IsPersistent()) {
        Ar << Channels;
        Ar << Scalers;
        Ar << BoneAdjustments;
        Ar << BoneDirections;
        Ar << unk_88;
        Ar << AnimSets;
        Ar << AnimLinks;
        Ar << SkinStreams;
        Ar << BoneQuats;
        if (Ar.GetPackageVer() >= 69)
            Ar << unk_d4;
        Ar << BonePositions;
        if (Ar.GetPackageVer() >= 64)
            Ar << unk_ec;
        Ar << unk_f8;
        if (Ar.GetPackageVer() < 69) {
            TArray<FVector> Vectors;
            TArray<INT> Numbers;
            TArray<BYTE> Bytes;
            Ar << Vectors;
            Ar << Numbers;
            Ar << Bytes;
            Vectors.Reset();
            Numbers.Reset();
            Bytes.Reset();
        }
        Ar << MeshCoords;
        Ar << BoneCoords;
        if (Ar.GetPackageVer() >= 74)
            Ar << BoneChains;
    }
}

// USkeletalMeshInstance::SetActor: takes the bounds of the actor's mesh over, and the state that the actor kept while it
// had no instance
void USkeletalMeshInstance::SetActor(AActor *NewOwner)
{
    Owner = NewOwner;
    if (NewOwner) {
        if (NewOwner->Mesh) {
            BoundingBox = NewOwner->Mesh->BoundingBox;
            BoundingSphere = NewOwner->Mesh->BoundingSphere;
        }
        if (NewOwner->AnimInfo) {
            NewOwner->AnimInfo->RestoreInstance(this);
            delete Owner->AnimInfo;
            Owner->AnimInfo = 0;
            if (Owner->HavokData)
                Owner->HavokData->VirtualSlot24();
        }
    }
}

// UMeshAnimation::UMeshAnimation
UMeshAnimation::UMeshAnimation() {}

// UMeshAnimation::Serialize
void UMeshAnimation::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << unk_28;
    Ar << Bones;
    Ar << Movements;
    Ar << Sequences;
}

// UMeshAnimation::InternalConstructor: constructs a set of animations over memory that holds its defaults
void UMeshAnimation::InternalConstructor(void *Place)
{
    new (Place) UMeshAnimation;
}
