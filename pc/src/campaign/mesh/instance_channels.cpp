// instance_channels.cpp -- the animation channels of a USkeletalMeshInstance
#include "skeletal_mesh.h"
#include "../math/app_math.h"

// USkeletalMeshInstance::SetStartFrame: sets where a channel begins. The name is invented.
void USkeletalMeshInstance::SetStartFrame(INT Channel, FLOAT Frame)
{
    if (Channels.Num() > Channel && Channel >= 0)
        Channels(Channel).StartFrame = Frame;
}

// USkeletalMeshInstance::CopyChannel: lets one channel do what another does. The name is invented.
void USkeletalMeshInstance::CopyChannel(INT From, INT To)
{
    if (From >= 0 && From < Channels.Num() && To >= 0 && ValidateAnimChannel(To)) {
        Channels(To) = Channels(From);
        if (!From)
            Channels(To).BlendAlpha = 1.f;
    }
}

// USkeletalMeshInstance::SetStartBone: sets the first bone that a channel moves. The name is invented.
UBOOL USkeletalMeshInstance::SetStartBone(INT Channel, FName BoneName)
{
    if (!ValidateAnimChannel(Channel))
        return 0;
    if (!Channel)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex < 0)
        BoneIndex = 0;
    Channels(Channel).StartBone = BoneIndex;
    return 1;
}

// USkeletalMeshInstance::ApplyBlendParams: how a channel is blended over the others. The name is that of the Versus function.
UBOOL USkeletalMeshInstance::ApplyBlendParams(INT Channel, FLOAT Alpha, FLOAT InTime, FLOAT OutTime, FName BoneName)
{
    if (!ValidateAnimChannel(Channel))
        return 0;
    if (!Channel)
        return 0;
    INT BoneIndex = MatchRefBone(BoneName);
    if (BoneIndex < 0)
        BoneIndex = 0;
    FAnimChannel &Chan = Channels(Channel);
    Chan.BlendAlpha = Alpha;
    Chan.BlendInTime = Min(InTime, 1.f);
    Chan.BlendOutTime = Min(OutTime, 1.f);
    Chan.bBlending = 0;
    Chan.StartBone = BoneIndex;
    return 1;
}

// USkeletalMeshInstance::GetChannelAnimSet: the set of animations that a channel plays from. The name is invented.
UMeshAnimation *USkeletalMeshInstance::GetChannelAnimSet(INT Channel)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        INT Index = Channels(Channel).AnimSet;
        if (Index > INDEX_NONE && AnimSets.Num() > Index && AnimSets(Index))
            return AnimSets(Index);
        else
            return ((USkeletalMesh *)GetMesh())->Animation;
    }
    return ((USkeletalMesh *)GetMesh())->Animation;
}

// USkeletalMeshInstance::GetAnimIndexed: one animation of the set of the first channel. The name is invented.
void *USkeletalMeshInstance::GetAnimIndexed(INT Index)
{
    if (GetChannelAnimSet(0) && GetChannelAnimSet(0)->Sequences.Num() > Index)
        return &GetChannelAnimSet(0)->Sequences(Index);
    return 0;
}

// USkeletalMeshInstance::GetBreathingFlags: flags of the animations that show. The name is invented after the native that
// calls it, AEAIPawn::execCheckForBreathing.
DWORD USkeletalMeshInstance::GetBreathingFlags()
{
    DWORD Result = 0;
    for (INT i = Channels.Num() - 1; i >= 0; i--) {
        FAnimChannel &Channel = Channels(i);
        FLOAT Alpha = i == 0 ? 1.f : Channel.BlendAlpha;
        if (Alpha > 0.001f) {
            DWORD Flags = GetAnimFlags(GetChannelAnim(i));
            if (Flags & 0x200)
                Result |= 0x200;
            if (Flags & 0x400)
                Result |= 0x400;
            if (Alpha > 0.999f && Channel.BlendMode != 2)
                break;
        }
    }
    return Result;
}

// USkeletalMeshInstance::GetFlags2000: whether an animation that shows has the flag 0x2000. The name is invented.
DWORD USkeletalMeshInstance::GetFlags2000()
{
    DWORD Result = 0;
    for (INT i = Channels.Num() - 1; i >= 0; i--) {
        FAnimChannel &Channel = Channels(i);
        FLOAT Alpha = i == 0 ? 1.f : Channel.BlendAlpha;
        if (Alpha > 0.001f) {
            DWORD Flags = GetAnimFlags(GetChannelAnim(i));
            if (Flags & 0x2000)
                Result |= 0x2000;
            if (Alpha > 0.999f && Channel.BlendMode != 2)
                break;
        }
    }
    return Result;
}

