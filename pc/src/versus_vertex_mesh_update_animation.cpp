// versus_vertex_mesh_update_animation.cpp -- advancing the animation of a vertex mesh instance
#include "versus_vertex_mesh_instance.h"

enum { MAX_ADVANCE_PASSES = 4 };

// Instance status bit: destroy the instance instead of updating it.
enum { STATUS_Destroy = 2 };

// UVertMeshInstance::UpdateAnimation. A pass stops at the next notify, the end of the tween or
// the end of the sequence, and the time that is left goes to the next pass.
UBOOL UVertMeshInstance::UpdateAnimation(FLOAT DeltaSeconds)
{
    SetStatus(1);
    INT Passes = 0;
    while (Owner->IsAnimating(0) && DeltaSeconds > 0.f && ++Passes <= MAX_ADVANCE_PASSES
           && !(GetStatus() & STATUS_Destroy)) {
        FLOAT OldFrame = AnimFrame;
        if (AnimFrame >= 0.f) {
            if (AnimRate >= 0.f)
                AnimFrame += DeltaSeconds * AnimRate;
            else
                AnimFrame += Max(0.3f, -(Owner->Velocity.Size() * AnimRate)) * DeltaSeconds;
            if (bNotifies && Owner->Mesh) {
                void *Anim = GetAnimNamed(AnimSequence);
                if (Anim) {
                    FLOAT NearestDistance = 100000.f;
                    INT Nearest = -1;
                    for (INT i = 0; i < AnimGetNotifyCount(Anim); i++) {
                        FLOAT NotifyTime = AnimGetNotifyTime(Anim, i);
                        if (OldFrame < NotifyTime && AnimFrame >= NotifyTime) {
                            FLOAT Distance = NotifyTime - OldFrame;
                            if (Nearest == -1 || Distance < NearestDistance) {
                                NearestDistance = Distance;
                                Nearest = i;
                            }
                        }
                    }
                    if (Nearest > -1) {
                        DeltaSeconds = (AnimFrame - AnimGetNotifyTime(Anim, Nearest)) * DeltaSeconds
                                       / (AnimFrame - OldFrame);
                        AnimFrame = AnimGetNotifyTime(Anim, Nearest);
                        UAnimNotify *Notify = AnimGetNotifyObject(Anim, Nearest);
                        if (Notify)
                            Notify->Notify(this, Owner);
                        continue;
                    }
                }
            }
            if (AnimFrame < AnimLast)
                break;
            if (bAnimLoop) {
                if (AnimFrame < 1.f) {
                    DeltaSeconds = 0.f;
                } else {
                    DeltaSeconds = (AnimFrame - 1.f) * DeltaSeconds / (AnimFrame - OldFrame);
                    AnimFrame = 0.f;
                }
                if (OldFrame < AnimLast)
                    Owner->AnimEnd(0);
            } else {
                DeltaSeconds = (AnimFrame - AnimLast) * DeltaSeconds / (AnimFrame - OldFrame);
                AnimFrame = AnimLast;
                AnimRate = 0.f;
                Owner->AnimEnd(0);
            }
        } else {
            AnimFrame += DeltaSeconds * TweenRate;
            if (!(AnimFrame >= 0.f))
                break;
            DeltaSeconds = DeltaSeconds * AnimFrame / (AnimFrame - OldFrame);
            AnimFrame = 0.f;
            if (AnimRate == 0.f)
                Owner->AnimEnd(0);
        }
    }
    Owner->ReplicateAnim(0, AnimSequence, AnimRate, AnimFrame, TweenRate, AnimLast, bAnimLoop);
    if (GetStatus() & STATUS_Destroy) {
        delete this;
        return 1;
    }
    SetStatus(0);
    return 1;
}
