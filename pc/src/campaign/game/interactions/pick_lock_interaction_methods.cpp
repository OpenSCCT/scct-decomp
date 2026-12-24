// pick_lock_interaction_methods.cpp -- AEPickLockInteraction: picks a lock
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../objects/dual_lock.h"
#include "../objects/hand_cuffs.h"
#include "../objects/knob.h"
#include "../objects/swinging_door.h"
#include "../objects/trap_mover.h"
#include "../pawn/echelon_pawn.h"
#include "pick_lock_interaction.h"

// AEPickLockInteraction::execshittyInterInitInteract: script native. Starts the interaction for a
// character.
void AEPickLockInteraction::execshittyInterInitInteract(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AController, Instigator);
    P_FINISH;
    InitInteract(Instigator, 0);
}

// AEPickLockInteraction::SetInteractLocation: overrides the function of AEInteractObject. The
// player stands before the handle of the door and turns to the lock. A trap or handcuffs know the
// place.
void AEPickLockInteraction::SetInteractLocation(APawn *interactPawn)
{
    if (PickedDoor) {
        AEPawn *InteractEPawn = (AEPawn *)interactPawn;
        FCoords Coords = GMath.UnitCoords / PickedDoor->handle->Rotation;
        UBOOL bFront = PickedDoor->GetLocationSide(InteractEPawn->Location) == eSide_Front;
        if (!bFront)
            Coords.YAxis = -Coords.YAxis;
        FVector MovePos = PickedDoor->handle->Location;
        MovePos -= InteractEPawn->CollisionRadius * 1.2f * Coords.YAxis;
        MovePos -= InteractEPawn->CollisionRadius * 0.8f * Coords.XAxis;
        MovePos.Z = InteractEPawn->Location.Z;
        InteractEPawn->m_locationStart = InteractEPawn->Location;
        InteractEPawn->m_orientationStart = InteractEPawn->Rotation;
        InteractEPawn->m_locationEnd = MovePos;
        if (bFront)
            InteractEPawn->m_orientationEnd = Coords.YAxis.Rotation() - FRotator(0, 7000, 0);
        else
            InteractEPawn->m_orientationEnd = Coords.YAxis.Rotation() + FRotator(0, 7000, 0);
    } else if (PickedTrap) {
        PickedTrap->Interaction->SetInteractLocation(interactPawn);
    } else if (PickedDualLock) {
        PickedDualLock->Interaction->SetInteractLocation(interactPawn);
    }
}

// AEPickLockInteraction::InitInteract: overrides the function of AEPopObjectInteraction. Runs once.
void AEPickLockInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    if (!bHasBeenInitInteracted) {
        bHasBeenInitInteracted = 1;
        AEPopObjectInteraction::InitInteract(instigator, actionIdx);
    }
}

// AEPickLockInteraction::Interact: overrides the function of AEInteractObject. The lock is picked.
void AEPickLockInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    if (PickedDoor)
        PickedDoor->Unlock();
    else if (PickedTrap)
        PickedTrap->Locked = 0;
    else if (PickedCuffs)
        PickedCuffs->Interaction->Interact(instigator);
    else if (PickedDualLock)
        PickedDualLock->Interaction->Interact(instigator);
}

// AEPickLockInteraction::PostInteract: overrides the function of AEPopObjectInteraction. The door or
// the trap can be used again.
void AEPickLockInteraction::PostInteract(AController *instigator)
{
    AEPopObjectInteraction::PostInteract(instigator);
    if (PickedDoor) {
        if (PickedDoor->handle && PickedDoor->handle->Interaction)
            PickedDoor->handle->Interaction->bLock = 0;
        PickedDoor = 0;
    }
    if (PickedTrap) {
        if (PickedTrap->Interaction)
            PickedTrap->Interaction->bLock = 0;
        PickedTrap = 0;
    }
    PickedCuffs = 0;
    PickedDualLock = 0;
    bHasBeenInitInteracted = 0;
}
