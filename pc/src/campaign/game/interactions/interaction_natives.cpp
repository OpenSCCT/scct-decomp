// interaction_natives.cpp -- script natives of UEInteractionManager and AEInteractObject
#include "global_interaction_manager.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../script/script_frame.h"
#include "../../script/script_params.h"

// AEInteractObject::SetPriority: the priority orders the list of interactions in reach. An object that collides is taken
// out of the world for the change, so that it is touched anew.
void AEInteractObject::SetPriority(const INT &newPriority)
{
    UBOOL bWasColliding = bUseCollision;
    if (bWasColliding)
        SetCollision(0);
    iPriority = newPriority;
    if (bWasColliding)
        SetCollision(1);
}

// AEInteractObject::ResetPlayerInteraction: takes the object off the list of a player, or of the player who uses it.
void AEInteractObject::ResetPlayerInteraction(APawn *player)
{
    if (player && player->bIsPlayerPawn) {
        AController *Controller = player->Controller;
        if (!Controller && InteractionPlayerController)
            Controller = InteractionPlayerController;
        if (Controller) {
            ((APlayerController *)Controller)->IManager->removeInteractionObj(this);
            InteractionPlayerController = 0;
        }
    }
}

// UEInteractionManager::NextInteract: selects the next interaction, or the first one after the last.
bool UEInteractionManager::NextInteract()
{
    if (SelectedInteractions < Interactions.Num() - 1)
        SelectedInteractions++;
    else
        SelectedInteractions = 0;
    return true;
}

// UEInteractionManager::PreviousInteract: selects the interaction before, or the last one before the first.
bool UEInteractionManager::PreviousInteract()
{
    if (SelectedInteractions > 0)
        SelectedInteractions--;
    else
        SelectedInteractions = Interactions.Num() - 1;
    return true;
}

// UEInteractionManager::GetNbInteractions: how many interactions are in reach.
INT UEInteractionManager::GetNbInteractions()
{
    return Interactions.Num();
}

// UEInteractionManager::GetCurrentInteraction: the selected interaction, or none.
AEInteractObject *UEInteractionManager::GetCurrentInteraction()
{
    if (SelectedInteractions >= 0 && SelectedInteractions <= Interactions.Num() - 1)
        return Interactions(SelectedInteractions);
    return 0;
}

// AEInteractObject::execCPPIsAvailable: whether the player can use the object now. The name comes from
// the native table.
void AEInteractObject::execCPPIsAvailable(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = IsAvailable();
}

// AEInteractObject::execSetPriority: the script door to SetPriority. The name comes from the native
// table.
void AEInteractObject::execSetPriority(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(newPriority);
    P_FINISH;

    SetPriority(newPriority);
}

// UEInteractionManager::execIsPresent: whether an interaction of a class is in the list, and which
// one. The name comes from the native table.
void UEInteractionManager::execIsPresent(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, InteractionClass);
    P_GET_OBJECT_REF(AEInteractObject, InteractObj);
    P_FINISH;

    *(UBOOL *)Result = 0;
    for (INT i = 0; i < Interactions.Num(); i++) {
        AEInteractObject *Object = Interactions(i);
        if (Object->GetClass() == InteractionClass) {
            *InteractObj = Object;
            *(UBOOL *)Result = 1;
            break;
        }
    }
}

// UEInteractionManager::execInteract: does nothing. The C++ code interacts itself. The name comes from
// the native table.
void UEInteractionManager::execInteract(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AEInteractObject, Object);
    P_FINISH;
}

// UEInteractionManager::execSelectNextItem: selects the next interaction. The name comes from the
// native table.
void UEInteractionManager::execSelectNextItem(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = NextInteract();
}

// UEInteractionManager::execSelectPreviousItem: selects the interaction before. The name comes from
// the native table.
void UEInteractionManager::execSelectPreviousItem(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(UBOOL *)Result = PreviousInteract();
}

// UEInteractionManager::execGetNbInteractions: how many interactions are in reach. The name comes from
// the native table.
void UEInteractionManager::execGetNbInteractions(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(INT *)Result = GetNbInteractions();
}

// UEInteractionManager::execCPPGetCurrentInteraction: the selected interaction. The name comes from
// the native table.
void UEInteractionManager::execCPPGetCurrentInteraction(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    *(AEInteractObject **)Result = GetCurrentInteraction();
}

// UEInteractionManager::execPostInteract: ends an interaction. The name comes from the native table.
void UEInteractionManager::execPostInteract(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AEInteractObject, Object);
    P_FINISH;

    if (GIM)
        GIM->PostInteract(this, Object);
}

// AEInteractObject::execCPPKeyEvent: a key was pressed during the interaction. The name comes from the
// native table.
void AEInteractObject::execCPPKeyEvent(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Key);
    P_GET_BYTE(Action);
    P_GET_FLOAT(Delta);
    P_GET_INT(iKey);
    P_GET_UBOOL(bAuto);
    P_FINISH;

    *(UBOOL *)Result = KeyEvent(Key, (EInputAction)Action, Delta, iKey, bAuto);
}

// UEInteractionManager::execShowExit: puts the way out in front of the list or takes it off again. The
// name comes from the native table.
void UEInteractionManager::execShowExit(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AEInteractObject, ExitInt);
    P_FINISH;

    if (ExitInt) {
        Interactions.Insert(0);
        Interactions(0) = ExitInt;
    } else
        Interactions.Remove(0);
}

// AEInteractObject::execResetPlayerInteraction: the script door to ResetPlayerInteraction. The name
// comes from the native table.
void AEInteractObject::execResetPlayerInteraction(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(APawn, Pawn);
    P_FINISH;

    ResetPlayerInteraction(Pawn);
}

// UEInteractionManager::execInitInteract: starts an interaction. The name comes from the native table.
void UEInteractionManager::execInitInteract(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AEInteractObject, Object);
    P_FINISH;

    if (GIM)
        GIM->InitInteract(this, Object);
}
