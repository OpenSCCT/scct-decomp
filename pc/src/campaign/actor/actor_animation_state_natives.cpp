// actor_animation_state_natives.cpp -- script native AActor::execStopAnimating.

#include "../script/script_frame_partial.h"
#include "actor_partial.h"
#include "../mesh/mesh_classes.h"
#include "../object/class_partial.h"

// AActor::execStopAnimating
void AActor::execStopAnimating(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (Mesh)
    {
        Mesh->MeshGetInstance(this);
        MeshInstance->StopAnimating();
    }
}

// AActor::execIsTweening
void AActor::execIsTweening(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_FINISH;
    *(DWORD *)Result = 0;
    if (Mesh)
    {
        Mesh->MeshGetInstance(this);
        *(DWORD *)Result = MeshInstance->IsAnimTweening(Channel) != 0;
    }
}

// AActor::execHasAnim
void AActor::execHasAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Sequence);
    P_FINISH;
    if (Mesh)
    {
        Mesh->MeshGetInstance(this);
        *(DWORD *)Result = MeshInstance->FindAnim(Sequence) != 0;
    }
    else
        Stack.Logf(L"HasAnim: No mesh");
}

// AActor::execSetMesh
void AActor::execSetMesh(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UMesh, NewMesh);
    P_GET_UBOOL(bKeepAnim);
    P_FINISH;
    if (Mesh == NewMesh)
        return;
    if (NewMesh && NewMesh->IsA(USkeletalMesh::StaticClass()) && bKeepAnim)
        Mesh->MeshGetInstance(this)->SetMesh(NewMesh);
    Mesh = NewMesh;
}

// AActor::execLinkSkelAnim
void AActor::execLinkSkelAnim(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UMeshAnimation, Anim);
    P_FINISH;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()))
    {
        if (!Anim)
        {
            USkeletalMesh *SkelMesh = (USkeletalMesh *)Mesh;
            ((USkeletalMeshInstance *)Mesh->MeshGetInstance(this))->LinkSkelAnim(SkelMesh->unk_210);
        }
        ((USkeletalMeshInstance *)Mesh->MeshGetInstance(this))->LinkSkelAnim(Anim);
    }
}

// AActor::execLockRootTrack
void AActor::execLockRootTrack(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_OPTX(Option, 1);
    P_FINISH;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()))
    {
        Mesh->MeshGetInstance(this);
        ((USkeletalMeshInstance *)MeshInstance)->LockRootTrack(Option);
    }
}

// AActor::execAnimBlendToAlpha
void AActor::execAnimBlendToAlpha(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_FLOAT(DestAlpha);
    P_GET_FLOAT(TweenTime);
    P_FINISH;
    AnimBlendToAlpha(Channel, DestAlpha, TweenTime);
}

// AActor::execGetNotifyChannel
void AActor::execGetNotifyChannel(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()))
    {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)Mesh->MeshGetInstance(this);
        *(INT *)Result = Instance->unk_bc;
    }
    else
        *(INT *)Result = 0;
}

// AActor::execEnableChannelNotify
void AActor::execEnableChannelNotify(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_INT_OPTX(Switch, 1);
    P_FINISH;
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()))
    {
        ((USkeletalMeshInstance *)Mesh->MeshGetInstance(this))->EnableChannelNotify(Channel, Switch);
    }
}

// AActor::execAnimIsInGroup
void AActor::execAnimIsInGroup(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_NAME(GroupName);
    P_FINISH;
    *(DWORD *)Result = 0;
    if (Mesh)
    {
        Mesh->MeshGetInstance(this);
        FName Sequence;
        if ((Sequence = MeshInstance->GetActiveAnimSequence(Channel)) != NAME_None)
        {
            void *Anim = MeshInstance->FindAnim(Sequence);
            if (Anim)
                *(DWORD *)Result = MeshInstance->AnimIsInGroup(Anim, GroupName) != 0;
        }
    }
}

// AActor::execSetIKFade
// Parameters are named by position; the script declaration is not decoded yet. Both are
// floats as far as the bytes tell: with two integers the compiler allocates other registers.
void AActor::execSetIKFade(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(Option1);
    P_GET_FLOAT(Option2);
    P_FINISH;
    SetIKFade(Option1, Option2);
}
