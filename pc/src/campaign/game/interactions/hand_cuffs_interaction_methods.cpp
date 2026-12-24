// hand_cuffs_interaction_methods.cpp -- AEHandCuffsInteraction: the player opens handcuffs with his lock picks
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../objects/pick_lock_system.h"
#include "../objects/swinging_door.h"
#include "../player/echelon_player_controller.h"
#include "hand_cuffs_interaction.h"

// AEHandCuffsInteraction::Interact: overrides the function of AEInteractObject. The cuffs are open.
void AEHandCuffsInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    Owner->Interaction = 0;
    XLevel->DestroyActor(this);
}

// AEHandCuffsInteraction::PostBeginPlay: overrides the function of AEInteractObject. Loads the class of the lock.
void AEHandCuffsInteraction::PostBeginPlay()
{
    AEInteractObject::PostBeginPlay();
    LoadObject<AEGameplayObject>(0, L"EchelonIngredient.EPickLockSystem", 0, 1, 0);
}

// AEHandCuffsInteraction::InitInteract: overrides the function of AEInteractObject. Shows the lock.
void AEHandCuffsInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    AEInteractObject::InitInteract(instigator, actionIdx);
    AEPickLockSystem *LockSystem =
        (AEPickLockSystem *)EPC->GetHandledObject(EOBJTYPE_Lockpick, AEPickLockSystem::StaticClass());
    LockSystem->Init(EPC, Owner, ((AESwingingDoor *)Owner)->PickLockSetting, eSide_None);
    EPC->Interaction->InitInteract(EPC, 123);
}

// AEHandCuffsInteraction::GetDescription: overrides the function of AEInteractObject.
void AEHandCuffsInteraction::GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"Cuffs", L"Localization\\HUD", 0, 0, 1));
}

// AEHandCuffsInteraction::PostInteract: overrides the function of AEInteractObject. The player walks again.
void AEHandCuffsInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    instigator->Interaction = 0;
    static FName s_PlayerWalking(L"s_PlayerWalking", FNAME_Intrinsic);
    eventActorGotoState(instigator, s_PlayerWalking, NAME_None);
}
