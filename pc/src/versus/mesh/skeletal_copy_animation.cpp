// skeletal_copy_animation.cpp -- copies the playing animation of one channel to another
// The name of the function is invented from what it does. The channels of the pawns are copied in
// pairs with it.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "animation_channel.h"

class USkeletalMeshInstance {
public:
    UBOOL ValidateAnimChannel(INT Channel);
    // noinline stands for the callers this link does not have.
    __declspec(noinline) void CopyAnimation(INT SrcChannel, INT DestChannel);

    BYTE unk_0[0x100];
    TArray<MeshAnimChannel> Channels;   // 0x100
};

void USkeletalMeshInstance::CopyAnimation(INT SrcChannel, INT DestChannel)
{
    if (SrcChannel < 0 || SrcChannel >= Channels.Num() || DestChannel < 0)
        return;
    if (!ValidateAnimChannel(DestChannel))
        return;
    MeshAnimChannel &Src = Channels(SrcChannel);
    MeshAnimChannel &Dest = Channels(DestChannel);
    Dest.AnimSequence = Src.AnimSequence;
    Dest.MeshAnimIndex = Src.MeshAnimIndex;
    Dest.AnimRate = Src.AnimRate;
    Dest.OrigRate = Src.OrigRate;
    Dest.AnimFrame = Src.AnimFrame;
    Dest.CurrentAlpha = Src.CurrentAlpha;
    Dest.AnimLast = Src.AnimLast;
    Dest.bNotifies = Src.bNotifies;
    Dest.bAnimFinished = Src.bAnimFinished;
    Dest.bAnimLoop = Src.bAnimLoop;
    Dest.TweenRate = Src.TweenRate;
    Dest.RateAfterTween = Src.RateAfterTween;
    Dest.bBlending = Src.bBlending;
    Dest.BlendTarget = Src.BlendTarget;
    Dest.BlendTimeLeft = Src.BlendTimeLeft;
}

// Scaffolding for the link, not part of the unit.
void Driver_CopyAnimation(USkeletalMeshInstance *Instance)
{
    Instance->CopyAnimation(5, 10);
    Instance->CopyAnimation(6, 11);
    Instance->CopyAnimation(5, 12);
    Instance->CopyAnimation(8, 13);
    Instance->CopyAnimation(7, 12);
    Instance->CopyAnimation(4, 9);
}
