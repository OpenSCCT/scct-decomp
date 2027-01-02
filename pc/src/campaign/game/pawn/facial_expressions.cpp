// facial_expressions.cpp -- the expressions on the face of AEPawn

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

// AEPawn::SetFacial (0x284060) -- virtual function 199: blends the face into an expression. The script names it.
void AEPawn::SetFacial(FName FacialName, FLOAT Strength, FLOAT Time, BYTE bFirstPair)
{
    if (!IsWatchedByPlayer(1, 1)) {
        FadeOutBlendChannels(0);
        FadeOutBlendChannels(1);
        return;
    }
    INT First = 11;
    INT Second = 12;
    if (!bFirstPair) {
        First = 13;
        Second = 14;
    }
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        USkeletalMeshInstanceSteps *Instance = (USkeletalMeshInstanceSteps *)MeshInstance;
        if (Instance && FacialName != NAME_None &&
            Instance->GetFrameCount(Instance->FindAnim(FacialName)) == 2.0f) {
            if (Instance->GetBlendTarget(First) == 0.0f) {
                if (Instance->GetActiveAnimSequence(Second) == FacialName) {
                    Instance->AnimBlendToAlpha(Second, Strength, Time, 1);
                } else {
                    Instance->AnimBlendToAlpha(First, Strength, Time, 1);
                    Instance->PlayAnim(First, FacialName, 1.0f, 0, 0, 0, 0, 0, 0);
                    Instance->SetAnimFrame(First, 0.5f, 1);
                    Instance->PauseAnim(First, 1);
                    Instance->SetStartBone(First, HeadBoneName);
                    Instance->AnimBlendToAlpha(Second, 0, Time, 1);
                }
            } else {
                if (Instance->GetActiveAnimSequence(First) == FacialName) {
                    Instance->AnimBlendToAlpha(First, Strength, Time, 1);
                } else {
                    Instance->AnimBlendToAlpha(Second, Strength, Time, 1);
                    Instance->PlayAnim(Second, FacialName, 1.0f, 0, 0, 0, 0, 0, 0);
                    Instance->SetAnimFrame(Second, 0.5f, 1);
                    Instance->PauseAnim(Second, 1);
                    Instance->SetStartBone(Second, HeadBoneName);
                    Instance->AnimBlendToAlpha(First, 0, Time, 1);
                }
            }
            Instance->KeepChannel(Second, 1);
            Instance->KeepChannel(First, 1);
        }
    }
}
