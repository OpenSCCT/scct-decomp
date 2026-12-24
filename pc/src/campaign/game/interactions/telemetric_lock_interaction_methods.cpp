// telemetric_lock_interaction_methods.cpp -- AETelemetricLockInteraction: two locks that are picked
// at the same time
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../objects/dual_lock.h"
#include "../objects/pick_lock_system.h"
#include "../objects/telemetric_device.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "telemetric_lock_interaction.h"

// AETelemetricLockInteraction::Interact: overrides the function of AEInteractObject. The device
// sits on the lock, or the lock is open.
void AETelemetricLockInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    if (LockedDevice->eType == eTELELOCK_Receiver) {
        EPC->EPawn->HandItem = 0;
        TelemetricDevice->SetLocation(LockedDevice->Location);
        TelemetricDevice->SetRotation(LockedDevice->Rotation);
        TelemetricDevice->SetBase(LockedDevice);
    } else {
        LockedDevice->SendPattern(GOEV_HackSuccess);
    }
    PostInteract(instigator);
}

// AETelemetricLockInteraction::InitInteract: overrides the function of AEInteractObject. The first
// action places the device, the second one picks the lock.
void AETelemetricLockInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEInteractObject::InitInteract(instigator, actionIdx);
    EPC = (AEPlayerController *)instigator;
    if (!actionIdx) {
        instigator->Interaction = this;
        LockedDevice->eType = eTELELOCK_Receiver;
        if (LockedDevice->LinkedLock)
            LockedDevice->LinkedLock->eType = eTELELOCK_Emitter;
        TelemetricDevice = Cast<AETelemetricDevice>(XLevel->SpawnActor(
            AETelemetricDevice::StaticClass(), NAME_None,
            Location, Rotation, 0, 0, 0, EPC));
        TelemetricDevice->Interaction = this;
        EPC->eventChangeHandObject(TelemetricDevice, 0);
        static FName s_PlaceObject(L"s_PlaceObject", FNAME_Intrinsic);
        static FName s_MoveToWall(L"MoveToWall", FNAME_Intrinsic);
        eventActorGotoState(instigator, s_PlaceObject, s_MoveToWall);
    } else {
        if (!TelemetricDevice) {
            TelemetricDevice = Cast<AETelemetricDevice>(XLevel->SpawnActor(
                AETelemetricDevice::StaticClass(),
                NAME_None, Location, Rotation, 0, 0, 0, instigator));
            TelemetricDevice->SetStaticMesh(TelemetricDevice->FemaleTelemetricMesh);
            TelemetricDevice->SetLocation(LockedDevice->Location);
            TelemetricDevice->SetRotation(LockedDevice->Rotation);
            TelemetricDevice->SetBase(LockedDevice);
        }
        LockedDevice->SendPattern(GOEV_Trigger);
        AEPickLockSystem *LockSystem =
            (AEPickLockSystem *)EPC->GetHandledObject(EOBJTYPE_Lockpick,
                AEPickLockSystem::StaticClass());
        LockSystem->Init(EPC, LockedDevice, LockedDevice->PickLockSetting, 1);
        static FName s_PickLock(L"s_PickLock", FNAME_Intrinsic);
        eventActorGotoState(instigator, s_PickLock, NAME_None);
    }
}

// AETelemetricLockInteraction::GetDescription: overrides the function of AEInteractObject.
void AETelemetricLockInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    if (LockedDevice->eType != eTELELOCK_Emitter)
        AddAction(actions, Localize(L"Interaction", L"TelemetricPlace", L"Localization\\HUD", 0, 0,
            1), 0);
    else
        AddAction(actions, Localize(L"Interaction", L"TelemetricPick", L"Localization\\HUD", 0, 0,
            1), 1);
}
