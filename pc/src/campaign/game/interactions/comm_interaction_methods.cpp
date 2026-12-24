// comm_interaction_methods.cpp -- AECommInteraction: the player answers a call on his headset
#include "../../core/app_text.h"
#include "../player/echelon_player_controller.h"
#include "comm_interaction.h"

// AECommInteraction::IsAvailable: overrides the function of AEInteractObject. The player walks, or he talks already.
UBOOL AECommInteraction::IsAvailable()
{
    static FName s_PlayerWalking(L"s_PlayerWalking", FNAME_Intrinsic);
    static FName s_AltComm(L"s_AltComm", FNAME_Intrinsic);
    return InteractionPlayerController->IsInState(Communicator ? s_AltComm : s_PlayerWalking);
}

// AECommInteraction::PostInteract: overrides the function of AEInteractObject.
void AECommInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    instigator->Interaction = 0;
    if (Communicator)
        Communicator->eventReturnFromInteraction();
    Communicator = 0;
}

// AECommInteraction::InitInteract: overrides the function of AEInteractObject. A second call ends the talk.
void AECommInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEInteractObject::InitInteract(instigator, actionIdx);
    if (!Communicator) {
        Communicator = (AEPlayerController *)instigator;
        instigator->Interaction = this;
        static FName s_AltComm(L"s_AltComm", FNAME_Intrinsic);
        eventActorGotoState(instigator, s_AltComm, NAME_None);
    } else {
        PostInteract(instigator);
    }
}

// AECommInteraction::KeyEvent: overrides the function of AEInteractObject. The keys of the player give signs.
UBOOL AECommInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey, UBOOL bAuto)
{
    if (action == IST_Press) {
        if (key == L"MoveForward")
            Communicator->eventPlayAltComMove(1, 0, 0, 0, 0, 0, 0);
        else if (key == L"MoveBackward")
            Communicator->eventPlayAltComMove(0, 1, 0, 0, 0, 0, 0);
        else if (key == L"StrafeLeft")
            Communicator->eventPlayAltComMove(0, 0, 1, 0, 0, 0, 0);
        else if (key == L"StrafeRight")
            Communicator->eventPlayAltComMove(0, 0, 0, 1, 0, 0, 0);
        else if (key == L"Fire")
            Communicator->eventPlayAltComMove(0, 0, 0, 0, 0, 1, 0);
        else if (key == L"AltFire")
            Communicator->eventPlayAltComMove(0, 0, 0, 0, 1, 0, 0);
    } else if (action == IST_Release) {
        if (key == L"Jump" && Communicator->bJump)
            Communicator->eventPlayAltComMove(0, 0, 0, 0, 0, 0, 1);
    }
    return 0;
}

// AECommInteraction::GetDescription: overrides the function of AEInteractObject.
void AECommInteraction::GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc)
{
    if (Communicator)
        AddAction(actions, Localize(L"Interaction", L"Abort", L"Localization\\HUD", 0, 0, 1));
    else
        AddAction(actions, Localize(L"Interaction", L"CryoComm", L"Localization\\HUD", 0, 0, 1));
}
