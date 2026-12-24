// shoulder_charge_interaction_methods.cpp -- AEShoulderChargeInteraction: a charge that a player on
// the shoulders of the other one places
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../../actor/pawns.h"
#include "../../level/level.h"
#include "../mission/echelon_level_info.h"
#include "../objects/explosion_component.h"
#include "../objects/placeable_charge.h"
#include "../pawn/echelon_pawn.h"
#include "../player/coop_player_controller.h"
#include "shoulder_charge_interaction.h"

// AEShoulderChargeInteraction::IsAvailable: overrides the function of AEChargeInteraction. The
// player stands on the other one, or walks and has placed the charge.
UBOOL AEShoulderChargeInteraction::IsAvailable()
{
    if (!InteractionPlayerController)
        return 0;
    static FName s_CoopTeamShouldersPrimary(L"s_CoopTeamShouldersPrimary", FNAME_Intrinsic);
    static FName s_CoopTeamShouldersSecondary(L"s_CoopTeamShouldersSecondary", FNAME_Intrinsic);
    static FName s_PlayerWalking(L"s_PlayerWalking", FNAME_Intrinsic);
    if (bPlacedOnWall) {
        if (PlacedBy == InteractionPlayerController
            && InteractionPlayerController->GetStateName() == s_PlayerWalking)
            return 1;
    } else {
        if (InteractionPlayerController->GetStateName() == s_CoopTeamShouldersSecondary)
            return !bPlacedOnWall;
        if (InteractionPlayerController->GetStateName() != s_CoopTeamShouldersPrimary)
            return 0;
        return 0;
    }
    return 0;
}

// AEShoulderChargeInteraction::InitInteract: overrides the function of AEChargeInteraction. The
// player takes a charge out, or sets off the charge in place.
void AEShoulderChargeInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    AEInteractObject::InitInteract(EPC, actionIdx);
    if (!actionIdx) {
        charge = Cast<AEPlaceableCharge>(
            XLevel->SpawnActor(ChargeClass, NAME_None, Location, Rotation, 0, 0, 0, EPC));
        EPC->eventChangeHandObject(charge, 0);
        EPC->EPawn->AttachToBone(charge, L"tagC4");
        charge->bHidden = 1;
        charge->Interaction = this;
        EPC->SecondInteraction = this;
        if (bAllowDetonation) {
            charge->ExplosionComponent->ExplodeTimer = 0;
            if (fDetonationMinRadius != -1.0f)
                charge->ExplosionComponent->MinRadius = fDetonationMinRadius;
            if (fDetonationMaxRadius != -1.0f)
                charge->ExplosionComponent->MaxRadius = fDetonationMaxRadius;
            SetCollisionSize(fDetonationRange, CollisionHeight, 0);
        }
        if (placePatternID != NAME_None && placeLabel != NAME_None)
            Level->sendPatternEvent(placePatternID, placeLabel);
        static FName s_CoopTeamShouldersSecondary(L"s_CoopTeamShouldersSecondary",
            FNAME_Intrinsic);
        static FName placeCharge(L"placeCharge", FNAME_Intrinsic);
        PlacedBy = EPC;
        eventActorGotoState(EPC, s_CoopTeamShouldersSecondary, placeCharge);
    } else {
        EPC->Interaction = this;
        static FName s_DetonateObject(L"s_DetonateObject", FNAME_Intrinsic);
        eventActorGotoState(EPC, s_DetonateObject, NAME_None);
    }
}
