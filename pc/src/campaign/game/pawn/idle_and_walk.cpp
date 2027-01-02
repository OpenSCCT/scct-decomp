// idle_and_walk.cpp -- how AEPawn stands and starts to walk

#include "audio_views.h"
#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "../mission/inventory.h"
#include "../objects/weapon.h"
#include "mesh_step_views.h"
#include "out_of_line_views.h"
#include "pawn_helper_views.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../objects/contact_event.h"
#include "../objects/flash_light.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../script/script_params.h"
#include "../player/echelon_player_controller.h"

// AEPawn::BlendIntoWalk (0x2845b0) -- blends from the animations that play into walking. Invented name.
void AEPawn::BlendIntoWalk(USkeletalMeshInstance *Instance, bool bKeepBlend, bool bCrouched)
{
    if (!IsFading()) {
        if (!bKeepBlend) {
            FadeAnim(0, 2, 1.0f, 0.3f, 1);
            FadeAnim(1, 3, 1.0f, 0.3f, 1);
            FadeAnim(4, 5, MovementRatio, 0.3f, 1);
        }
        ResetRelax(0.3f);
        if (bCrouched) {
            PlayAnim(0, AWalkCrouch, 1.0f, 0, 1, bStrafeBack, 1, 0);
            SynchAnim(1, AWaitCrouch, 0, 1, 0, -1.0f, NAME_None, 0, 0, 0, 0);
            Instance->AnimBlendToAlpha(1, 1.0f, 0.2f, 1);
        } else {
            PlayAnim(0, AWalk, 1.0f, 0, 1, 0, 1, 0);
            SynchAnim(1, AWait, 0, 1, 0, -1.0f, NAME_None, 0, 0, 0, 0);
            Instance->AnimBlendToAlpha(1, 1.0f, 0.2f, 1);
        }        Instance->PauseAnim(0, 1);
        Instance->PauseAnim(1, 1);
        Instance->PauseAnim(4, 1);
    } else if (Instance->GetBlendAlpha(2) > 0.05f) {
        Instance->AnimBlendToAlpha(2, 0, 0.05f, 1);
        Instance->AnimBlendToAlpha(3, 0, 0.05f, 1);
        Instance->AnimBlendToAlpha(5, 0, 0.05f, 1);
    }
}

// AEPawn::ResetToIdlePose (0x284760) -- starts the walk, the run and the wait anew and holds them at a frame.
void AEPawn::ResetToIdlePose(FLOAT in_frame, FLOAT in_time, UBOOL bResetBlend)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    FName Walk = AWalk;
    if (bIsCrouched) {
        Walk = AWalkCrouch;
    }
    PlayAnim(0, Walk, 1.0f, in_time, 1, 0, 0, 1);
    SynchAnim(4, bIsCrouched ? AJoggCrouch : AJogg, in_time, 1, 0, 0, NAME_None, bStrafeBack, (bool)bStrafeBack, 0, 1);
    SynchAnim(1, bIsCrouched ? AWaitCrouch : AWait, in_time, 1, 0, 1.0f, NAME_None, bStrafeBack, (bool)bStrafeBack, 0, 1);
    if (bResetBlend) {
        Instance->ApplyBlendParams(1, 0, 0, 0, NAME_None);
    }
    Instance->PauseAnim(0, 1);
    Instance->SetAnimFrame(0, in_frame, 1);
    Instance->PauseAnim(4, 1);
    Instance->SetAnimFrame(4, in_frame, 1);
    Instance->PauseAnim(1, 1);
    Instance->SetAnimFrame(1, in_frame, 1);
    if (bForcedRelaxPose) {
        UpdateRelaxPose(Instance);
    }
}

// AEPawn::StartWalk (0x2848e0) -- starts the walk and holds it at its first frame. Invented name.
void AEPawn::StartWalk(USkeletalMeshInstance *Instance, bool bCrouched)
{
    if (bCrouched) {
        ResetRelax(0.3f);
        PlayAnim(0, AWalkCrouch, 1.0f, 0, 1, bStrafeBack, 1, 0);
    } else {
        PlayAnim(0, AWalk, 1.0f, 0, 1, 0, 1, 0);
        SynchAnim(1, AWait, 0, 1, 0, -1.0f, NAME_None, 0, 0, 0, 0);
    }
    Instance->PauseAnim(0, 1);
    Instance->PauseAnim(1, 1);
}

