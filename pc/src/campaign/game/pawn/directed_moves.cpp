// directed_moves.cpp -- the animations of a pawn that goes another way than it looks

#include <math.h>
#include "audio_views.h"
#include "../ai/ai_controller_move_views.h"
#include "echelon_pawn_views.h"
#include "../mission/inventory.h"
#include "../objects/weapon.h"
#include "mesh_step_views.h"
#include "out_of_line_views.h"
#include "../../math/app_math.h"
#include "pawn_helper_views.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../objects/contact_event.h"
#include "../objects/flash_light.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../math/app_math.h"
#include "../../math/coords_rotator_inline.h"
#include "../ai/emotion.h"
#include "../ai/pattern.h"
#include "../../script/script_params.h"
#include "../player/echelon_player_controller.h"

// AEPawn::PlayBlend (0x283c30) -- plays the animations for the direction in which the pawn goes, seen from where it
// looks. Named after its native.
void AEPawn::PlayBlend(const FSAnimBlend &anims, FRotator lookDir, FVector moveDir, const FLOAT &minForwardRatio,
                       const FLOAT &TweenTime, UBOOL noloop)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
                        
    lookDir.Pitch = 0;
    FCoords Coords = GMath.UnitCoords / lookDir;
    FVector Forward = Coords.XAxis;
    moveDir.Z = 0;
    moveDir.Normalize();
    if (moveDir.Size() != 0) {        FLOAT Dot = Forward | moveDir;
        if (Dot >= minForwardRatio) {
            if (noloop) {
                Instance->PlayAnim(0, anims.m_forward, 1.0f, TweenTime, 0, 0, 0, 0, 0);
            } else {
                Instance->PlayAnim(0, anims.m_forward, 1.0f, TweenTime, 1, 0, 0, 0, 0);
            }
        } else if (anims.m_backward != NAME_None) {
            Instance->PlayAnim(0, anims.m_backward, 1.0f, TweenTime, !noloop, 0, 0, 0, 0);
        }
        if (fabs(Dot) < 0.999f) {
            FLOAT Blend = appCos(fabs(Dot)) * (2.0 / PI);
            if ((Forward ^ moveDir).Z < 0) {
                if (anims.m_backwardLeft != NAME_None && anims.m_backwardRight != NAME_None) {
                    if (Dot >= minForwardRatio) {
                        SynchAnim(4, anims.m_forwardLeft, TweenTime, 1, 0, Blend, NAME_None, 0, 0, 0, 0);
                    } else {
                        SynchAnim(4, anims.m_backwardLeft, TweenTime, 1, 0, Blend, NAME_None, 0, 0, 0, 0);
                    }
                } else {
                    SynchAnim(4, anims.m_forwardLeft, TweenTime, 1, 0, Blend, NAME_None, 0, 0, 0, 0);
                }
            } else {
                if (anims.m_backwardLeft != NAME_None && anims.m_backwardRight != NAME_None) {
                    if (Dot >= minForwardRatio) {
                        SynchAnim(4, anims.m_forwardRight, TweenTime, 1, 0, Blend, NAME_None, 0, 0, 0, 0);
                    } else {
                        SynchAnim(4, anims.m_backwardRight, TweenTime, 1, 0, Blend, NAME_None, 0, 0, 0, 0);
                    }
                } else {
                    SynchAnim(4, anims.m_forwardRight, TweenTime, 1, 0, Blend, NAME_None, 0, 0, 0, 0);
                }
            }
        } else {
            Instance->ApplyBlendParams(4, 0, 0, 0, NAME_None);
            Instance->ApplyBlendParams(6, 0, 0, 0, NAME_None);
        }
    }
}

// AEPawn::PlayMove (0x284290) -- the same for a walk that is mirrored for one of the sides. Named after its native.
void AEPawn::PlayMove(const FSAnimBlend &anims, FRotator lookDir, FVector moveDir, const FLOAT &TweenTime, UBOOL FBNeg,
                      UBOOL LRNeg, UBOOL FFNeg, FLOAT Rate)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    lookDir.Pitch = 0;
    FVector Forward = (GMath.UnitCoords / lookDir).XAxis;
    moveDir.Z = 0;
    moveDir.Normalize();
    FLOAT Speed = Clamp(MovementRatio, 0.3f, Rate);
    if (moveDir.Size() == 0) {
        Instance->PlayAnim(0, anims.m_forward, Speed, TweenTime, 1, 0, 0, 0, 0);
        Instance->PauseAnim(0, 1);
        Instance->AnimBlendToAlpha(4, 0, 0.1f, 1);
        Instance->AnimBlendToAlpha(2, 0, 0.1f, 1);
        Instance->AnimBlendToAlpha(5, 0, 0.1f, 1);    } else {
        FLOAT Dot = Forward | moveDir;
        if (Dot > -0.1f) {
            if (FFNeg) {
                Instance->PlayAnim(0, anims.m_forward, Speed, TweenTime, 1, 1, 0, 0, 0);
            } else {
                Instance->PlayAnim(0, anims.m_forward, Speed, TweenTime, 1, 0, 0, 0, 0);
            }
        } else if (FBNeg) {
            if (FFNeg) {
                Instance->PlayAnim(0, anims.m_forward, Speed, TweenTime, 1, 0, 0, 0, 0);
            } else {
                Instance->PlayAnim(0, anims.m_forward, Speed, TweenTime, 1, 1, 0, 0, 0);
            }
        } else {
            Instance->PlayAnim(0, anims.m_backward, Speed, TweenTime, 1, 0, 0, 0, 0);
        }
        if (fabs(Dot) < 0.999f) {
            FLOAT Blend = appAcos(Abs(Dot)) * (2.0 / PI);
            if ((Forward ^ moveDir).Z > 0) {
                SynchAnim(4, anims.m_forwardRight, TweenTime, 1, 0, Blend, NAME_None, IsMirrorAnim(), 0, 0, 0);
            } else if (LRNeg) {
                SynchAnim(4, anims.m_forwardRight, TweenTime, 1, 0, Blend, NAME_None, !IsMirrorAnim(), 0, 0, 0);
            } else {
                SynchAnim(4, anims.m_forwardLeft, TweenTime, 1, 0, Blend, NAME_None, IsMirrorAnim(), 0, 0, 0);
            }
        } else {
            Instance->AnimBlendToAlpha(4, 0, 0.1f, 1);
        }
        Instance->AnimBlendToAlpha(2, 0, 0.1f, 1);
        Instance->AnimBlendToAlpha(5, 0, 0.1f, 1);
    }}
