// versus_anim_notify_effect_link.cpp -- AActor::AttachToBone, linked in as context
//
// Never a unit of its own.
#include "versus_anim_notify_effect.h"

class UMesh : public UObject {
public:
    USkeletalMeshInstance *MeshGetInstance(const AActor *InOwner);
};
class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
};

// The pointer at 0x10ccacbc to (0, 0, 1). The name is invented.
extern const FVector *GMath_UnitZ;

// 0x91840
UBOOL AActor::AttachToBone(AActor *Attachment, FName BoneName)
{
    if (Mesh && Mesh->IsA(&USkeletalMesh::PrivateStaticClass)) {
        if (Mesh->MeshGetInstance(this)->FindBoneIndex(BoneName) > -1 && Attachment
            && Attachment->IsValid()) {
            Attachment->AttachmentBone = BoneName;
            Attachment->SetBase(this, *GMath_UnitZ, 1);
            return 1;
        }
    }
    return 0;
}

void Driver_AttachToBone(AActor *Actor, AActor *Attachment, FName BoneName)
{
    Actor->AttachToBone(Attachment, BoneName);
    Attachment->AttachToBone(Actor, BoneName);
}
