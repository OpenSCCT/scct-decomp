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

// The pointer at 0x10ccacbc to (0, 0, 1). The name is invented.
extern const FVector *GMath_UnitZ;

// AActor::AttachToBone
UBOOL AActor::AttachToBone(AActor *Attachment, FName BoneName)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        if (Mesh->MeshGetInstance(this)->FindBoneIndex(BoneName) > -1 && Attachment
            && Attachment->IsValid()) {
            Attachment->AttachmentBone = BoneName;
            Attachment->SetBase(this, *GMath_UnitZ, 1);
            return 1;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_AttachToBone(AActor *Actor, AActor *Attachment, FName BoneName)
{
    Escape(&GMath_UnitZ);
    Actor->AttachToBone(Attachment, BoneName);
}
