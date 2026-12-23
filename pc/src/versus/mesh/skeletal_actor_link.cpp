// skeletal_actor_link.cpp -- the actor side of animation playback, as link context
//
// Never a unit of its own. The bodies follow the recorded units in
// game/replication/light_replication.cpp and mesh/skeletal_channels_more_2.cpp.
#include "skeletal_pose_types.h"

inline FLOAT Clamp(FLOAT Value, FLOAT Low, FLOAT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

__declspec(noinline) void AActor::ReplicateAnim(INT Channel, FName Sequence, FLOAT Rate,
                                                FLOAT Frame, FLOAT TweenRate, FLOAT Last,
                                                UBOOL bLooping)
{
    if (bReplicateAnimations && Channel == 0) {
        FLOAT NewRate = Last == 0.f ? 124.f : (Clamp(Rate, -4.f, 4.f) + 4.f) * 31.f;
        if (SimAnim.AnimSequence != Sequence || (FLOAT)SimAnim.AnimRate != NewRate
            || SimAnim.bAnimLoop != bLooping)
            bNetDirty = 1;
        SimAnim.AnimSequence = Sequence;
        SimAnim.bAnimLoop = (SimAnim.bAnimLoop & ~1) | bLooping;
        SimAnim.AnimRate = (BYTE)NewRate;
        SimAnim.AnimFrame = (BYTE)((Clamp(Frame, -1.f, 1.f) + 1.f) * 127.f);
        SimAnim.TweenRate = (BYTE)(Clamp(TweenRate, 0.f, 63.f) * 4.f);
    }
}

// Sets where a channel's blend is going and how long it takes.
__declspec(noinline) void USkeletalMeshInstance::BlendToAlpha(INT Channel, FLOAT Target,
                                                              FLOAT Seconds)
{
    if ((Channel >= 0 && Channel < Channels.Num()) || !(Seconds >= 0.f)) {
        MeshAnimChannel &Chan = Channels(Channel);
        Chan.BlendTarget = Target;
        Chan.BlendTimeLeft = Seconds;
        Chan.bBlending = 1;
    }
}
