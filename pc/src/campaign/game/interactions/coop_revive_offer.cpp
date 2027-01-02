// coop_revive_offer.cpp -- AECoopRevive: what it offers and how it starts
// The names are those of the virtual functions of AEInteractObject.

#include "../../core/app_text.h"
#include "../objects/inventory_item.h"
#include "../pawn/echelon_pawn.h"
#include "../../actor/controllers.h"
#include "coop_revive.h"

// AECoopRevive::Interact (0x2ffd10) -- the player who helps uses what he has in his hand.
void AECoopRevive::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    if (IsMaster)
        ((AEInventoryItem *)((AEPawn *)instigator->Pawn)->HandItem)->eventProcessUseItem();
}

// AECoopRevive::GetDescription (0x3000d0) -- the one line that the player reads.
void AECoopRevive::GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"CoopRevive", L"Localization\\HUD", 0, 0, 1));
}
