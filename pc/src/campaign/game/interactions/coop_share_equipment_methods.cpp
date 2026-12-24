// coop_share_equipment_methods.cpp -- AECoopShareEquipment: one player hands an item to the other
#include "../../actor/level_infos.h"
#include "../../core/app_text.h"
#include "../../object/class.h"
#include "../mission/echelon_game_info.h"
#include "../objects/inventory_item.h"
#include "../player/coop_player_controller.h"
#include "coop_share_equipment.h"

// AECoopShareEquipment::IsAvailable: overrides the function of AEInteractObject.
UBOOL AECoopShareEquipment::IsAvailable()
{
    if (!InteractionPlayerController)
        return 0;
    return !((AECoopPlayerController *)InteractionPlayerController)->bCloseInteractionPending;
}

// AECoopShareEquipment::InitInteract: overrides the function of AEInteractObject. No player may
// start another interaction close by.
void AECoopShareEquipment::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *Peer =
        (AEPlayerController *)((APlayerController *)instigator)->GetPeerEPC();
    if (Peer) {
        for (INT i = 0; i < ((AEchelonGameInfo *)Level->Game)->pPlayerList.Num(); i++) {
            AECoopPlayerController *EPC =
                (AECoopPlayerController *)((AEchelonGameInfo *)Level->Game)->pPlayerList(i);
            if (EPC)
                EPC->bCloseInteractionPending = 1;
        }
        instigator->Interaction = this;
        Peer->shareInteraction->ResetPlayerInteraction(instigator->Pawn);
        AEInteractObject::InitInteract(instigator, 0);
    }
}

// AECoopShareEquipment::IsValidCoopInteraction: overrides the function of AEInteractObject. The
// other player moves freely, and there is an item to share.
UBOOL AECoopShareEquipment::IsValidCoopInteraction()
{
    if (!Owner)
        return 0;
    if (InteractionPlayerController && InteractionPlayerController->GetPeerEPC()
        && InteractionPlayerController->GetPeerEPC()->bStopInput)
        return 0;
    if (Owner->Interaction && Owner->Interaction->IsA(AECoopInteractObject::StaticClass()))
        return 0;
    if (!GetItemToShare())
        return 0;
    return 1;
}

// AECoopShareEquipment::GetDescription: overrides the function of AEInteractObject.
void AECoopShareEquipment::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"CoopShare", L"Localization\\HUD", 0, 0, 1));
}

// AECoopShareEquipment::Interact: overrides the function of AEInteractObject. The first player
// gives the item, the second one takes it.
void AECoopShareEquipment::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    if (IsMaster) {
        static FName s_PlayerWalking(L"s_PlayerWalking", FNAME_Intrinsic);
        if (PeerPC->GetStateName() == s_PlayerWalking) {
            if (PeerPC && PeerPC->bStopInput) {
                ItemToShare = 0;
                PeerPC->eventGotoStateSafe(JumpState);
            } else {
                ItemToShare = GetItemToShare();
            }
            if (ItemToShare) {
                ItemToShare->eventProcessUseItem();
                PeerPC->eventGotoStateSafe(JumpState);
            }
        }
    } else {
        AECoopPlayerController *Peer = (AECoopPlayerController *)PeerPC;
        if (Peer->Interaction->IsA(AECoopShareEquipment::StaticClass())
                && ((AECoopShareEquipment *)Peer->Interaction)->ItemToShare)
            ((AECoopPlayerController *)instigator)->eventAcquireObject(
                ((AECoopShareEquipment *)Peer->Interaction)->ItemToShare);
    }
}

// AECoopShareEquipment::PostInteract: overrides the function of AEInteractObject. Nobody holds a
// shared item any more.
void AECoopShareEquipment::PostInteract(AController *instigator)
{
    ((AECoopPlayerController *)instigator)->bCloseInteractionPending = 0;
    AEInteractObject::PostInteract(instigator);
    for (INT i = 0; i < ((AEchelonGameInfo *)Level->Game)->pPlayerList.Num(); i++) {
        if (((AEchelonGameInfo *)Level->Game)->pPlayerList(i)
            && ((AEchelonGameInfo *)Level->Game)->pPlayerList(i)->Interaction
            && ((AEchelonGameInfo *)Level->Game)->pPlayerList(i)->Interaction->IsA(
                AECoopShareEquipment::StaticClass()))
            ((AECoopShareEquipment *)((AEchelonGameInfo *)Level->Game)->pPlayerList(
                i)->Interaction)->ItemToShare = 0;
    }
}
