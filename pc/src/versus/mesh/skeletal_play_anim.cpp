// skeletal_play_anim.cpp -- starting an animation on one channel of a skeletal instance

#include "skeletal_pose_types.h"

// Position of an animation's linkup in the instance, or -1.
INT FindAnimLinkup(TArray<MeshAnimLinkup> &Linkups, UMeshAnimation *Anim); // 0xb6300

// How long a tween lasts, in seconds, when the caller leaves it to the instance.
#define DEFAULT_TWEEN_TIME 0.025f
#define FASTEST_TWEEN_RATE 10.f

// USkeletalMeshInstance::PlayAnim. A tween time of -1 continues at the rate of the animation
// that was playing.
UBOOL USkeletalMeshInstance::PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
                                      UBOOL bLoop, UBOOL bBackwards, UBOOL bKeepFrame, INT Mirror)
{
    if (Channel < 0 || !ValidateAnimChannel(Channel))
        return 0;
    void *Anim = GetAnimNamed(Sequence);
    if (!Anim || !GetActor())
        return 0;
    MeshAnimChannel &Chan = Channels(Channel);
    UMeshAnimation *SequenceAnim = FindAnimForSequence(Sequence);
    if (!SequenceAnim)
        return 0;
    Chan.MeshAnimIndex = FindAnimLinkup(AnimLinkups, SequenceAnim);
    Chan.bMirror = Mirror == 1;

    // Run the script notifies that the interrupted animation has not reached yet.
    if (!Chan.bAnimLoop && Chan.AnimSequence != Sequence && Chan.bNotifies
        && !Chan.bNotifyDisabled && IsAnimating(Channel)) {
        void *OldAnim = GetAnimNamed(Chan.AnimSequence);
        if (OldAnim) {
            FLOAT StartFrame = Chan.AnimFrame;
            for (INT i = 0; i < AnimGetNotifyCount(OldAnim); i++) {
                if (Chan.bAnimBackwards ? Chan.AnimFrame < StartFrame
                                        : Chan.AnimFrame > StartFrame) {
                    UAnimNotify *Notify = AnimGetNotifyObject(OldAnim, i);
                    if (Notify && Notify->IsA(&UAnimNotify_Script::PrivateStaticClass)) {
                        ScriptNotifyChannel = Channel;
                        Chan.AnimFrame = AnimGetNotifyTime(OldAnim, i);
                        Notify->Notify(this, GetActor());
                    }
                }
            }
        }
    }

    if (!bLoop && Rate > 0.f) {
        if (Chan.AnimSequence == NAME_None)
            TweenTime = 0.f;
        FLOAT FrameCount = AnimGetFrameCount(Anim);
        if (FrameCount <= 0.f)
            return 0;
        Chan.AnimSequence = Sequence;
        FLOAT FrameTime = 1.f / FrameCount;
        Chan.OrigRate = AnimGetRate(Anim) * FrameTime;
        Chan.AnimRate = Chan.OrigRate * Rate;
        Chan.AnimLast = 1.f - FrameTime;
        Chan.bNotifies = AnimGetNotifyCount(Anim) != 0;
        UBOOL bTurned = Chan.bAnimBackwards != bBackwards;
        Chan.bAnimBackwards = bBackwards;
        Chan.bAnimFinished = 0;
        Chan.bAnimLoop = 0;
        if (Chan.AnimLast == 0.f) {
            Chan.bNotifies = 0;
            Chan.RateAfterTween = 0.f;
            if (TweenTime > 0.f)
                Chan.TweenRate = 1.f / TweenTime;
            else
                Chan.TweenRate = FASTEST_TWEEN_RATE;
            Chan.AnimFrame = -1.f * FrameTime;
            Chan.AnimRate = 0.f;
        } else if (TweenTime > 0.f) {
            Chan.TweenRate = 1.f / (FrameCount * TweenTime);
            if (!bKeepFrame)
                Chan.AnimFrame = -1.f * FrameTime;
            else if (bTurned)
                Chan.AnimFrame = Chan.AnimLast - Chan.AnimFrame;
        } else if (TweenTime == -1.f) {
            if (!bKeepFrame)
                Chan.AnimFrame = -1.f * FrameTime;
            else if (bTurned)
                Chan.AnimFrame = Chan.AnimLast - Chan.AnimFrame;
            if (Chan.RateAfterTween > 0.f)
                Chan.TweenRate = Chan.RateAfterTween;
            else if (Chan.RateAfterTween < 0.f)
                Chan.TweenRate = Max(Chan.AnimRate * 0.5f,
                                     GetActor()->Velocity.Size() * Chan.RateAfterTween * -1.f);
            else
                Chan.TweenRate = 1.f / (FrameCount * DEFAULT_TWEEN_TIME);
        } else {
            Chan.TweenRate = 0.f;
            if (!bKeepFrame)
                Chan.AnimFrame = 0.f;
            else if (bTurned)
                Chan.AnimFrame = Chan.AnimLast - Chan.AnimFrame;
        }
        Chan.RateAfterTween = Chan.AnimRate;
        return 1;
    } else if (bLoop) {
        FLOAT FrameCount = AnimGetFrameCount(Anim);
        if (FrameCount <= 0.f)
            return 0;
        FLOAT FrameRate = AnimGetRate(Anim);
        if (Chan.AnimSequence == Sequence && Chan.bAnimLoop && GetActor()->IsAnimating(Channel)) {
            Chan.OrigRate = FrameRate / FrameCount;
            Chan.bAnimFinished = 0;
            Chan.bAnimBackwards = bBackwards;
            Chan.AnimRate = Chan.OrigRate * Rate;
            Chan.RateAfterTween = Chan.AnimRate;
            return 1;
        }
        Chan.AnimSequence = Sequence;
        FLOAT FrameTime = 1.f / FrameCount;
        Chan.OrigRate = FrameRate * FrameTime;
        Chan.AnimRate = Chan.OrigRate * Rate;
        Chan.AnimLast = 1.f - FrameTime;
        Chan.bNotifies = AnimGetNotifyCount(Anim) != 0;
        Chan.bAnimFinished = 0;
        Chan.bAnimLoop = 1;
        Chan.bAnimBackwards = bBackwards;
        if (Chan.AnimLast == 0.f) {
            Chan.bNotifies = 0;
            Chan.RateAfterTween = 0.f;
            if (TweenTime > 0.f)
                Chan.TweenRate = 1.f / TweenTime;
            else
                Chan.TweenRate = FASTEST_TWEEN_RATE;
            Chan.AnimFrame = -1.f * FrameTime;
            Chan.AnimRate = 0.f;
        } else if (TweenTime > 0.f) {
            Chan.TweenRate = 1.f / (FrameCount * TweenTime);
            if (!bKeepFrame)
                Chan.AnimFrame = -1.f * FrameTime;
        } else if (TweenTime == -1.f) {
            if (!bKeepFrame)
                Chan.AnimFrame = -1.f * FrameTime;
            if (Chan.RateAfterTween > 0.f)
                Chan.TweenRate = Chan.RateAfterTween;
            else if (Chan.RateAfterTween < 0.f)
                Chan.TweenRate = Max(Chan.AnimRate * 0.5f,
                                     GetActor()->Velocity.Size() * Chan.RateAfterTween * -1.f);
            else
                Chan.TweenRate = 1.f / (FrameCount * DEFAULT_TWEEN_TIME);
        } else {
            Chan.TweenRate = 0.f;
            if (!bKeepFrame)
                Chan.AnimFrame = 0.0001f;
        }
        Chan.RateAfterTween = Chan.AnimRate;
        return 1;
    } else if (Rate == 0.f) {
        FLOAT FrameCount = AnimGetFrameCount(Anim);
        FLOAT FrameRate = AnimGetRate(Anim);
        if (FrameCount <= 0.f)
            return 0;
        Chan.AnimSequence = Sequence;
        FLOAT FrameTime = 1.f / FrameCount;
        Chan.AnimLast = 0.f;
        Chan.bNotifies = 0;
        Chan.bAnimFinished = 0;
        Chan.bAnimLoop = 0;
        Chan.AnimRate = 0.f;
        Chan.RateAfterTween = 0.f;
        Chan.OrigRate = FrameRate * FrameTime;
        if (TweenTime > 0.f) {
            Chan.TweenRate = 1.f / (FrameCount * TweenTime);
            Chan.AnimFrame = -1.f * FrameTime;
        } else {
            Chan.TweenRate = 0.f;
            Chan.AnimFrame = 0.f;
        }
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_PlayAnim(USkeletalMeshInstance *Instance, FName First, FName Second)
{
    Instance->USkeletalMeshInstance::PlayAnim(0, First, 1.f, 0.f, 1, 0, 1, 0);
    Instance->USkeletalMeshInstance::PlayAnim(1, Second, 0.f, 1.f, 0, 1, 0, 1);
}

// Never a unit of its own. The bodies follow the recorded units in
// game/replication/light_replication.cpp and mesh/skeletal_channels_more_2.cpp.

// The link reads the functions below as context. Other sources record them.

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
