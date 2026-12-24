// ik_bone_chain.cpp -- FIKBoneChain: a chain of bones that reaches for a place
#include "../actor/pawns.h"
#include "skeletal_mesh.h"

// FIKBoneChain::Init: empties the chain. The name is invented.
void FIKBoneChain::Init()
{
    WorldPosDelta = GDefaultVector;
    WorldPos = GDefaultVector;
    WorldNormal = GDefaultVector;
    BlendVal = 0.0f;
    BlendStart = 0.0f;
    BlendTarget = 0.0f;
    BlendTime = 0.0f;
    BlendElapsed = 0.0f;
    LowZVal = 0.0f;
    CompFlag = 0;
    AnimDiffBlendVal = 0.0f;
    AnimDiffBlendStart = 0.0f;
    AnimDiffBlendTarget = 0.0f;
    AnimDiffBlendTime = 0.0f;
    AnimDiffBlendElapsed = 0.0f;
    FloorDelta = 0.0f;
    unk_74 = 0;
    Flags = 0;
    ActivationTime = 0.0f;
    FullExtensionDelta = 0.0f;
}

// FIKBoneChain::AddBone: adds the bone with this name to the chain. The name comes from the native AddBoneToChain.
void FIKBoneChain::AddBone(USkeletalMeshInstance *Instance, FName BoneName)
{
    if (Instance) {
        INT BoneIndex = Instance->MatchRefBone(BoneName);
        if (BoneIndex >= 0)
            AddBoneIndex(Instance, BoneIndex);
    }
}

// FIKBoneChain::UpdateActive: lets the chain come or go after its Active flag was set anew. While an arm or a leg reaches for a
// place the aiming that belongs to it stops. The name is invented.
void FIKBoneChain::UpdateActive(USkeletalMeshInstance *Instance)
{
    if (!(Flags & IKF_Changed))
        return;
    Flags -= IKF_Changed;
    if (!(Flags & IKF_Active)) {
        if (ActivationTime <= 0.00001f) {
            if (Flags & IKF_Shown)
                Flags -= IKF_Shown;
            BlendVal = 0.f;
            BlendTarget = 0.f;
        } else if (Flags & IKF_Shown) {
            bool bForceReset = true;
            if (BlendTarget == 0.f)
                bForceReset = false;
            BlendTo(0.f, ActivationTime, bForceReset);
        } else
            ResetTarget();
        return;
    }
    if (ActivationTime <= 0.00001f) {
        if (!(Flags & IKF_Shown))
            ResetTarget();
        Flags |= IKF_Shown;
        BlendVal = 1.f;
        BlendTarget = 1.f;
    } else if (!(Flags & IKF_Shown)) {
        bool bForceReset = true;
        if (BlendTarget == 1.f)
            bForceReset = false;
        BlendTo(1.f, ActivationTime, bForceReset);
        if (!(CompFlag & 0x40))
            ResetTarget();
    }
    if (Instance) {
        APawn *Pawn = (APawn *)Instance->Owner;
        if (Pawn->LeftLegChainIKID == ChainID)
            Instance->AimAt(0x20, GDefaultVector, GDefaultVector, 0.f, 0.f, 0.f, 0.f);
        if (Pawn->RightLegChainIKID == ChainID)
            Instance->AimAt(0x40, GDefaultVector, GDefaultVector, 0.f, 0.f, 0.f, 0.f);
        if (Pawn->LeftArmChainIKID == ChainID)
            Instance->AimAt(0x80, GDefaultVector, GDefaultVector, 0.f, 0.f, 0.f, 0.f);
        if (Pawn->RightArmChainIKID == ChainID)
            Instance->AimAt(0x100, GDefaultVector, GDefaultVector, 0.f, 0.f, 0.f, 0.f);
    }
}

// FIKBoneChain::AddBoneIndex: adds a bone to the end of the chain. The name is invented.
void FIKBoneChain::AddBoneIndex(USkeletalMeshInstance *Instance, INT BoneIndex)
{
    if (Instance && Instance->GetMesh()) {
        TArray<FMeshBone> &Skeleton = ((USkeletalMesh *)Instance->GetMesh())->RefSkeleton;
        if (BoneIndex >= 0 && BoneIndex < Skeleton.Num()) {
            INT i = Bones.AddZeroed();
            FIKBone &Bone = Bones(i);
            Bone.BoneIndex = BoneIndex;
            Bone.Length = 0.f;
            if (i > 0 && Skeleton.Num() > 0) {
                FIKBone &Previous = Bones(i - 1);
                FMeshBone &RefBone = Skeleton(BoneIndex);
                Previous.Length = RefBone.Position.Size();
            }
        }
    }
}

// FIKBoneChain::UpdateBlend: goes on with the two blends that BlendTo and BlendAnimDiffTo started. The name is invented.
inline void FIKBoneChain::UpdateBlend(FLOAT DeltaTime)
{
    BlendElapsed += DeltaTime;
    if (BlendElapsed >= BlendTime) {
        BlendStart = BlendTarget;
        BlendVal = BlendTarget;
        BlendTime = 0.f;
        BlendElapsed = 0.f;
    } else
        BlendVal = (BlendTarget - BlendStart) / BlendTime * BlendElapsed + BlendStart;
    if (BlendVal >= 0.0001f)
        Flags |= IKF_Shown;
    else {
        if (CompFlag & 0x40)
            CompFlag -= 0x40;
        if (Flags & IKF_Shown)
            Flags -= IKF_Shown;
    }
    AnimDiffBlendElapsed += DeltaTime;
    if (AnimDiffBlendElapsed >= AnimDiffBlendTime) {
        AnimDiffBlendStart = AnimDiffBlendTarget;
        AnimDiffBlendVal = AnimDiffBlendTarget;
        AnimDiffBlendTime = 0.f;
        AnimDiffBlendElapsed = 0.f;
    } else
        AnimDiffBlendVal = (AnimDiffBlendTarget - AnimDiffBlendStart) / AnimDiffBlendTime * AnimDiffBlendElapsed + AnimDiffBlendStart;
}

// USkeletalMeshInstance::UpdateBoneChains: goes on with every chain of the pawn. The name is invented.
void USkeletalMeshInstance::UpdateBoneChains(FLOAT DeltaTime)
{
    if (Owner->bIsPawn) {
        for (INT i = 0; i < BoneChains.Num(); i++) {
            FIKBoneChain &Chain = BoneChains(i);
            Chain.UpdateActive(this);
            Chain.UpdateBlend(DeltaTime);
        }
        UpdateFeet(DeltaTime);
        UpdateHands(DeltaTime);
    }
}
