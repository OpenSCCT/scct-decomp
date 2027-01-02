// controller_queries.cpp -- what AEPawn asks its controller, its lights and its weapon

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

// AEPawn::VirtualSlot202 (0x27bbc0) -- ends the movement of the mouth for a bark. AEAIPawn replaces it and calls it.
void AEPawn::VirtualSlot202()
{
    m_BarkSound = 0;
    m_BarkMouthOpen = 0;
    m_BarkMouthTimer = 0.0f;
    m_BarkFixedTimeForCoop = 0.0f;
    if (iNoiseMotion & 0x20000)
        iNoiseMotion -= 0x20000;
}

// AEPawn::GetPointLuminosity (0x27bc30) -- how much light falls on a place, from the lights that reach the pawn.
FLOAT AEPawn::GetPointLuminosity(FVector &Point)
{
    return XLevel->GetPointLuminosity(Point, RelevantLights, RelevantAmbientColor, this);
}

// AEPawn::AIEventCallBack (0x27bc60) -- hands an event on to the manager of the characters.
void AEPawn::AIEventCallBack(const FEAIEvent &pAEAIEvent)
{
    if (bIsNPCPawn) {
        AEAIController *AI = (AEAIController *)Controller;
        if (AI && AI->AIManager)
            AI->AIManager->AIEventCallBack(AI, pAEAIEvent);
    }
}

// AEPawn::GetDefaultGoalLocation (0x27bc90) -- the place of the default goal of a character. Its name is that of the
// method of UEGoalList that it calls.
void AEPawn::GetDefaultGoalLocation(FVector &Place)
{
    Place = GDefaultVector;
    if (bIsNPCPawn && ((AEAIPawn *)this)->AI && ((AEAIPawn *)this)->AI->GoalList)
        ((AEAIPawn *)this)->AI->GoalList->GetDefaultGoalLocation(Place, (AEchelonLevelInfo *)Level);
}

// AEPawn::IsInAttack (0x27bce0) -- virtual function 183: whether the character attacks. The name is invented.
UBOOL AEPawn::IsInAttack()
{
    if (Controller && ((AEAIController *)Controller)->Pattern && ((AEAIController *)Controller)->Pattern->bInAttack)
        return 1;
    return 0;
}

// AEPawn::MovedByBase (0x27d520) -- virtual function 77: tells the skeleton how far the base moved the pawn. The name is
// invented.
void AEPawn::VirtualSlot77(const FVector &OldLocation, const FCoords &NewCoords)
{
    if (mUseHumanIK && Mesh)
        AddDeltaToHumanik(NewCoords.Origin - OldLocation);
}

// AEPawn::GetWeaponPlace (0x27d570) -- virtual function 179: where the weapon is and how it hangs on its bone. The name
// is invented.
void AEPawn::GetWeaponPlace(INT &Handedness, UBOOL &bUseHandIK, FVector &Place, FRotator &Turn, FVector &HandPlace,
    FRotator &HandTurn, FName &Bone, FVector &BonePlace, FRotator &BoneTurn)
{
    Handedness = WeaponHandedness;
    if (!CurrentWeapon) {
        AEPlayerController *EPC = bIsPlayerPawn ? (AEPlayerController *)Controller : 0;
        if (EPC && !EPC->ActiveGun) {
            bUseHandIK = 0;
            return;
        }
        bUseHandIK = EPC->ActiveGun->bUseAttachHandIK;
        Place = EPC->ActiveGun->Location;
        Turn = EPC->ActiveGun->Rotation;
        HandPlace = EPC->ActiveGun->AttachHandIKRelPos;
        HandTurn = EPC->ActiveGun->AttachHandIKRelRot;
        Bone = EPC->ActiveGun->AttachmentBone;
        BonePlace = EPC->ActiveGun->RelativeLocation;
        BoneTurn = EPC->ActiveGun->RelativeRotation;
    } else {
        bUseHandIK = CurrentWeapon->bUseAttachHandIK;
        Place = CurrentWeapon->Location;
        Turn = CurrentWeapon->Rotation;
        HandPlace = CurrentWeapon->AttachHandIKRelPos;
        HandTurn = CurrentWeapon->AttachHandIKRelRot;
        Bone = CurrentWeapon->AttachmentBone;
        BonePlace = CurrentWeapon->RelativeLocation;
        BoneTurn = CurrentWeapon->RelativeRotation;
    }
}

// AEPawn::RollWhileCarried (0x27ba80) -- levels the pitch of a pawn and brings its roll closer to a wanted one. The
// name is invented.
void AEPawn::RollWhileCarried(const FRotator &Current, INT WantedRoll, FRotator &NewRotation)
{
    FRotator Result = Current;
    Result.Roll &= 0xffff;
    if (Result.Roll > 0x7fff)
        Result.Roll -= 0x10000;

    static FName CarriedName(L"s_Carried", FNAME_Intrinsic);
    FLOAT PitchRatio;
    FLOAT Speed;
    if (IsInState(CarriedName)) {
        PitchRatio = 0.8f;
        Speed = RollSpeed * 0.5f;
    } else {
        Speed = RollSpeed;
        PitchRatio = 0.95f;
    }
    FLOAT Damped = DampInt(Result.Roll, WantedRoll, Speed, Level->m_dT) * 0.5f;
    Result.Roll = Damped + Result.Roll * 0.5f;
    Result.Pitch = Result.Pitch * PitchRatio;
    NewRotation = Result;
}
