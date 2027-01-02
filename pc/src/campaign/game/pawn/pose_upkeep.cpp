// pose_upkeep.cpp -- small corrections of the pose of AEPawn: roll, relaxed upper body, eyelids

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

// AEPawn::RollPawn (0x27ea70) -- leans the body to one side. The script names it.
void AEPawn::RollPawn(INT Wanted)
{
    FRotator Turn = Rotation;
    Turn.Roll &= 0xffff;
    if (Turn.Roll > 0x7fff) {
        Turn.Roll -= 0x10000;
    }
    static FName Carried(L"s_Carried", FNAME_Intrinsic);
    FLOAT Speed;
    FLOAT PitchScale;
    if (IsInState(Carried)) {
        Speed = RollSpeed * 0.5f;
        PitchScale = 0.8f;
    } else {
        Speed = RollSpeed;
        PitchScale = 0.95f;
    }
    FLOAT Damped = DampInt(Turn.Roll, Wanted, Speed, Level->m_dT) * 0.5f;
    Turn.Roll = (INT)(Damped + Turn.Roll * 0.5f);
    Turn.Pitch = (INT)(Turn.Pitch * PitchScale);
    wasRolled = 1;
    FCheckResult Hit(1.0f);
    XLevel->MoveActor(this, GDefaultVector, Turn, Hit);
}

// AEPawn::UpdateRelaxPose (0x27ff90) -- keeps channel 9 with the relaxed pose in step with the movement. Invented name.
void AEPawn::UpdateRelaxPose(USkeletalMeshInstance *Mesh)
{
    USkeletalMeshInstanceSteps *Instance = (USkeletalMeshInstanceSteps *)Mesh;
    if (bForcedRelaxPose) {
        bForcedRelaxPose = 0;
        FLOAT BlendTime = Instance->GetBlendTime(9);
        FLOAT Target = Instance->GetBlendTarget(9);
        SynchAnim(9, bIsCrouched ? ARelaxCrouch : ARelax, BlendTime, 1, 0, Target, NAME_None,
                  MeshInstance->IsAnimBackward(0), 0, 0, 1);
        if (Instance->GetActiveAnimFrame(0) < 0.0f) {
            Instance->ForceFrame(9, Max(0.0f, Instance->GetForcedFrame(0)));
        } else {
            Instance->SetAnimFrame(9, Instance->GetActiveAnimFrame(0), 0);
        }
        Instance->PauseAnim(9, 1);
    } else if (Instance->GetBlendAlpha(9) < 0.99f || Instance->GetActiveAnimFrame(9) != Instance->GetActiveAnimFrame(0)) {
        PlayAnim(9, bIsCrouched ? ARelaxCrouch : ARelax, 1.0f, 0, 0, MeshInstance->IsAnimBackward(0), 0, 0);
        if (Instance->GetActiveAnimFrame(0) < 0.0f) {
            Instance->ForceFrame(9, Max(0.0f, Instance->GetForcedFrame(0)));
        } else {
            Instance->SetAnimFrame(9, Instance->GetActiveAnimFrame(0), 0);
        }
        Instance->PauseAnim(9, 1);
        FLOAT Target = Instance->GetBlendTarget(9);
        FLOAT Random = appFrand();
        if (Target < 1.0f) {
            Instance->AnimBlendToAlpha(9, 1.0f, Random * 0.7f + 0.3f, 0);
        }
    }
}

// AEPawn::EyeBlink (0x2803b0) -- turns the eyelids down for a moment. The script names it.
void AEPawn::EyeBlink()
{
    if (m_hLipSynchData && ((CLipSynchData *)m_hLipSynchData)->unk_0[3]) {
        return;
    }
    static FName LeftLid(L"BF L UprEyeLid", FNAME_Intrinsic);
    static FName RightLid(L"BF R UprEyeLid", FNAME_Intrinsic);
    static FName LeftEye(L"BF L Eye", FNAME_Intrinsic);
    static FName RightEye(L"BF R Eye", FNAME_Intrinsic);
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()) && MeshInstance) {
        ((USkeletalMeshInstance *)MeshInstance)->SetBoneRotation(RightLid, FRotator(0, 0, -8000), 0, 20.0f, 10.0f, 1.0f, 0);
        ((USkeletalMeshInstance *)MeshInstance)->SetBoneRotation(LeftLid, FRotator(0, 0, -8000), 0, 20.0f, 10.0f, 1.0f, 0);
        if (bCloseEyes) {
            ((USkeletalMeshInstance *)MeshInstance)->SetBoneLocation(RightEye, FVector(1, 1, 0), 20.0f, 20.0f, 1.0f);
            ((USkeletalMeshInstance *)MeshInstance)->SetBoneLocation(LeftEye, FVector(1, 1, 0), 20.0f, 20.0f, 1.0f);
        }
    }
}
