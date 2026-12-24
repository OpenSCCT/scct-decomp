// charge_interaction_methods.cpp -- AEChargeInteraction: places a charge and sets it off
#include "../../core/app_text.h"
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../../actor/pawns.h"
#include "../../level/level.h"
#include "../mission/echelon_level_info.h"
#include "../objects/explosion_component.h"
#include "../objects/placeable_charge.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "charge_interaction.h"

// AEChargeInteraction::PostInteract: overrides the function of AEObjectiveInteraction. The
// interaction goes away with its charge.
void AEChargeInteraction::PostInteract(AController *instigator)
{
    AEObjectiveInteraction::PostInteract(instigator);
    ((AEPlayerController *)instigator)->Interaction = 0;
    XLevel->DestroyActor(this);
}

// AEChargeInteraction::IsAvailable: overrides the function of AEInteractObject. A charge in place
// can be set off only from a distance.
UBOOL AEChargeInteraction::IsAvailable()
{
    if (!bPlacedOnWall)
        return AEInteractObject::IsAvailable();
    if ((InteractionPlayerController->Pawn->Location - charge->Location).Size()
        < fDetonationMinRange)
        return 0;
    return 1;
}

// AEChargeInteraction::Interact: overrides the function of AEInteractObject. Places the charge, or
// sets off the one in place.
void AEChargeInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    if (bAllowDetonation) {
        if (!bPlacedOnWall) {
            bPlacedOnWall = 1;
            return;
        }
        charge->ProcessDamage(charge->HitPoints, DM_None, charge->Location,
            charge->Rotation.Vector());
        PostInteract(instigator);
    } else {
        PostInteract(instigator);
    }
}

// AEChargeInteraction::GetDescription: overrides the function of AEInteractObject.
void AEChargeInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    if (!bPlacedOnWall)
        AddAction(actions, Localize(L"Interaction", L"ChargePlace", L"Localization\\HUD", 0, 0, 1),
            0);
    else
        AddAction(actions, Localize(L"Interaction", L"ChargeDetonate", L"Localization\\HUD", 0, 0,
            1), 1);
}

// AEChargeInteraction::InitInteract: overrides the function of AEInteractObject. The player takes a
// charge out and goes to the wall, or sets off the charge in place.
void AEChargeInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    AEInteractObject::InitInteract(EPC, actionIdx);
    EPC->Interaction = this;
    static FName s_Carry(L"s_Carry", FNAME_Intrinsic);    if (!actionIdx) {
        charge = Cast<AEPlaceableCharge>(
            XLevel->SpawnActor(ChargeClass, NAME_None, Location, Rotation, 0, 0, 0, EPC));
        EPC->eventChangeHandObject(charge, 0);
        EPC->EPawn->AttachToBone(charge, L"tagC4");
        charge->bHidden = 1;
        charge->Interaction = this;
        if (bIrrelevantToAI && charge->ExplosionComponent)
            charge->ExplosionComponent->DbIntensity = 0;
        if (bAllowDetonation) {
            charge->ExplosionComponent->ExplodeTimer = 0;
            if (fDetonationMinRadius != -1.0f)
                charge->ExplosionComponent->MinRadius = fDetonationMinRadius;
            if (fDetonationMaxRadius != -1.0f)
                charge->ExplosionComponent->MaxRadius = fDetonationMaxRadius;
            SetCollisionSize(fDetonationRange, CollisionHeight, 0);
        } else {
            if (placePatternID != NAME_None && placeLabel != NAME_None)
                Level->sendPatternEvent(placePatternID, placeLabel);
            if (fDetonationTimer != -1.0f)
                charge->ExplosionComponent->ExplodeTimer = fDetonationTimer;
        }
        static FName s_PlaceObject(L"s_PlaceObject", FNAME_Intrinsic);
        static FName MoveToWall(L"MoveToWall", FNAME_Intrinsic);
        static FName OtomoC4(L"OtomoC4", FNAME_Intrinsic);
        if (EPC->GetStateName() == s_Carry)
            eventActorGotoState(EPC, s_Carry, OtomoC4);
        else
            eventActorGotoState(EPC, s_PlaceObject, MoveToWall);
    } else {
        static FName s_DetonateObject(L"s_DetonateObject", FNAME_Intrinsic);
        if (EPC->GetStateName() == s_Carry)
            Interact(EPC);
        else
            eventActorGotoState(EPC, s_DetonateObject, NAME_None);
    }
}
