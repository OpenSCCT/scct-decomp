// anim_set_choice.cpp -- the sets of animations that AEPawn moves with

#include "audio_views.h"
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
#include "pawn_helper_views.h"
#include "../ai/emotion.h"
#include "../mission/inventory.h"

// AEPawn::SelectAnimSets (0x281300) -- picks the animations for a way to move. The name is invented.
void AEPawn::SelectAnimSets(INT MoveFlag)
{
    ResetAnimSet(m_AnimSetA);
    ResetAnimSet(m_AnimSetB);
    if (!MoveFlag) {
        MoveFlag = 1;
    }
    switch (MoveFlag) {
    case 8:
    case 12:
        GetAnimSet(12, m_AnimSetA);
        GetAnimSet(10, m_AnimSetA);
        GetAnimSet(8, m_AnimSetB);
        GetAnimSet(10, m_AnimSetB);
        TargetRatio = 1.0f;
        break;
    case 1:
    case 7:
    case 9:
    case 10:
        GetAnimSet(1, m_AnimSetA);
        GetAnimSet(9, m_AnimSetA);
        GetAnimSet(7, m_AnimSetB);
        GetAnimSet(10, m_AnimSetB);
        switch (MoveFlag) {
        case 1:
        case 9:
            TargetRatio = 0;
            break;
        case 7:
        case 10:
            TargetRatio = 1.0f;
            break;
        }
        break;
    case 2:
        TargetRatio = 0.6f;
        GetAnimSet(2, m_AnimSetA);
        GetAnimSet(10, m_AnimSetA);
        GetAnimSet(1, m_AnimSetB);
        GetAnimSet(9, m_AnimSetB);
        break;
    case 3:
        GetAnimSet(3, m_AnimSetA);
        GetAnimSet(5, m_AnimSetB);
        TargetRatio = 0.25f;
        break;
    case 5:
        GetAnimSet(3, m_AnimSetA);
        GetAnimSet(5, m_AnimSetB);
        TargetRatio = 1.0f;
        break;
    case 4:
        GetAnimSet(4, m_AnimSetA);
        GetAnimSet(6, m_AnimSetB);
        TargetRatio = 0.2f;
        break;
    case 6:
    case 11:
        GetAnimSet(4, m_AnimSetA);
        GetAnimSet(6, m_AnimSetB);
        TargetRatio = 1.0f;
        break;
    case 13:
        GetAnimSet(12, m_AnimSetA);
        GetAnimSet(6, m_AnimSetB);
        break;
    case 14: {
        GetAnimSet(6, m_AnimSetB);
        UBOOL bWasUp = bGunUp;
        if (((AEAIController *)Controller)->Pattern && ((AEAIController *)Controller)->Pattern->bIsCivilian) {
            bGunUp = 0;
        } else {
            bGunUp = 1;
        }
        GetAnimSet(4, m_AnimSetA);
        bGunUp = bWasUp;
        break;
    }
    }
    if (MoveFlag == 6 || MoveFlag == 5) {
        TargetRatio = 1.2f;
    }
    if (bAdditiveSet) {
        if (SpecialSetA.m_WaitStand != NAME_None) {
            m_AnimSetA.m_WaitStand = SpecialSetA.m_WaitStand;
        }
        if (SpecialSetA.m_WaitCrouch != NAME_None) {
            m_AnimSetA.m_WaitCrouch = SpecialSetA.m_WaitCrouch;
        }
        if (SpecialSetA.m_MoveStand != NAME_None) {
            m_AnimSetA.m_MoveStand = SpecialSetA.m_MoveStand;
            m_AnimSetA.m_fMoveStandSpeed = SpecialSetA.m_fMoveStandSpeed;
        }
        if (SpecialSetA.m_MoveCrouch != NAME_None) {
            m_AnimSetA.m_MoveCrouch = SpecialSetA.m_MoveCrouch;
            m_AnimSetA.m_fMoveCrouchSpeed = SpecialSetA.m_fMoveCrouchSpeed;
        }
        if (SpecialSetB.m_MoveStand != NAME_None) {
            m_AnimSetB.m_MoveStand = SpecialSetB.m_MoveStand;
            m_AnimSetB.m_fMoveStandSpeed = SpecialSetB.m_fMoveStandSpeed;
        }
        if (SpecialSetB.m_MoveCrouch != NAME_None) {
            m_AnimSetB.m_MoveCrouch = SpecialSetB.m_MoveCrouch;
            m_AnimSetB.m_fMoveCrouchSpeed = SpecialSetB.m_fMoveCrouchSpeed;
        }
        if (SpecialSetA.m_AimLeft != NAME_None) {
            m_AnimSetA.m_AimLeft = SpecialSetA.m_AimLeft;
        }
        if (SpecialSetA.m_AimRight != NAME_None) {
            m_AnimSetA.m_AimRight = SpecialSetA.m_AimRight;
        }
        if (SpecialSetB.m_AimLeft != NAME_None) {
            m_AnimSetB.m_AimLeft = SpecialSetB.m_AimLeft;
        }
        if (SpecialSetB.m_AimRight != NAME_None) {
            m_AnimSetB.m_AimRight = SpecialSetB.m_AimRight;
        }
    }
    AWait = m_AnimSetA.m_WaitStand;
    AWaitCrouch = m_AnimSetA.m_WaitCrouch;
    AWalk = m_AnimSetA.m_MoveStand;
    AWalkCrouch = m_AnimSetA.m_MoveCrouch;
    AJogg = m_AnimSetB.m_MoveStand;
    AJoggCrouch = m_AnimSetB.m_MoveCrouch;
}

// AEPawn::LoopAnimOnly (0x283a30) -- loops an animation in the base channel and stops the others.
void AEPawn::LoopAnimOnly(const FName &Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bBackward,
                          UBOOL bContinueAtFrame, UBOOL bSkipTweenTarget)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->ApplyBlendParams(1, 0, 0, 0, NAME_None);
    Instance->ApplyBlendParams(2, 0, 0, 0, NAME_None);
    Instance->ApplyBlendParams(3, 0, 0, 0, NAME_None);
    Instance->ApplyBlendParams(4, 0, 0, 0, NAME_None);
    Instance->ApplyBlendParams(5, 0, 0, 0, NAME_None);
    Instance->ApplyBlendParams(6, 0, 0, 0, NAME_None);
    Instance->ApplyBlendParams(9, 0, 0, 0, NAME_None);
    if (bIsNPCPawn) {
        Instance->ApplyBlendParams(18, 0, 0, 0, NAME_None);
    }
    if (bBackward && !bContinueAtFrame && Instance->GetActiveAnimSequence(0) == Sequence) {
        bContinueAtFrame = 1;
    }
    Instance->PlayAnim(0, Sequence, Rate, TweenTime, 1, bBackward, bContinueAtFrame, 0, bSkipTweenTarget);
}
