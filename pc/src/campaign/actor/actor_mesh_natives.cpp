// actor_mesh_natives.cpp -- script natives of AActor that work on the animation channels of its mesh
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "../script/script_frame.h"
#include "../script/script_params.h"

// AActor::execLockBone: holds a bone where it is. The name comes from the native table.
void AActor::execLockBone(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(BoneName);
    P_GET_INT(Space);
    P_GET_FLOAT(FadeIn);
    P_GET_FLOAT(FadeOut);
    P_GET_FLOAT(Alpha);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()))
        ((USkeletalMeshInstance *)Mesh->MeshGetInstance(this))->LockBone(BoneName, Space, FadeIn, FadeOut, Alpha);
}

// AActor::execGetAnimCurFrame: the frame that a channel shows. The name comes from the native table.
void AActor::execGetAnimCurFrame(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_FINISH;

    FLOAT CurFrame = 0.0f;
    if (Mesh) {
        Mesh->MeshGetInstance(this);
        CurFrame = MeshInstance->GetActiveAnimFrame(Channel);
    }
    *(FLOAT *)Result = CurFrame;
}

// AActor::GetAnimNumFrame: how many frames an animation has. The name is that of the native.
FLOAT AActor::GetAnimNumFrame(FName Sequence)
{
    FLOAT NumFrame = 0.0f;
    if (MeshInstance) {
        UMeshAnimation *AnimSet = ((USkeletalMeshInstance *)MeshInstance)->FindAnimSet(Sequence);
        if (AnimSet) {
            FAnimSequence *Anim = AnimSet->GetAnimSequence(Sequence);
            if (Anim)
                NumFrame = Anim->NumFrames;
        }
    }
    return NumFrame;
}

// AActor::execGetAnimNumFrame: how many frames an animation has. The name comes from the native table.
void AActor::execGetAnimNumFrame(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Sequence);
    P_FINISH;

    *(FLOAT *)Result = GetAnimNumFrame(Sequence);
}

// AActor::execIsAnimBackward: whether a channel plays backward. The name comes from the native table.
void AActor::execIsAnimBackward(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_FINISH;

    *(UBOOL *)Result = 0;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        if (Instance)
            *(UBOOL *)Result = Instance->IsAnimBackward(Channel) != 0;
    }
}

// AActor::execForceBackward: makes a channel play backward or forward. The name comes from the native
// table.
void AActor::execForceBackward(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_UBOOL(bBackward);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        if (Instance)
            Instance->ForceBackward(Channel, bBackward);
    }
}

// AActor::execForceFrame: puts a channel on a frame. The name comes from the native table.
void AActor::execForceFrame(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_FLOAT(ForceFrame);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        if (Instance)
            Instance->ForceFrame(Channel, ForceFrame);
    }
}

// AActor::execSetAnimFrame: moves a channel to a frame. The name comes from the native table.
void AActor::execSetAnimFrame(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_FLOAT(in_frame);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        if (Instance)
            Instance->SetAnimFrame(Channel, in_frame, 0);
    }
}

// AActor::execSetAnimRate: how fast a channel plays. The name comes from the native table.
void AActor::execSetAnimRate(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_FLOAT(AnimRate);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        if (Instance)
            Instance->SetAnimRate(Channel, AnimRate);
    }
}

// AActor::execIsSequenceInCurrentAnim: whether the first channel plays an animation of the set that
// holds a sequence. The name comes from the native table.
void AActor::execIsSequenceInCurrentAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(AnimSequence);
    P_FINISH;

    *(UBOOL *)Result = 0;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        if (Instance) {
            UMeshAnimation *CurrentSet = Instance->GetChannelAnimSet(0);
            *(UBOOL *)Result = CurrentSet == Instance->FindAnimSet(AnimSequence);
        }
    }
}
