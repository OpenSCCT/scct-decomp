// actor_anim_fades.cpp -- AActor: one animation takes over from another
#include "../object/class.h"
#include "skeleton_sync.h"

// AActor::SynchAnim: plays an animation that takes its blending, its frame or its time from another channel. The name
// comes from the C++ block of the package.
void AActor::SynchAnim(INT Channel, FName Sequence, FLOAT TweenTime, UBOOL bLoop, INT TargetChannel, FLOAT BlendAlpha,
    FName BoneName, UBOOL bBackward, UBOOL bContinueAtFrame, UBOOL bForceMatchFrame, UBOOL bBlendFollowsTween)
{
    if (!Mesh)
        return;
    Mesh->MeshGetInstance(this);
    USkeletonSync *Instance = (USkeletonSync *)Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance)
        return;
    if (bBlendFollowsTween) {
        Instance->AnimBlendToAlpha(Channel, BlendAlpha, TweenTime, 1);
    } else {
        FLOAT Alpha = BlendAlpha != -1.0f ? BlendAlpha : Instance->GetBlendAlpha(Channel);
        Instance->ApplyBlendParams(Channel, Alpha, 0.0f, 0.0f, BoneName);
    }
    if (!bContinueAtFrame) {
        Instance->SetAnimSequence(Channel, Sequence);
        Instance->SetAnimFrame(Channel, Instance->GetActiveAnimFrame(TargetChannel), 0);
    } else if (bForceMatchFrame) {
        Instance->SetAnimSequence(Channel, Sequence);
        FLOAT Part = Instance->GetActiveAnimFrame(TargetChannel) / Instance->GetAnimRate(TargetChannel);
        Instance->SetAnimFrame(Channel, Instance->GetAnimRate(Channel) * Part, 0);
    }
    PlayAnim(Channel, Sequence, 1.0f, TweenTime, bLoop, bBackward, bContinueAtFrame, 0);
    if (bContinueAtFrame)
        Instance->SetTweenTarget(Channel, Instance->GetTweenTarget(TargetChannel));
}

// AActor::FadeAnim: copies the animation of a channel to another one and fades from one to the other. The name comes
// from the C++ block of the package.
void AActor::FadeAnim(INT Channel, INT TargetChannel, FLOAT BlendAlpha, FLOAT FadeOutTime, UBOOL ReplaceIfSame)
{
    if (!Mesh)
        return;
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance)
        return;
    if (ReplaceIfSame) {
        Instance->CopyChannel(Channel, TargetChannel);
        Instance->AnimBlendToAlpha(Channel, BlendAlpha, FadeOutTime, 1);
        Instance->AnimBlendToAlpha(TargetChannel, 0.0f, FadeOutTime, 1);
    } else if (Instance->GetActiveAnimSequence(Channel) != Instance->GetActiveAnimSequence(TargetChannel)) {
        Instance->CopyChannel(Channel, TargetChannel);
        Instance->AnimBlendToAlpha(Channel, BlendAlpha, FadeOutTime, 1);
        Instance->AnimBlendToAlpha(TargetChannel, 0.0f, FadeOutTime, 1);
    }
}
