// skeletal_channels.cpp -- the animation channels of a skeletal mesh instance
#include "skeletal_mesh.h"
#include "../core/array_shrink.h"
#include "../core/array_add.h"
#include "../core/array_add_zeroed.h"
#include "../core/array_empty_all.h"
#include "../math/core_math_functions.h"
#include "../math/min_max.h"

#define MAX_CHANNELS 256

template <class T> void TArray<T>::Shrink() { FArray::Shrink(sizeof(T)); }

UBOOL USkeletalMeshInstance::ValidateAnimChannel(INT Channel)
{
    if (Channel > MAX_CHANNELS || Channel < 0)
        return 0;
    if (Channels.Num() <= Channel) {
        do {
            Channels.AddZeroed();
        } while (Channels.Num() <= Channel);
        Channels.Shrink();
    }
    return 1;
}

UBOOL USkeletalMeshInstance::IsAnimating(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0 && Channels(Channel).AnimSequence != NAME_None) {
        if (Channels(Channel).AnimFrame >= 0.f ? Channels(Channel).AnimRate != 0.f
                                               : Channels(Channel).TweenRate != 0.f)
            return 1;
    }
    return 0;
}

// Stops every channel. bClearAll also drops the bone controllers and all channels but the first.
UBOOL USkeletalMeshInstance::StopAnimating(UBOOL bClearAll)
{
    for (INT i = 0; i < Channels.Num(); i++) {
        Channels(i).AnimRate = 0.0f;
        Channels(i).TweenRate = 0.0f;
    }
    if (bClearAll) {
        BoneAdjustments.Empty();
        BoneDirections.Empty();
        for (INT i = 1; i < Channels.Num(); i++) {
            Channels(i).CurrentAlpha = 0.0f;
            Channels(i).AnimSequence = NAME_None;
        }
    }
    return 1;
}

// Time is the number of a frame of the sequence.
UBOOL USkeletalMeshInstance::FreezeAnimAt(FLOAT Time, INT Channel)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        void *Sequence = GetAnimNamed(Channels(Channel).AnimSequence);
        FLOAT FrameCount = AnimGetFrameCount(Sequence);
        if (FrameCount > 0.0001f)
            Time /= FrameCount;
        Channels(Channel).AnimFrame = Max(Min(Time, 1.f), 0.f);
        Channels(Channel).AnimRate = 0.f;
        Channels(Channel).TweenRate = 0.f;
        return 1;
    }
    return 0;
}

// A channel tweens while its frame is below zero.
UBOOL USkeletalMeshInstance::IsAnimTweening(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0 && Channels(Channel).AnimFrame < 0.0
        && IsAnimating(Channel))
        return 1;
    return 0;
}

UBOOL USkeletalMeshInstance::IsAnimLooping(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0)
        return Channels(Channel).bAnimLoop;
    return 0;
}

UBOOL USkeletalMeshInstance::IsAnimBackwards(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0)
        return Channels(Channel).bAnimBackwards;
    return 0;
}

UBOOL USkeletalMeshInstance::IsAnimPastLastFrame(INT Channel)
{
    return Channels.Num() > Channel && Channel >= 0
        && Channels(Channel).AnimFrame >= Channels(Channel).AnimLast;
}

UBOOL USkeletalMeshInstance::AnimStopLooping(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0) {
        Channels(Channel).bAnimLoop = 0;
        Channels(Channel).bAnimFinished = 0;
        return 1;
    }
    return 0;
}

FName USkeletalMeshInstance::GetActiveAnimSequence(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0)
        return Channels(Channel).AnimSequence;
    return NAME_None;
}

FLOAT USkeletalMeshInstance::GetActiveAnimRate(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0)
        return Channels(Channel).AnimRate;
    return 0.f;
}

FLOAT USkeletalMeshInstance::GetActiveAnimFrame(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0)
        return Channels(Channel).AnimFrame;
    return 0.f;
}

// The channel plays Sequence when its present sequence has ended.
void USkeletalMeshInstance::PlayAnimAfter(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
                                          UBOOL bLoop, UBOOL bBackwards)
{
    if (Channel >= 0 && ValidateAnimChannel(Channel) && GetActor()) {
        MeshAnimChannel &AnimChannel = Channels(Channel);
        AnimChannel.QueuedSequence = Sequence;
        AnimChannel.QueuedRate = Rate;
        AnimChannel.QueuedTween = TweenTime;
        AnimChannel.bQueuedLoop = bLoop;
        AnimChannel.bQueuedBackwards = bBackwards;
        AnimChannel.bQueued = 1;
    }
}

// Blends a channel over the ones before it, from the bone BoneName on. The first channel does not
// blend.
UBOOL USkeletalMeshInstance::ApplyBlendParams(INT Channel, FLOAT Alpha, FLOAT InTime, FLOAT OutTime,
                                              FName BoneName, UBOOL bGlobalPose)
{
    if (!ValidateAnimChannel(Channel))
        return 0;
    if (!Channel)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex < 0)
        BoneIndex = 0;
    MeshAnimChannel &AnimChannel = Channels(Channel);
    AnimChannel.CurrentAlpha = Alpha;
    AnimChannel.CurrentInTime = InTime <= 1.f ? InTime : 1.f;
    AnimChannel.CurrentOutTime = OutTime <= 1.f ? OutTime : 1.f;
    AnimChannel.StartBoneIndex = BoneIndex;
    AnimChannel.bBlending = 0;
    AnimChannel.bGlobalPose = bGlobalPose != 0;
    return 1;
}

UBOOL USkeletalMeshInstance::EnableChannelNotify(INT Channel, UBOOL bEnable)
{
    if (!ValidateAnimChannel(Channel))
        return 0;
    Channels(Channel).bNotifyDisabled = !bEnable;
    return 1;
}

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

// Without UnitFlag the frame is a part of the whole sequence, else the number of a frame.
void USkeletalMeshInstance::SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        MeshAnimChannel &AnimChannel = Channels(Channel);
        if (UnitFlag == 0) {
            AnimChannel.AnimFrame = Frame;
            return;
        }
        FLOAT FrameCount = AnimGetFrameCount(GetAnimNamed(AnimChannel.AnimSequence));
        AnimChannel.AnimFrame = FrameCount >= 1.f ? Frame / (FrameCount - 1.f) : Frame;
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_SkeletalChannels(USkeletalMeshInstance *Instance, INT First, INT Second, FName Name,
                             FLOAT Value, FLOAT Other)
{
    Escape(&GMalloc);
    Instance->StopAnimating(First);
    Instance->StopAnimating(Second);
    Escape((void *)Instance->ApplyBlendParams(First, Value, Other, Value, Name, Second));
    Escape((void *)Instance->ApplyBlendParams(Second, Other, Value, Other, Name, First));
    Instance->USkeletalMeshInstance::PlayAnimAfter(First, Name, Value, Other, First, Second);
    Instance->USkeletalMeshInstance::PlayAnimAfter(Second, Name, Other, Value, Second, First);
    Instance->EnableChannelNotify(First, Second);
    Instance->EnableChannelNotify(Second, First);
    Instance->CopyAnimation(5, 10);
    Instance->CopyAnimation(8, 13);
    Instance->CopyAnimation(6, 11);
}