// AEPawn::PlayWait (0x288870) -- plays the wait, standing or crouched. Named after its native.
void AEPawn::PlayWait(FLOAT TurnSpeed, FLOAT TweenTime, UBOOL bNoBlend)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (bIsNPCPawn) {
        const FName &Current = Instance->GetActiveAnimSequence(0);
        if (bIsCrouched != bWantsToCrouch) {
            FLOAT Alpha = 1.0f;
            if (Instance->GetBlendAlpha(2) > 0.0001f) {
                Alpha = 1.0f - Instance->GetBlendAlpha(2);
            }
            FadeAnim(0, 2, 1.0f, 0.3f, 1);
            Instance->SetBlendAlpha(2, Alpha);
            Instance->SetBlendAlpha(3, 0);
            Instance->SetBlendAlpha(1, 0);
        }
        if (bIsCrouched) {
            PlayAnim(0, AWaitCrouch, 1.0f, TweenTime, 1, 0, Current == AWaitCrouch, 0);
        } else {
            PlayAnim(0, AWait, 1.0f, TweenTime, 1, 0, Current == AWait, 0);
        }
    } else {
        FName Waiting = Instance->GetActiveAnimSequence(1);
        FName Current = Instance->GetActiveAnimSequence(0);    UBOOL bExtraWaiting = eventIsExtraWaiting(0);
        UBOOL bExtraStanding = eventIsExtraWaiting(1);
        UBOOL bExtraCrouched = eventIsExtraWaiting(2);
        StopMoveChannels(Instance);
        LeaveStaticBlend(Instance, 1.0f, 1);
        if (bIsCrouched) {
            if (Waiting != AWait && !bExtraStanding) {
                if ((Waiting != AWaitCrouch || Current != AWalkCrouch) && WeaponStance == 0) {
                    ResetRelax(0.3f);
                    ResetToIdlePose(0, 0.2f, 0);
                }
                if (WeaponStance != 0) {
                    ResetRelax(0.3f);
                    Instance->AnimBlendToAlpha(1, 0, 0.1f, 1);
                    Instance->PauseAnim(0, 1);
                    Instance->AnimBlendToAlpha(9, 0, 0.1f, 1);
                } else {
                    Instance->SetAnimFrame(1, Instance->GetActiveAnimFrame(0), 0);
                    Instance->AnimBlendToAlpha(1, 1.0f, 0.1f, 1);
                }
                if (eCTEMode) {
                    ResetRelax(0.3f);
                }
                if (CanRelax()) {
                    UpdateRelaxPose(Instance);
                } else {
                    bForcedRelaxPose = 0;
                    UpdateWaiting(Waiting, bExtraWaiting);
                }
            } else {
                ResetRelax(0.3f);
                BlendIntoWalk(Instance, bNoBlend != 0, 1);
            }
        } else {
            AEPlayerController *Player = (AEPlayerController *)Controller;
            if (bResetToIdlePose) {
                ResetRelax(0.3f);
                ResetToIdlePose(0, 0.2f, 0);
                bResetToIdlePose = 0;
            }
            if (WeaponStance == 0 && Player && Player->SpecialWaitAnim != NAME_None) {
                ResetRelax(0.3f);
            }
            if (Waiting != AWaitCrouch && !bExtraCrouched) {
                if ((Waiting != AWait || Current != AWalk) && WeaponStance == 0) {
                    ResetRelax(0.3f);
                    ResetToIdlePose(0, 0.2f, 0);
                }
                if (WeaponStance != 0) {
                    ResetRelax(0.3f);
                    Instance->PauseAnim(0, 1);
                    if (Instance->GetBlendAlpha(1) <= 0.999f &&
                        ((USkeletalMeshInstanceSteps *)Instance)->GetBlendTime(1) <= 0.0001f) {
                        Instance->AnimBlendToAlpha(1, 1.0f, 0.1f, 1);
                    }
                } else {
                    Instance->SetAnimFrame(1, Instance->GetActiveAnimFrame(0), 0);
                    if (Instance->GetBlendAlpha(1) <= 0.999f &&
                        ((USkeletalMeshInstanceSteps *)Instance)->GetBlendTime(1) <= 0.0001f) {
                        Instance->AnimBlendToAlpha(1, 1.0f, 0.2f, 1);
                    }
                    if (eCTEMode) {
                        ResetRelax(0.3f);
                    }
                    if (CanRelax()) {
                        UpdateRelaxPose(Instance);
                        return;
                    }
                    bForcedRelaxPose = 0;
                    UpdateWaiting(Waiting, bExtraWaiting);
                }
            } else {
                ResetRelax(0.3f);
                BlendIntoWalk(Instance, bNoBlend != 0, 0);
            }
        }
    }}
