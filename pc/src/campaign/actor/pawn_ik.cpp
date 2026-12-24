// pawn_ik.cpp -- the inverse kinematics of APawn: the bone chains of its mesh and the blending of the limbs
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "pawns.h"

// APawn::SetIKCompFlag: the way a chain of bones is worked out. The name is that of the native.
void APawn::SetIKCompFlag(INT BoneChainID, INT CompFlag)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num())
            Instance->BoneChains(BoneChainID).CompFlag = CompFlag;
    }
}

// APawn::GetIKCompFlag: the way a chain of bones is worked out. The name is that of the native.
INT APawn::GetIKCompFlag(INT BoneChainID)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num())
            return Instance->BoneChains(BoneChainID).CompFlag;
    }
    return 0;
}

// APawn::ActivateBoneChain: turns a chain of bones on or off within a time. The name is that of the native.
void APawn::ActivateBoneChain(INT BoneChainID, UBOOL bActivate, FLOAT Time)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num())
            Instance->BoneChains(BoneChainID).Activate(Instance, bActivate, BoneChainID, Time);
    }
}

// APawn::GetIKWalkZValues: the heights of a chain that SetIKWalkZValues sets. The name is invented after that native.
void APawn::GetIKWalkZValues(INT BoneChainID, FLOAT *LowZVal, FLOAT *CollisionZDelta)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num()) {
            FIKBoneChain &Chain = Instance->BoneChains(BoneChainID);
            *LowZVal = Chain.LowZVal;
            *CollisionZDelta = Chain.CollisionZDelta;
        }
    }
}

// APawn::IsBoneChainSettled: whether bit 2 of a chain is set. The name is invented.
UBOOL APawn::IsBoneChainSettled(INT BoneChainID)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num())
            return Instance->BoneChains(BoneChainID).Flags & 4;
    }
    return 0;
}

// APawn::SetBoneChainTarget: gives a chain of bones the place to reach for. The name is that of the native.
void APawn::SetBoneChainTarget(INT Chain, const FVector &WorldPosDelta, const FVector &WorldPos, const FVector &Normal)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && Chain >= 0 && Chain < Instance->BoneChains.Num())
            Instance->BoneChains(Chain).SetTarget(Instance, WorldPosDelta, WorldPos, Normal);
    }
}

// APawn::GetBoneChainTarget: the place that a chain of bones reaches for. The name is invented after SetBoneChainTarget.
void APawn::GetBoneChainTarget(INT BoneChainID, FVector &WorldPosDelta, FVector &WorldPos, FVector &Normal)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num()) {
            FIKBoneChain &Chain = Instance->BoneChains(BoneChainID);
            WorldPos = Chain.WorldPos;
            WorldPosDelta = Chain.WorldPosDelta;
            Normal = Chain.WorldNormal;
        }
    }
}

// APawn::BlendIKTo: blends a chain of bones to a weight within a time. The name is that of the native.
void APawn::BlendIKTo(INT BoneChainID, FLOAT Value, FLOAT Time, UBOOL bForceReset)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num())
            Instance->BoneChains(BoneChainID).BlendTo(Value, Time, bForceReset > 0);
    }
}

// APawn::BlendIKAnimDiffTo: blends the difference between the animation and a chain of bones within a time. The name is
// that of the native.
void APawn::BlendIKAnimDiffTo(INT BoneChainID, FLOAT Value, FLOAT Time, UBOOL bForceReset)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num())
            Instance->BoneChains(BoneChainID).BlendAnimDiffTo(Value, Time, bForceReset > 0);
    }
}

// APawn::GetBoneChainAnimDiffBlendVal: how much of the difference to the animation a chain of bones shows. The name is
// invented after the native GetBoneChainBlendVal.
FLOAT APawn::GetBoneChainAnimDiffBlendVal(INT BoneChainID)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && BoneChainID >= 0 && BoneChainID < Instance->BoneChains.Num())
            return Instance->BoneChains(BoneChainID).AnimDiffBlendVal;
    }
    return 0.0f;
}

// APawn::FadeHumanik: fades the weight of the feet within a time. The name is that of the native.
void APawn::FadeHumanik(FLOAT FadeTo, FLOAT FadeTime)
{
    if (FadeTo != mFootIKGlobalWeight) {
        mFootIKGlobalWeightFadeTo = FadeTo;
        mFootIKGlobalWeightFadeToInTime = FadeTime;
        mFootIKGlobalWeightFadeToCurTime = FadeTime;
        mFootIKGlobalWeightFadeToFrom = mFootIKGlobalWeight;
        if (mFootIKGlobalWeight < 0.0001f)
            ResetHumanIKVars(0);
    }
}