// USkeletalMeshInstance::GetFlags4000: whether an animation that shows has the flag 0x4000, which switches the feet's inverse
// kinematics off. The name is invented.
DWORD USkeletalMeshInstance::GetFlags4000()
{
    DWORD Result = 0;
    for (INT i = Channels.Num() - 1; i >= 0; i--) {
        FAnimChannel &Channel = Channels(i);
        FLOAT Alpha = i == 0 ? 1.f : Channel.BlendAlpha;
        if (Alpha > 0.001f) {
            DWORD Flags = GetAnimFlags(GetChannelAnim(i));
            if (Flags & 0x4000)
                Result |= 0x4000;
            if (Alpha > 0.999f && Channel.BlendMode != 2)
                break;
        }
    }
    return Result;
}

// USkeletalMeshInstance::GetMovementField34: a value of the movement that a channel plays. The name is invented.
INT USkeletalMeshInstance::GetMovementField34(INT Channel)
{
    if (Channels.Num() && AnimSets.Num() && Channel < Channels.Num()) {
        FAnimChannel &Chan = Channels(Channel);
        FMotionChunk *Movement = AnimSets(Chan.AnimSet)->GetMovement(Chan.AnimSequence);
        if (Movement)
            return Movement->OtherTracks.Num();
    }
    return 0;
}

// USkeletalMeshInstance::EnableChannelNotify: whether the animation of a channel sends its notifies. The name comes from the
// native that calls it.
UBOOL USkeletalMeshInstance::EnableChannelNotify(INT Channel, UBOOL bEnable)
{
    if (!ValidateAnimChannel(Channel))
        return 0;
    Channels(Channel).bNotifyDisabled = !bEnable;
    return 1;
}

// USkeletalMeshInstance::AnimBlendToAlpha: blends a channel to TargetAlpha over some time. The name comes from the native that calls it.
void USkeletalMeshInstance::AnimBlendToAlpha(INT Channel, FLOAT TargetAlpha, FLOAT Time, UBOOL bForce)
{
    if ((Channel < 0 || Channel >= Channels.Num()) && Time >= 0.f)
        return;
    FAnimChannel &C = Channels(Channel);
    if (bForce) {
        C.BlendTarget = TargetAlpha;
        C.BlendTime = Time;
        C.bBlending = 1;
    } else if (!C.bBlending) {
        C.BlendTarget = TargetAlpha;
        C.BlendTime = Time;
        C.bBlending = 1;
    }
}

// USkeletalMeshInstance::SwitchAnim: lets a channel go on with another animation at NewFrame. The result is the first notify of
// the animation between the old frame and the new one, or INDEX_NONE.
INT USkeletalMeshInstance::SwitchAnim(FName Sequence, FLOAT NewFrame, INT Channel, UBOOL bLoop)
{
    if (ValidateAnimChannel(Channel) && Channels.Num() > Channel && Channel >= 0) {
        UMeshAnimation *AnimSet = FindAnimSet(Sequence);
        if (AnimSet) {
            FLOAT OldFrame = Channels(Channel).AnimFrame;
            Channels(Channel).AnimSet = AnimSets.FindItemIndex(AnimSet);
            Channels(Channel).AnimFrame = NewFrame;
            Channels(Channel).AnimSequence = Sequence;
            Channels(Channel).bLooping = bLoop;
            void *Anim = FindAnim(Sequence);
            if (Anim) {
                Channels(Channel).AnimLast = 1.f - 1.f / GetAnimFrames(Anim);
                INT Best = INDEX_NONE;
                FLOAT BestDistance = 100000.f;
                for (INT i = 0; i < GetAnimNotifyCount(Anim); i++) {
                    FLOAT Time = GetAnimNotifyTime(Anim, i);
                    if (OldFrame < Time && NewFrame >= Time) {
                        FLOAT Distance = Time - OldFrame;
                        if (Best == INDEX_NONE || Distance < BestDistance) {
                            BestDistance = Distance;
                            Best = i;
                        }
                    }
                }
                if (Best != INDEX_NONE)
                    return Best;
            }
            return INDEX_NONE;
        }
        return INDEX_NONE;
    }
    return INDEX_NONE;
}

// USkeletalMeshInstance::GetTrackTime: the time in a track for the frame of a channel. The name is invented.
FLOAT USkeletalMeshInstance::GetTrackTime(UBOOL bBackward, UBOOL bLooping, FLOAT Frame, FLOAT LastFrame, FLOAT TrackTime)
{
    if (!bBackward)
        return Clamp(Frame, 0.f, 1.f) * TrackTime;
    else if (bLooping)
        return (1.0 - Clamp(Frame, 0.f, 1.f)) * TrackTime;
    else
        return (LastFrame - Clamp(Frame, 0.f, 1.f)) * TrackTime;
}
