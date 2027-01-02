// skeleton_natives.cpp -- natives and helpers of AEPawn that hand a value on to its skeleton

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

// AEPawn::execApplyHavokSpasm (0x27e460) -- script native 1323: pushes every part of a limp body somewhere.
void AEPawn::execApplyHavokSpasm(FFrame &Stack, void *const Result)
{
    P_GET_FLOAT(strength);
    P_FINISH;

    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstanceSteps *Instance = (USkeletalMeshInstanceSteps *)Mesh->MeshGetInstance(this);
        for (INT i = 0; i < 17; i++)
            Instance->PushNode(i, VRand() * strength);
    }
}

// AEPawn::execSetTweenTarget (0x283640) -- script native 1420.
void AEPawn::execSetTweenTarget(FFrame &Stack, void *const Result)
{
    P_GET_INT(Channel);
    P_GET_FLOAT(TweenTarget);
    P_FINISH;

    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->SetTweenTarget(Channel, TweenTarget);
}

// AEPawn::execClearTagAnim (0x2838d0) -- script native 2518.
void AEPawn::execClearTagAnim(FFrame &Stack, void *const Result)
{
    P_GET_NAME(inTagName);
    P_FINISH;

    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->ClearTagAnim(inTagName);
}

// AEPawn::SetRootLocked (0x283a00) -- hands a switch on to the skeleton. The name is invented.
void AEPawn::SetRootLocked(UBOOL bLocked)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstanceSteps *Instance = (USkeletalMeshInstanceSteps *)Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->SetRootLocked(bLocked);
}

// AEPawn::execGetNumDummyAttachs (0x283bb0) -- script native 1687.
void AEPawn::execGetNumDummyAttachs(FFrame &Stack, void *const Result)
{
    P_GET_NAME(inAnimName);
    P_FINISH;

    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    *(INT *)Result = Instance->GetNumDummyAttachs(inAnimName);
}

// AEPawn::FadeOutBlends (0x282080) -- fades out both sets of blend channels. The name is invented.
void AEPawn::FadeOutBlends()
{
    FadeOutBlendChannels(0);
    FadeOutBlendChannels(1);
}

// AEPawn::execIsAnimPastFrame (0x284c40) -- native 1548: whether a channel has played past a frame.
void AEPawn::execIsAnimPastFrame(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_FLOAT_OPTX(Frame, -1.0f);
    P_FINISH;
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    *(UBOOL *)Result = Instance->IsAnimPastFrame(Channel, Frame);
}

// AEPawn::execGetBlendParams (0x284d70) -- native 1700: how far a channel has blended in, to what and how fast.
void AEPawn::execGetBlendParams(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Channel);
    P_GET_FLOAT_REF(Alpha);
    P_GET_FLOAT_REF(Target);
    P_GET_FLOAT_REF(Time);
    P_FINISH;
    *Alpha = 0;
    *Target = 0;
    *Time = 0;
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstanceSteps *Instance = (USkeletalMeshInstanceSteps *)Cast<USkeletalMeshInstance>(MeshInstance);
    if (Instance) {
        *Alpha = Instance->GetBlendAlpha(Channel);
        *Target = Instance->GetBlendTarget(Channel);
        *Time = Instance->GetBlendTime(Channel);
    }
}

// AEPawn::execDropItem (0x287820) -- native 1656: lets go of an object, which then falls.
void AEPawn::execDropItem(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AEGameplayObject, Item);
    P_FINISH;
    AEGameplayObject *Dropped = Item;
    DetachFromBone(Dropped);
    Dropped->bNoCollidePawn = 1;
    Dropped->eventTakeHit();
}
