// crane_interaction_methods.cpp -- AECraneInteraction: the player steers a crane with the stick of
// its controller
#include "../../actor/controllers.h"
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../objects/crane_controller.h"
#include "../objects/crane_controller_stick.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "comm_interaction.h"
#include "crane_interaction.h"

// AECraneInteraction::KeyEvent: overrides the function of AEInteractObject.
UBOOL AECraneInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
    UBOOL bAuto)
{
    return AEPopObjectInteraction::KeyEvent(key, action, delta, iKey, bAuto);
}

// AECraneInteraction::PostInteract: overrides the function of AEInteractObject. The crane stops.
void AECraneInteraction::PostInteract(AController *instigator)
{
    AEPopObjectInteraction::PostInteract(instigator);
    MyController->eventPlayRail(0);
    MyController->eventPlayLilRail(0);
    MyController->eventPlayClaw(0);
    MyController->eState = 0;
    MyController->User->Interaction = 0;
    MyController->User->eventReturnFromInteraction();
    MyController->User = 0;
    MyController = 0;
    if (PeerCommunication) {
        if (PeerCommunication->Communicator)
            PeerCommunication->PostInteract((AController *)PeerCommunication->Communicator);
        PeerCommunication->SetCollision(0);
    }
}

// AECraneInteraction::InitInteract: overrides the function of AEInteractObject. The other player
// can talk to this one meanwhile.
void AECraneInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    if (!MyController)
        MyController = Cast<AECraneController>(Owner);
    MyController->User = EPC;
    MyController->eState = 1;
    MyController->Stick = (AECraneControllerStick *)EPC->GetHandledObject(EOBJTYPE_Crane,
        AECraneControllerStick::StaticClass());
    MyController->Stick->LinkToController(MyController, EPC);
    PopObject = MyController->Stick;
    AEPopObjectInteraction::InitInteract(EPC, actionIdx);

    AEPlayerController *Peer = (AEPlayerController *)EPC->GetPeerEPC();
    AEPawn *PeerPawn = Peer ? Peer->EPawn : 0;
    if (PeerPawn) {
        if (!PeerCommunication)
            PeerCommunication = (AECommInteraction *)XLevel->SpawnActor(
                AECommInteraction::StaticClass(), NAME_None,
                Location, Rotation, 0, 0, 0, PeerPawn);
        PeerCommunication->SetOwner(PeerPawn);
        PeerCommunication->SetBase(PeerPawn);
        PeerCommunication->SetRelativeLocation(GDefaultVector);
        PeerCommunication->SetRelativeRotation(FRotator(0, 0, 0));
        PeerCommunication->SetCollision(1);
    }
    static FName s_InteractWithObject(L"s_InteractWithObject", FNAME_Intrinsic);
    eventActorGotoState(MyController->User, s_InteractWithObject, NAME_None);
}

// AECraneInteraction::GetDescription: overrides the function of AEInteractObject.
void AECraneInteraction::GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"Crane", L"Localization\\HUD", 0, 0, 1));
}
