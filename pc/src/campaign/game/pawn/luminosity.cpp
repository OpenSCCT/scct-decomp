// luminosity.cpp -- how light a pawn is, and small questions about it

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

// AEPawn::GetActorLuminosity (0x27f170) -- the light on the pawn: the last average or that of four bones now.
FLOAT AEPawn::GetActorLuminosity(UBOOL bCalculateAllPointsNow)
{
    if (!bCalculateAllPointsNow)
        return LuminosityFactor;

    static FName SpineName(L"B Spine1", FNAME_Intrinsic);
    static FName RightFootName(L"B R Foot", FNAME_Intrinsic);
    static FName PelvisName(L"B Pelvis", FNAME_Intrinsic);
    static FName LeftFootName(L"B L Foot", FNAME_Intrinsic);

    FVector Place;
    GetBoneLocation(HeadBoneName, Place, 0);
    FLOAT Total = GetPointLuminosity(Place);
    GetBoneLocation(SpineName, Place, 0);
    Total += GetPointLuminosity(Place);
    GetBoneLocation(RightFootName, Place, 0);
    Total += GetPointLuminosity(Place);
    if (Controller && bIsNPCPawn && ((AEAIController *)Controller)->bNotResponsive)
        GetBoneLocation(LeftFootName, Place, 0);
    else
        GetBoneLocation(PelvisName, Place, 0);
    Total += GetPointLuminosity(Place);
    return Total * 0.25f;
}

// AEPawn::VirtualSlot168 (0x27f320) -- tells the controller whether the hand follows its bone.
void AEPawn::VirtualSlot168(INT Option1, INT bActivate)
{
    if (Controller && bIsPawn)
        Controller->eventSetHandIK(bActivate, 0.0f);
}

// AEPawn::IsRelaxDelayOver (0x2802a0) -- whether the last relaxing is long enough ago. The name is invented.
UBOOL AEPawn::IsRelaxDelayOver(FLOAT Delay)
{
    return Delay + LastForceRelaxTimeStamp <= XLevel->TimeSeconds;
}

// AEPawn::DropAttachedItem (0x281c30) -- lets an attached thing fall. The name is invented.
void AEPawn::DropAttachedItem(AActor *Item)
{
    DetachFromBone(Item);
    Item->bNoCollidePawn = 1;
    ((AEGameplayObject *)Item)->eventTakeHit();
}
