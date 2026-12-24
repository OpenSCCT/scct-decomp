// pickup_interaction_methods.cpp -- AEPickupInteraction: the player picks an object up
#include "../../core/app_text.h"
#include "../../object/class.h"
#include "../mission/inventory.h"
#include "../objects/inventory_item.h"
#include "../pawn/echelon_pawn.h"
#include "../player/coop_player_controller.h"
#include "pickup_interaction.h"

// AEPickupInteraction::PostInteract: overrides the function of AEInteractObject. Without room for
// the object the player takes the item in hand that he held before.
void AEPickupInteraction::PostInteract(AController *instigator)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    AEInteractObject::PostInteract(EPC);
    if (EPC->bIsPlayer) {
        if (!EPC->EPawn->HandItem) {
            EPC->AdjustHandItem();
            return;
        }
        static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
        if (EPC->GetStateName() == s_CoopHackRopePrimary)
            EPC->SecondInteraction = 0;
        else
            EPC->Interaction = 0;
        if (EPC->EPawn->HandItem == Owner) {
            Owner->SetCollision(1);
            if (((AEGameplayObject *)Owner)->eventNotifyPickup(EPC)) {
                if (PreviousItemClass != NAME_None) {
                    EPC->EPawn->HandItem = 0;
                    EPC->AdjustHandItem();
                    EPC->EPawn->FullInventory->SetSelectedItem(
                        EPC->EPawn->FullInventory->GetItemByClass(PreviousItemClass));
                } else {
                    EPC->eventChangeHandObject(0, 0);
                }
            }
        }
    }
}

// AEPickupInteraction::IsAvailable: overrides the function of AEInteractObject. A full inventory
// takes no more items.
UBOOL AEPickupInteraction::IsAvailable()
{
    AEInventoryItem *Item = Cast<AEInventoryItem>(Owner);
    if (Item && !((AEPawn *)InteractionPlayerController->Pawn)->FullInventory->CanAddItem(Item))
        return 0;
    return AEInteractObject::IsAvailable();
}

// AEPickupInteraction::InitInteract: overrides the function of AEInteractObject. The height of the
// object chooses the animation.
void AEPickupInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    AEInteractObject::InitInteract(EPC, actionIdx);
    if (EPC->bIsPlayer) {
        AEInventoryItem *Item = Cast<AEInventoryItem>(Owner);
        if (Item && !EPC->EPawn->FullInventory->CanAddItem(Item)) {
            EPC->eventReturnFromInteraction();
            return;
        }

        FLOAT Height = Owner->Location.Z - EPC->EPawn->Location.Z;
        static FName s_PickupHigh(L"PickupHigh", FNAME_Intrinsic);
        static FName s_PickupHighToCrouch(L"PickupHighToCrouch", FNAME_Intrinsic);
        static FName s_PickupHighToStand(L"PickupHighToStand", FNAME_Intrinsic);
        static FName s_PickupLow(L"PickupLow", FNAME_Intrinsic);
        static FName s_PickUp(L"s_PickUp", FNAME_Intrinsic);
        static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
        if (EPC->EPawn->bIsCrouched) {
            if (Height < EPC->EPawn->CollisionHeight * -0.6f)
                EPC->JumpLabel = s_PickupLow;
            else if (Height > EPC->EPawn->CollisionHeight * 0.6)
                EPC->JumpLabel = s_PickupHighToStand;
            else
                EPC->JumpLabel = s_PickupHigh;
        } else {
            if (Height < EPC->EPawn->CollisionHeight * -0.6f)
                EPC->JumpLabel = s_PickupLow;
            else if (Height > 0.0f)
                EPC->JumpLabel = s_PickupHigh;
            else
                EPC->JumpLabel = s_PickupHighToCrouch;
        }

        Owner->SetCollision(0);
        if (EPC->GetStateName() == s_CoopHackRopePrimary) {
            EPC->SecondInteraction = this;
            Interact(EPC);
            PostInteract(EPC);
        } else {
            EPC->Interaction = this;
            eventActorGotoState(EPC, s_PickUp, NAME_None);
        }
    }
}

// AEPickupInteraction::Interact: overrides the function of AEInteractObject. The object comes into
// the hand.
void AEPickupInteraction::Interact(AController *instigator)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    AEInteractObject::Interact(EPC);
    AEGameplayObject *Object = (AEGameplayObject *)Owner;
    Object->eventTrigger(this, EPC->Pawn, NAME_None);
    if (EPC->bIsPlayer) {
        Object->eventNotifyPrePickup(EPC);
        AEInventoryItem *Item = EPC->EPawn->FullInventory->GetSelectedItem();
        if (Item)
            PreviousItemClass = Item->GetClass()->GetFName();
        EPC->eventChangeHandObject(Object, !Object->IsA(AEInventoryItem::StaticClass()));
    }
}

// AEPickupInteraction::SetInteractLocation: overrides the function of AEInteractObject. The player
// stands before the item and looks at it.
void AEPickupInteraction::SetInteractLocation(APawn *interactPawn)
{
    AEPawn *InteractEPawn = (AEPawn *)interactPawn;
    FVector ItemLocation = Owner->Location;
    ItemLocation.Z = InteractEPawn->Location.Z;
    FRotator Direction = (ItemLocation - InteractEPawn->Location).Rotation();
    FCoords Coords = GMath.UnitCoords / Direction;
    FVector MovePos = Owner->Location;
    MovePos -= InteractEPawn->CollisionRadius * Coords.XAxis;
    MovePos.Z = InteractEPawn->Location.Z;
    InteractEPawn->m_locationStart = InteractEPawn->Location;
    InteractEPawn->m_orientationStart = InteractEPawn->Rotation;
    InteractEPawn->m_locationEnd = MovePos;
    InteractEPawn->m_orientationEnd.Yaw = Direction.Yaw;
    InteractEPawn->m_orientationEnd.Pitch = 0;
    InteractEPawn->m_orientationEnd.Roll = 0;
}

// AEPickupInteraction::GetDescription: overrides the function of AEInteractObject. Names the
// object.
void AEPickupInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    FString Description;
    FString Pickup;
    FString Name;
    Pickup = Localize(L"Interaction", L"Pickup", L"Localization\\HUD", 0, 0, 1);
    if (Owner->IsA(AEInventoryItem::StaticClass())) {
        FString Key(*((AEInventoryItem *)Owner)->ItemName);
        Name = Localize(*Key.Caps(), L"NameShort", L"Localization\\Equipments", 0, 0, 1);
    } else if (Owner->bIsGamePlayObject)
        Name = Localize(L"GameplayObject", *((AEGameplayObject *)Owner)->ObjectName,
            L"Localization\\HUD", 0, 0, 1);
    else
        Name = Owner->GetClass()->GetName();
    Description = FString::Printf(L"%s %s", *Pickup, *Name);
    AddAction(actions, Description);
}
