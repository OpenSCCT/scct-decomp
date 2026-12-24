// med_kit_interaction_methods.cpp -- AEMedKitInteraction: the player opens a medical cabinet and
// heals himself
#include "../../actor/level_infos.h"
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/med_kit.h"
#include "../player/echelon_player_controller.h"
#include "../pawn/echelon_pawn.h"
#include "med_kit_interaction.h"

// AEMedKitInteraction::PostInteract: overrides the function of AEInteractObject. An empty cabinet
// disappears.
void AEMedKitInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    EPC->Interaction = 0;
    EPC = 0;
    if (!MedKit->Shots)
        XLevel->DestroyActor(this);
}

// AEMedKitInteraction::InitInteract: overrides the function of AEInteractObject. Nothing happens in
// full health.
void AEMedKitInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPawn *Pawn = (AEPawn *)instigator->Pawn;
    if (Pawn->Health == Pawn->InitialHealth)
        return;
    AEInteractObject::InitInteract(instigator, actionIdx);
    EPC = (AEPlayerController *)instigator;
    EPC->Interaction = this;
    static FName s_MedKit(L"s_MedKit", FNAME_Intrinsic);
    eventActorGotoState(EPC, s_MedKit, NAME_None);
}

// AEMedKitInteraction::Interact: overrides the function of AEInteractObject. A healthy player
// closes the cabinet.
void AEMedKitInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    static FName s_MedKit(L"s_MedKit", FNAME_Intrinsic);
    static FName CloseDoor(L"CloseDoor", FNAME_Intrinsic);
    if (!MedKit->Shots) {
        EPC->eventReturnFromInteraction();
        return;
    }
    if (EPC->EPawn->Health != EPC->EPawn->InitialHealth && EPC->bInteraction)
        KeyEvent(L"ChooseAnimation", IST_Press, 0.0f, 0, 1);
    else
        eventActorGotoState(EPC, s_MedKit, CloseDoor);
}

// AEMedKitInteraction::GetDescription: overrides the function of AEInteractObject.
void AEMedKitInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"MedKit", L"Localization\\HUD", 0, 0, 1));
}
