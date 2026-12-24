// pawn_natives.cpp -- script natives of APawn: bone chains, inverse kinematics, mirrored animations and fences
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "../script/script_frame.h"
#include "../script/script_params.h"
#include "pawns.h"

// APawn::MirrorAnim: mirrors the animations of the pawn. The name is that of the native.
void APawn::MirrorAnim(UBOOL bMirror, UBOOL bMirrorLegOnly)
{
    if (Mesh) {
        Mesh->MeshGetInstance(this);
        MeshInstance->MirrorAnim(bMirror, bMirrorLegOnly);
    }
}

// APawn::execMirrorAnim: plays the animations of the pawn mirrored or stops that. The name comes from
// the native table.
void APawn::execMirrorAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_UBOOL(mirror);
    P_GET_UBOOL(mirrorlegonly);
    P_FINISH;

    MirrorAnim(mirror, mirrorlegonly);
}

// APawn::IsMirrorAnim: whether the animations are mirrored. The name is that of the native.
UBOOL APawn::IsMirrorAnim()
{
    if (Mesh) {
        Mesh->MeshGetInstance(this);
        return MeshInstance->IsMirrorAnim();
    }
    return 0;
}

// APawn::execIsMirrorAnim: whether the animations of the pawn are mirrored. The name comes from the
// native table.
void APawn::execIsMirrorAnim(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = IsMirrorAnim();
}

// APawn::execCreateBoneChain: adds an empty chain of bones and returns its number, or -1. The name comes from the native
// table.
void APawn::execCreateBoneChain(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    USkeletalMeshInstance *Instance = 0;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        Instance = (USkeletalMeshInstance *)MeshInstance;
    }
    if (!Instance) {
        *(INT *)Result = -1;
        return;
    }
    INT Index = Instance->BoneChains.Add();
    appMemzero(&Instance->BoneChains(Index), sizeof(FIKBoneChain));
    Instance->BoneChains(Index).Init();
    *(INT *)Result = Index;
}

// APawn::execAddBoneToChain: adds a bone to a chain. The name comes from the native table.
void APawn::execAddBoneToChain(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(in_chain);
    P_GET_NAME(in_BoneName);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && in_chain >= 0 && in_chain < Instance->BoneChains.Num())
            Instance->BoneChains(in_chain).AddBone(Instance, in_BoneName);
    }
}

// APawn::execSetIKWalkZValues: how far a foot may leave the height of the animation. The name comes
// from the native table.
void APawn::execSetIKWalkZValues(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(in_chain);
    P_GET_FLOAT(in_lowzval);
    P_GET_FLOAT(in_collisionzdelta);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && in_chain >= 0 && in_chain < Instance->BoneChains.Num()) {
            FIKBoneChain &Chain = Instance->BoneChains(in_chain);
            Chain.LowZVal = in_lowzval;
            Chain.CollisionZDelta = in_collisionzdelta;
        }
    }
}

// APawn::execSetIKFullExtensionDelta: how far a chain may stretch. The name comes from the native
// table.
void APawn::execSetIKFullExtensionDelta(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(in_chain);
    P_GET_FLOAT(in_delta);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && in_chain >= 0 && in_chain < Instance->BoneChains.Num())
            Instance->BoneChains(in_chain).FullExtensionDelta = in_delta;
    }
}

// APawn::execGetBoneChainBlendVal: how a chain is blended just now. The name comes from the native
// table.
void APawn::execGetBoneChainBlendVal(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(in_chain);
    P_GET_FLOAT_REF(outVal);
    P_GET_FLOAT_REF(OutTime);
    P_GET_FLOAT_REF(outTarget);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance && in_chain >= 0 && in_chain < Instance->BoneChains.Num()) {
            FIKBoneChain &Chain = Instance->BoneChains(in_chain);
            *outVal = Chain.BlendVal;
            *OutTime = Chain.BlendTime;
            *outTarget = Chain.BlendTarget;
        }
    }
}

// APawn::GetStepDamping: how softly the feet follow steps. The name is that of the native.
FLOAT APawn::GetStepDamping()
{
    if (MeshInstance)
        return ((USkeletalMeshInstance *)MeshInstance)->StepDamping;
    return 0.0f;
}

