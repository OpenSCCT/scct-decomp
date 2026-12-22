// versus_skeletal_update_animation.cpp -- advancing the channels of a skeletal instance
#include "versus_skeletal_pose_types.h"

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

enum { MAX_ADVANCE_PASSES = 4, MAX_CHANNEL_NOTIFIES = 20 };

// Instance status bit: destroy the instance instead of updating it.
enum { STATUS_Destroy = 2 };

// USkeletalMeshInstance::UpdateAnimation. A pass stops at the next notify, the end of the tween
// or the end of the sequence, and the time that is left goes to the next pass.
UBOOL USkeletalMeshInstance::UpdateAnimation(FLOAT DeltaSeconds)
{
    LastDeltaSeconds = DeltaSeconds;
    UpdateAimAngles();
    if (GetActor()->bAnimByOwner && GetActor()->Owner && GetActor()->Owner->Mesh
        && GetActor()->Owner->Mesh->IsA(&USkeletalMesh::PrivateStaticClass)) {
        if (GetStatus() & STATUS_Destroy)
            delete this;
        return 1;
    }
    SetStatus(1);
    bRootDirty = 1;
    if (!(GetStatus() & STATUS_Destroy)) {
        for (INT i = 0; i < Channels.Num(); i++) {
            INT Passes = 0;
            FLOAT TimeLeft = DeltaSeconds;
            MeshAnimChannel &Chan = Channels(i);
            if (Chan.bBlending && Chan.MeshAnimIndex > -1 && DeltaSeconds > 0.f) {
                FLOAT Step = (Chan.BlendTarget - Chan.CurrentAlpha)
                             * Min(1.f, DeltaSeconds / Chan.BlendTimeLeft);
                Chan.CurrentAlpha += Step;
                Chan.BlendTimeLeft = Max(Chan.BlendTimeLeft - DeltaSeconds, 0.f);
                if (Chan.BlendTimeLeft == 0.f) {
                    Chan.bBlending = 0;
                    if (Chan.BlendTarget == 0.f)
                        Chan.AnimRate = 0.f;
                }
            }
            BYTE bNotified[MAX_CHANNEL_NOTIFIES];
            memset(bNotified, 0, sizeof(bNotified));
            while (Chan.MeshAnimIndex > -1 && GetActor()->IsAnimating(i) && TimeLeft > 0.f
                   && ++Passes <= MAX_ADVANCE_PASSES) {
                FLOAT OldFrame = Chan.AnimFrame;
                if (Chan.AnimFrame >= 0.f) {
                    if (Chan.AnimFrame == 0.f)
                        Chan.AnimFrame = 0.0001f;
                    else if (Chan.AnimRate >= 0.f)
                        Chan.AnimFrame += TimeLeft * Chan.AnimRate;
                    else
                        Chan.AnimFrame += Max(0.3f, -(GetActor()->Velocity.Size() * Chan.AnimRate))
                                          * TimeLeft;
                    if (Chan.bNotifies && GetActor()->Mesh && !Chan.bNotifyDisabled) {
                        void *Anim = GetAnimNamed(Chan.AnimSequence);
                        if (Anim) {
                            FLOAT NearestDistance = 100000.f;
                            INT Nearest = -1;
                            for (INT j = 0; j < AnimGetNotifyCount(Anim); j++) {
                                FLOAT NotifyTime = AnimGetNotifyTime(Anim, j);
                                if (Chan.bAnimBackwards
                                    ? OldFrame + 1.e-6f <= Chan.LastFrame - NotifyTime
                                          && Chan.LastFrame - NotifyTime <= Chan.AnimFrame
                                    : OldFrame <= NotifyTime && Chan.AnimFrame >= NotifyTime) {
                                    FLOAT Distance = NotifyTime - OldFrame;
                                    if (!bNotified[j]
                                        && (Nearest == -1 || Distance < NearestDistance)) {
                                        NearestDistance = Distance;
                                        Nearest = j;
                                    }
                                }
                            }
                            if (Nearest > -1) {
                                if (Chan.bAnimBackwards) {
                                    TimeLeft = (Chan.AnimFrame - Chan.LastFrame
                                                + AnimGetNotifyTime(Anim, Nearest))
                                               * TimeLeft / (Chan.AnimFrame - OldFrame);
                                    Chan.AnimFrame = Chan.LastFrame
                                                     - AnimGetNotifyTime(Anim, Nearest);
                                } else {
                                    TimeLeft = (Chan.AnimFrame - AnimGetNotifyTime(Anim, Nearest))
                                               * TimeLeft / (Chan.AnimFrame - OldFrame);
                                    Chan.AnimFrame = AnimGetNotifyTime(Anim, Nearest);
                                }
                                UAnimNotify *Notify = AnimGetNotifyObject(Anim, Nearest);
                                if (Notify) {
                                    ScriptNotifyChannel = i;
                                    bNotified[Nearest] = 1;
                                    Notify->Notify(this, GetActor());
                                }
                                continue;
                            }
                        }
                    }
                    if (Chan.AnimFrame < Chan.LastFrame)
                        break;
                    if (GetActor()->Physics == PHYS_RootMotion && OldFrame < Chan.LastFrame) {
                        Chan.AnimFrame = Chan.LastFrame;
                        TimeLeft = 0.f;
                    } else if (Chan.bAnimLoop) {
                        if (Chan.AnimFrame < 1.f) {
                            TimeLeft = 0.f;
                        } else {
                            TimeLeft = (Chan.AnimFrame - 1.f) * TimeLeft
                                       / (Chan.AnimFrame - OldFrame);
                            Chan.AnimFrame = 0.f;
                        }
                        if (OldFrame < Chan.LastFrame) {
                            NotifyChannel = i;
                            if (!Chan.bNotifyDisabled)
                                GetActor()->AnimEnd(NotifyChannel);
                        }
                    } else {
                        TimeLeft = (Chan.AnimFrame - Chan.LastFrame) * TimeLeft
                                   / (Chan.AnimFrame - OldFrame);
                        Chan.AnimFrame = Chan.LastFrame;
                        NotifyChannel = i;
                        if (Chan.bQueued) {
                            void *QueuedAnim = GetAnimNamed(Chan.QueuedSequence);
                            if (!QueuedAnim) {
                                if (Chan.QueuedTween <= 0.f)
                                    ApplyBlendParams(i, 0.f, 0.f, 0.f, NAME_None, 0);
                                else
                                    BlendToAlpha(i, 0.f, Chan.QueuedTween);
                            } else {
                                PlayAnim(i, Chan.QueuedSequence, Chan.QueuedRate, Chan.QueuedTween,
                                         Chan.bQueuedLoop, Chan.bQueuedNotify, 0, 0);
                                Chan.bQueued = 0;
                            }
                        }
                        if (!Chan.bNotifyDisabled && Chan.AnimRate > 0.f) {
                            Chan.AnimRate = 0.f;
                            GetActor()->AnimEnd(NotifyChannel);
                        } else {
                            Chan.AnimRate = 0.f;
                        }
                    }
                } else {
                    Chan.AnimFrame += TimeLeft * Chan.TweenRate;
                    if (!(Chan.AnimFrame >= 0.f))
                        break;
                    TimeLeft = TimeLeft * Chan.AnimFrame / (Chan.AnimFrame - OldFrame);
                    Chan.AnimFrame = 0.f;
                    if (Chan.AnimRate == 0.f) {
                        NotifyChannel = i;
                        if (!Chan.bNotifyDisabled)
                            GetActor()->AnimEnd(NotifyChannel);
                    }
                }
            }
            if (i == 0)
                GetActor()->ReplicateAnim(0, Chan.AnimSequence, Chan.AnimRate / Chan.OrigRate,
                                          Chan.AnimFrame, Chan.TweenRate, Chan.LastFrame,
                                          Chan.bAnimLoop);
        }
    }
    if (GetStatus() & STATUS_Destroy) {
        delete this;
        return 1;
    }
    SetStatus(0);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_UpdateAnimation(USkeletalMeshInstance *Instance, FLOAT First, FLOAT Second)
{
    Instance->USkeletalMeshInstance::UpdateAnimation(First);
    Instance->USkeletalMeshInstance::UpdateAnimation(Second);
}
