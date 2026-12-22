// versus_actor_attach.cpp -- AActor::AttachToBone
#include "versus_actor_members.h"

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UField *Super = Class; Super; Super = Super->SuperField) {
        if (Super == SomeBase)
            return 1;
    }
    return 0;
}

class USkeletalMeshInstance : public UObject {
public:
    INT FindBoneIndex(FName BoneName);
};
class UMesh : public UObject {
public:
    USkeletalMeshInstance *MeshGetInstance(const AActor *InOwner);
};
class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// (0, 0, 1), which the retail code reaches through a pointer as it does imported data
__declspec(dllimport) extern const FVector UnitZVector;

// AActor::AttachToBone
UBOOL AActor::AttachToBone(AActor *Attachment, FName BoneName)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        if (Mesh->MeshGetInstance(this)->FindBoneIndex(BoneName) > -1 && Attachment
            && Attachment->IsValid()) {
            Attachment->AttachmentBone = BoneName;
            Attachment->SetBase(this, UnitZVector, 1);
            return 1;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_AttachToBone(AActor *Actor, AActor *Attachment, FName BoneName)
{
    Actor->AttachToBone(Attachment, BoneName);
}
