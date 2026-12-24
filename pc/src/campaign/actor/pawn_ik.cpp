// pawn_ik.cpp -- the inverse kinematics of APawn: the bone chains of its mesh and the blending of the limbs
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "pawns.h"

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
