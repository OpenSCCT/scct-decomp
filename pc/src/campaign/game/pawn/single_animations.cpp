// single_animations.cpp -- animations of AEPawn that replace the others or play above them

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

// AEPawn::FindHandedAnim (0x28afb0) -- replaces an animation by the one for the hand that holds the weapon. The two
// names differ in their last digit. The name of the function is invented.
UBOOL AEPawn::FindHandedAnim(FName &Sequence)
{
    if (Sequence != NAME_None) {
        FString Name = *Sequence;
        FString Other;
        FString Hand = FString::Printf(L"%d", WeaponHandedness ? WeaponHandedness : 1);
        Other = Name.Left(Name.Len() - 1);
        Other += *Hand;
        FName OtherName(*Other);
        if (GetAnimTime(OtherName) != 0) {
            Sequence = OtherName;
            return 1;
        }
    }
    return 0;
}

// AEPawn::MatchHandedness (0x28b600) -- keeps a character of the computer from playing an animation that was made for
// the other hand. The name is invented.
void AEPawn::MatchHandedness(FName &Sequence)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (Sequence != NAME_None && bIsNPCPawn) {
        INT Hand = ((USkeletalMeshInstanceSteps *)Instance)->GetAnimHandedness(Sequence);
        if (Hand && Hand != WeaponHandedness && !FindHandedAnim(Sequence)) {
            if (bIsCrouched) {
                Sequence = AWaitCrouch;
            } else {
                Sequence = AWait;
            }
        }
    }
}

// AEPawn::PlayAnimOnly (0x28b680) -- plays an animation alone and blends the others out. Named after its native.
void AEPawn::PlayAnimOnly(const FName &Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bBackward, UBOOL bContinueAtFrame,
                          UBOOL bNoResetAction, UBOOL bNoFade)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    FName Played = Sequence;
    if (bIsNPCPawn) {
        MatchHandedness(Played);
    }
    if (bNoFade) {
        Instance->ApplyBlendParams(1, 0, 0, 0, NAME_None);
        Instance->ApplyBlendParams(2, 0, 0, 0, NAME_None);
        Instance->ApplyBlendParams(3, 0, 0, 0, NAME_None);
        Instance->ApplyBlendParams(4, 0, 0, 0, NAME_None);
        Instance->ApplyBlendParams(5, 0, 0, 0, NAME_None);
        Instance->ApplyBlendParams(6, 0, 0, 0, NAME_None);
        Instance->ApplyBlendParams(9, 0, 0, 0, NAME_None);
        Instance->ApplyBlendParams(15, 0, 0, 0, NAME_None);
        if (!bNoResetAction) {
            Instance->ApplyBlendParams(7, 0, 0, 0, NAME_None);
        }
    } else {
        FadeAll(0, 0.2f);
        if (!bNoResetAction) {
            Instance->AnimBlendToAlpha(7, 0, 0.1f, 1);
        }
    }
    Instance->PlayAnim(0, Played, Rate, TweenTime, 0, bBackward, bContinueAtFrame, 0, 0);
}

// AEPawn::BlendAnimOverCurrent (0x28b810) -- plays an animation on a channel above the others. Named after its native.
void AEPawn::BlendAnimOverCurrent(const FName &Sequence, FLOAT BlendStrength, FName BoneName, FLOAT Rate,
                                  FLOAT TweenTime, INT Channel, UBOOL bBackward, FLOAT BlendTime, UBOOL in_loop,
                                  FLOAT in_pauseatframe)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->ApplyBlendParams(Channel, 0, 0, 0, BoneName);
    Instance->AnimBlendToAlpha(Channel, BlendStrength, BlendTime, 1);
    if (Sequence != NAME_None) {
        FName Played = Sequence;
        if (bIsNPCPawn) {
            MatchHandedness(Played);
        }
        Instance->PlayAnim(Channel, Played, Rate, TweenTime, in_loop, bBackward, 0, 0, 0);
    }
    if (in_pauseatframe >= 0 && in_pauseatframe <= 1.0f) {
        Instance->PauseAnim(Channel, 1);
        Instance->SetAnimFrame(Channel, in_pauseatframe, 0);
    }
}

// AEPawn::execAddExtraLinkTest (0x28b4f0) -- native 1083: lets the mesh look for walls between seven more pairs of bones.
void AEPawn::execAddExtraLinkTest(FFrame &Stack, void *const Result)
{
    P_FINISH;
    Mesh->MeshGetInstance(this);
    FSkeletalMeshLinkTests *Instance = (FSkeletalMeshLinkTests *)Cast<USkeletalMeshInstance>(MeshInstance);
    FLinkTest Test;
    Test.Bone = 5;
    Test.OtherBone = 0;
    Instance->LinkTests.AddItem(Test);
    Test.Bone = 6;
    Test.OtherBone = 0;
    Instance->LinkTests.AddItem(Test);
    Test.Bone = 7;
    Test.OtherBone = 5;
    Instance->LinkTests.AddItem(Test);
    Test.Bone = 8;
    Test.OtherBone = 6;
    Instance->LinkTests.AddItem(Test);
    Test.Bone = 11;
    Test.OtherBone = 3;
    Instance->LinkTests.AddItem(Test);
    Test.Bone = 12;
    Test.OtherBone = 3;
    Instance->LinkTests.AddItem(Test);
    Test.Bone = 4;
    Test.OtherBone = 3;
    Instance->LinkTests.AddItem(Test);
}