// APawn::execGetStepDamping: how softly the feet follow steps. The name comes from the native table.
void APawn::execGetStepDamping(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(FLOAT *)Result = GetStepDamping();
}

// APawn::execSetStepDamping: sets how softly the feet follow steps. The name comes from the native
// table.
void APawn::execSetStepDamping(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(stepDamp);
    P_FINISH;

    if (MeshInstance)
        ((USkeletalMeshInstance *)MeshInstance)->StepDamping = stepDamp;
}

// APawn::execSetBoneChainTarget: the script door to SetBoneChainTarget. The name comes from the native
// table.
void APawn::execSetBoneChainTarget(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(in_chain);
    P_GET_VECTOR(in_worldposdelta);
    P_GET_VECTOR(in_worldpos);
    P_GET_VECTOR(in_normal);
    P_FINISH;

    SetBoneChainTarget(in_chain, in_worldposdelta, in_worldpos, in_normal);
}

// APawn::execCalculateIKValues: the script door to CalculateIKValues. The name comes from the native
// table.
void APawn::execCalculateIKValues(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(in_compflag);
    P_GET_FLOAT_OPTX(in_BlendToAlpha, 1.0f);
    P_GET_FLOAT(in_BlentToTime);
    P_FINISH;

    CalculateIKValues(in_compflag, in_BlendToAlpha, in_BlentToTime);
}

// APawn::execResetHumanIKVars: the script door to ResetHumanIKVars. The name comes from the native
// table.
void APawn::execResetHumanIKVars(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(in_beginend);
    P_FINISH;

    ResetHumanIKVars(in_beginend);
}

// APawn::execAddDeltaToHumanik: the script door to AddDeltaToHumanik. The name comes from the native
// table.
void APawn::execAddDeltaToHumanik(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(in_vect);
    P_FINISH;

    AddDeltaToHumanik(in_vect);
}

// APawn::execFadeHumanik: the script door to FadeHumanik. The name comes from the native table.
void APawn::execFadeHumanik(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(in_fadeto);
    P_GET_FLOAT(in_fadetime);
    P_FINISH;

    FadeHumanik(in_fadeto, in_fadetime);
}

// APawn::execIsFadeHumanikDone: whether the feet have finished fading. The name comes from the native
// table.
void APawn::execIsFadeHumanikDone(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = mFootIKGlobalWeightFadeToCurTime <= 0.000001f;
}

// APawn::execBlendIKTo: the script door to BlendIKTo. The name comes from the native table.
void APawn::execBlendIKTo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(in_bonechainID);
    P_GET_FLOAT(in_value);
    P_GET_FLOAT(in_time);
    P_GET_UBOOL(in_forcereset);
    P_FINISH;

    BlendIKTo(in_bonechainID, in_value, in_time, in_forcereset);
}

// APawn::execBlendIKAnimDiffTo: the script door to BlendIKAnimDiffTo. The name comes from the native
// table.
void APawn::execBlendIKAnimDiffTo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(in_bonechainID);
    P_GET_FLOAT(in_value);
    P_GET_FLOAT(in_time);
    P_GET_UBOOL(in_forcereset);
    P_FINISH;

    BlendIKAnimDiffTo(in_bonechainID, in_value, in_time, in_forcereset);
}

// APawn::execCastFeetRay: looks for ground under a foot. The name comes from the native table.
void APawn::execCastFeetRay(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(HitLocation);
    P_GET_VECTOR_REF(HitNormal);
    P_GET_VECTOR(ToePos);
    P_GET_OBJECT_REF(UMaterial, out_Material);
    P_GET_OBJECT_REF(UPrimitive, out_Primitive);
    P_GET_INT(in_RayID);
    P_FINISH;

    *(AActor **)Result = CastFeetRay(HitLocation, HitNormal, ToePos, out_Material, out_Primitive, in_RayID);
}

// APawn::execCheckFence: whether a fence stands in front of a place. The name comes from the native
// table.
void APawn::execCheckFence(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(Normal);
    P_GET_OBJECT_REF(AActor, wall);
    P_GET_VECTOR(Pos);
    P_GET_ROTATOR(Rot);
    P_FINISH;

    *wall = 0;
    *(UBOOL *)Result = CheckFence(Normal, wall, Pos, Rot);
}
