// move_channels.cpp -- how AEPawn ends a move in the channels of its skeleton

#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "ai_pawn.h"
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../../engine/editor_globals.h"
#include "../../engine/game_info_class.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../level/primitive.h"
#include "../../materials/material.h"
#include "../../math/app_math.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../script/script_params.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/sound.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../objects/flash_light.h"
#include "../objects/gameplay_object.h"
#include "../objects/weapon.h"
#include "../player/echelon_player_controller.h"
#include "../ai/ai_manager.h"
#include "../ai/goal.h"
#include "../ai/pattern.h"
#include "mesh_step_views.h"

// AEPawn::StopMoveChannels (0x27bda0) -- blends the channels of a move away and holds them. The name is invented.
void AEPawn::StopMoveChannels(USkeletalMeshInstance *Instance)
{
    Instance->AnimBlendToAlpha(2, 0.0f, 0.1f, 0);
    Instance->AnimBlendToAlpha(3, 0.0f, 0.1f, 0);
    Instance->AnimBlendToAlpha(4, 0.0f, 0.1f, 1);
    Instance->AnimBlendToAlpha(5, 0.0f, 0.1f, 1);
    Instance->PauseAnim(0, 1);
    Instance->PauseAnim(1, 1);
    Instance->PauseAnim(2, 1);
    Instance->PauseAnim(3, 1);
    Instance->PauseAnim(4, 1);
    Instance->PauseAnim(5, 1);
    Instance->PauseAnim(9, 1);
}

// AEPawn::LeaveStaticBlend (0x27be40) -- goes from the blend of a move back to waiting after the mode of the target
// changed. The name is invented.
void AEPawn::LeaveStaticBlend(USkeletalMeshInstance *Instance, FLOAT TweenTime, bool bRestart)
{
    if (bCTEModeSwitch && !IsFading()) {
        bCTEModeSwitch = 0;
        FadeAnim(0, 2, 1.0f, TweenTime, 1);
        FadeAnim(1, 3, 1.0f, TweenTime, 1);
        if (bRestart) {
            FadeAnim(4, 5, MovementRatio, TweenTime, 0);
            Instance->SetBlendAlpha(4, 0.0f);
            Instance->SetBlendAlpha(5, 0.0f);
        } else {
            FadeAnim(4, 5, MovementRatio, TweenTime, 0);
        }
        Instance->AnimBlendToAlpha(9, 0.0f, 0.1f, 1);
        if (bRestart)
            {
            if (bIsCrouched)
                PlayAnim(0, AWalkCrouch, 0.0f, 0.0f, 1, bStrafeBack, 1, 0);
            else
                PlayAnim(0, AWalk, 0.0f, 0.0f, 1, bStrafeBack, 1, 0);
        }
    }
}

// AEPawn::HoldFootDown (0x27bf40) -- holds the walk where a foot stands on the ground. The name is invented.
void AEPawn::HoldFootDown(USkeletalMeshInstance *Instance, bool bCrouch)
{
    FLOAT Frame;
    if (bCrouch)
        ((USkeletalMeshInstanceSteps *)Instance)->GetFootFrame(Instance->FindAnim(AWaitCrouch), Instance->GetActiveAnimFrame(1), Frame);
    else
        ((USkeletalMeshInstanceSteps *)Instance)->GetFootFrame(Instance->FindAnim(AWalk), Instance->GetActiveAnimFrame(0), Frame);
    if (Instance->GetActiveAnimFrame(0) == Frame) {
        Instance->PauseAnim(0, 1);
        Instance->PauseAnim(1, 1);
    } else {
        Instance->PauseAnim(0, 0);
        Instance->PauseAnim(1, 0);
        Instance->SetStartFrame(0, Frame);
        Instance->SetStartFrame(1, Frame);
    }
}

// AEPawn::execResetRootBone (0x27c2d0) -- script native 1375.
void AEPawn::execResetRootBone(FFrame &Stack, void *const Result)
{
    P_FINISH;

    ((USkeletalMeshInstance *)Mesh->MeshGetInstance(this))->ResetRootBone();
}

// AEPawn::execFromHavokToAnim (0x27c310) -- script native 1005.
void AEPawn::execFromHavokToAnim(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(reviverPos);
    P_FINISH;

    HavokQuitActor();
    FRotator Turn(0, 0, 0);
    VirtualSlot33(0, (INT)&reviverPos, (INT)&Turn);
}

// AEPawn::ResetAnimSet (0x27d010) -- clears a set of animations. The name is invented.
void AEPawn::ResetAnimSet(FAnimSet &Set)
{
    Set.m_WaitStand = NAME_None;
    Set.m_WaitCrouch = NAME_None;
    Set.m_MoveStand = NAME_None;
    Set.m_MoveCrouch = NAME_None;
    Set.m_AimLeft = NAME_None;
    Set.m_AimRight = NAME_None;
    Set.m_StandTurnLeftA = NAME_None;
    Set.m_StandTurnLeftB = NAME_None;
    Set.m_StandTurnLeftC = NAME_None;
    Set.m_StandTurnLeftD = NAME_None;
    Set.m_StandTurnRightA = NAME_None;
    Set.m_StandTurnRightB = NAME_None;
    Set.m_StandTurnRightC = NAME_None;
    Set.m_StandTurnRightD = NAME_None;
    Set.m_CrouchTurnLeftA = NAME_None;
    Set.m_CrouchTurnLeftB = NAME_None;
    Set.m_CrouchTurnLeftC = NAME_None;
    Set.m_CrouchTurnRightA = NAME_None;
    Set.m_CrouchTurnRightB = NAME_None;
    Set.m_CrouchTurnRightC = NAME_None;
    Set.m_TurnOnSpotLeftA = NAME_None;
    Set.m_TurnOnSpotLeftB = NAME_None;
    Set.m_TurnOnSpotLeftC = NAME_None;
    Set.m_TurnOnSpotRightA = NAME_None;
    Set.m_TurnOnSpotRightB = NAME_None;
    Set.m_TurnOnSpotRightC = NAME_None;
    Set.m_fMoveStandSpeed = 0.0f;
    Set.m_fMoveCrouchSpeed = 0.0f;
    Set.m_vStLRootPos = GDefaultVector;
    Set.m_vStRRootPos = GDefaultVector;
    Set.m_vCrLRootPos = GDefaultVector;
    Set.m_vCrRRootPos = GDefaultVector;
    Set.m_fStLWalkAnimStartPos = 0.0f;
    Set.m_fStRWalkAnimStartPos = 0.0f;
    Set.m_fCrLWalkAnimStartPos = 0.0f;
    Set.m_fCrRWalkAnimStartPos = 0.0f;
}
