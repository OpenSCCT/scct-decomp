#include "../build.h"
#include "../script/script_frame.h"
#include "../core/memory_allocator.h"
#include "../object/field.h"
#include "../core/containers.h"
#include "../core/array_shrink.h"
#include "../core/array_shrink_items.h"
#include "../core/array_add_zeroed.h"
#include "../core/array_add.h"
#include "../level/primitive.h"
#include "animation_channel.h"

// The initial allocator dispatches to the C runtime. Engine initialization can replace it.
FMalloc *GMalloc = &GDefaultAllocator;

class UStruct : public UField {};
class UState : public UStruct {};
class UClass : public UState {
public:
    UClass *GetSuperClass() const { return (UClass *)SuperField; }
};
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *Cls = Class; Cls; Cls = Cls->GetSuperClass())
        if (Cls == SomeBase)
            return 1;
    return SomeBase == 0;
}

class UMeshInstance : public UPrimitive {};
class ULodMeshInstance : public UMeshInstance {
public:
    BYTE unk_50[0x28];
};
class USkeletalMeshInstance : public ULodMeshInstance {
public:
    BYTE unk_78[0x94];
    TArray<FBoneScaler> Scalers;
    INT MatchRefBone(FName BoneName);
    UBOOL SetBoneScale(INT Slot, FLOAT BoneScale, FName BoneName);
};
class UMesh : public UPrimitive {
public:
    UMeshInstance *MeshGetInstance(const class AActor *Owner);
};
class ULodMesh : public UMesh {};
class USkeletalMesh : public ULodMesh {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
class AActor : public UObject {
public:
    BYTE unk_28[0x194];
    UMesh *Mesh;
    DECLARE_NATIVE(execSetBoneScale)
};

void AActor::execSetBoneScale(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Slot);
    P_GET_FLOAT_OPTX(BoneScale, 1.0f);
    P_GET_NAME(BoneName);
    P_FINISH;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()))
        ((USkeletalMeshInstance *)Mesh->MeshGetInstance(this))->SetBoneScale(Slot, BoneScale, BoneName);
}

UBOOL USkeletalMeshInstance::SetBoneScale(INT Slot, FLOAT BoneScale, FName BoneName)
{
    if (Slot < 0 || Slot > 256)
        return 0;
    if (Scalers.Num() <= Slot) {
        do {
            Scalers.AddZeroed();
            Scalers(Scalers.Num() - 1).Bone = -1;
        } while (Scalers.Num() <= Slot);
        Scalers.Shrink();
    }
    if (BoneScale != 1.0f && BoneName != NAME_None) {
        INT BoneIndex = MatchRefBone(BoneName);
        if (BoneIndex >= 0) {
            Scalers(Slot).Bone = BoneIndex;
            Scalers(Slot).BoneName = BoneName;
            Scalers(Slot).ScaleUniform = BoneScale;
        }
    } else {
        Scalers(Slot).Bone = -1;
        Scalers(Slot).BoneName = NAME_None;
    }
    return 1;
}
