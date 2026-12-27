// skeletal_channel_blending.cpp -- the sequence, the rate and the blend alpha of one animation channel
#include "skeletal_mesh.h"
#include "../math/core_math_functions.h"

// Rate is a factor of the rate the sequence was started with.
void USkeletalMeshInstance::SetAnimRate(INT Channel, FLOAT Rate)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        MeshAnimChannel &AnimChannel = Channels(Channel);
        AnimChannel.AnimRate = Rate * AnimChannel.OrigRate;
    }
}

void USkeletalMeshInstance::SetBlendAlpha(INT Channel, FLOAT Alpha)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        MeshAnimChannel &AnimChannel = Channels(Channel);
        AnimChannel.CurrentAlpha = Clamp(Alpha, 0.f, 1.f);
    }
}

// Moves the blend alpha of a channel towards Alpha, by MaxStep at most.
void USkeletalMeshInstance::UpdateBlendAlpha(INT Channel, FLOAT Alpha, FLOAT MaxStep)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        MeshAnimChannel &AnimChannel = Channels(Channel);
        FLOAT Delta = AnimChannel.CurrentAlpha - Alpha;
        if ((Delta >= 0.f ? Delta : -Delta) <= MaxStep)
            AnimChannel.CurrentAlpha = Alpha;
        else if (Alpha > AnimChannel.CurrentAlpha)
            AnimChannel.CurrentAlpha += MaxStep;
        else
            AnimChannel.CurrentAlpha -= MaxStep;
    }
}

// Lets a channel reach the alpha TargetAlpha within Seconds.
void USkeletalMeshInstance::BlendToAlpha(INT Channel, FLOAT TargetAlpha, FLOAT Seconds)
{
    if ((Channel >= 0 && Channel < Channels.Num()) || !(Seconds >= 0.0f)) {
        MeshAnimChannel &AnimChannel = Channels(Channel);
        AnimChannel.BlendTarget = TargetAlpha;
        AnimChannel.BlendTimeLeft = Seconds;
        AnimChannel.bBlending = 1;
    }
}

void USkeletalMeshInstance::SetAnimSequence(INT Channel, FName Sequence)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        MeshAnimChannel &AnimChannel = Channels(Channel);
        AnimChannel.AnimSequence = Sequence;
        void *Anim = GetAnimNamed(Sequence);
        AnimChannel.bNotifies = AnimGetNotifyCount(Anim) != 0;
        if (Anim)
            AnimChannel.OrigRate = AnimGetRate(Anim) / AnimGetFrameCount(Anim);
        else
            AnimChannel.OrigRate = 0.f;
    }
}

// Scaffolding for the link, not part of the units.
void Driver_ChannelBlending(USkeletalMeshInstance *Instance, INT First, INT Second, FName Name,
                            FLOAT Value, FLOAT Other)
{
    Instance->SetAnimRate(First, Value);
    Instance->SetAnimRate(Second, Other);
    Instance->SetBlendAlpha(First, Value);
    Instance->SetBlendAlpha(Second, Other);
    Instance->UpdateBlendAlpha(First, Value, Other);
    Instance->UpdateBlendAlpha(Second, Other, Value);
    Instance->BlendToAlpha(First, Value, Other);
    Instance->BlendToAlpha(Second, Other, Value);
    Instance->SetAnimSequence(First, Name);
    Instance->SetAnimSequence(Second, Name);
}
