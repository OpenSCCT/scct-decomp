// retinal_scanner_interaction_methods.cpp -- AERetinalScannerInteraction: the player or his victim
// looks into a scanner
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../core/app_text.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/hacking_gameplay.h"
#include "../objects/retinal_scanner.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "coop_retinal_scanner_int.h"
#include "hacking_interaction.h"
#include "retinal_scanner_interaction.h"

// AERetinalScannerInteraction::InitInteract: overrides the function of AEInteractObject. Action 99
// hacks the scanner.
void AERetinalScannerInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    if (actionIdx == 99 && EPC->bIsPlayer) {
        ((AEchelonLevelInfo *)Level)->GetHackingInstance(EPC, Scanner, 0);
        return;
    }
    AEInteractObject::InitInteract(EPC, actionIdx);
    static FName s_Use(L"s_Use", FNAME_Intrinsic);
    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    static FName s_RetinalScan(L"RetinalScan", FNAME_Intrinsic);
    static FName s_RetinalScanner(L"s_RetinalScanner", FNAME_Intrinsic);
    eventActorGotoState(Scanner, s_Use, NAME_None);
    EPC->Interaction = this;
    if (EPC->GetStateName() == s_Grab)
        eventActorGotoState(EPC, s_Grab, s_RetinalScan);
    else
        eventActorGotoState(EPC, s_RetinalScanner, NAME_None);
}

// AERetinalScannerInteraction::PostInteract: overrides the function of AEInteractObject.
void AERetinalScannerInteraction::PostInteract(AController *instigator)
{
    AEInteractObject::PostInteract(instigator);
    instigator->Interaction = 0;
    static FName s_RetinalEnd(L"RetinalEnd", FNAME_Intrinsic);
    eventActorGotoState(instigator, instigator->GetStateName(), s_RetinalEnd);
}

// AERetinalScannerInteraction::PostBeginPlay: overrides the function of AEInteractObject.
void AERetinalScannerInteraction::PostBeginPlay()
{
    AEInteractObject::PostBeginPlay();
    if (!Scanner)
        Scanner = Cast<AERetinalScanner>(Owner);
}

// AERetinalScannerInteraction::Interact: overrides the function of AEInteractObject. The scanner
// reads the eye.
void AERetinalScannerInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
    if (!Scanner)
        Scanner = Cast<AERetinalScanner>(Owner);
    static FName s_Grabbed(L"s_Grabbed", FNAME_Intrinsic);
    if (!instigator->bIsPlayer && instigator->GetStateName() == s_Grabbed)
        Owner->eventTrigger(this, instigator->Pawn, NAME_None);
    Scanner->eventValidateUser(instigator->Pawn);
}

// AERetinalScannerInteraction::GetDescription: overrides the function of AEInteractObject.
void AERetinalScannerInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    if (InteractionPlayerController->GetStateName() == s_Grab)
        AddAction(actions, Localize(L"Interaction", L"RetScan", L"Localization\\HUD", 0, 0, 1));
    else if (Scanner->eHackingLevel)
        AddAction(actions, Localize(L"Interaction", L"RetScanHack", L"Localization\\HUD", 0, 0, 1),
            99);
}

// AERetinalScannerInteraction::IsAvailable: overrides the function of AEInteractObject. The other
// player does not use the same scanner.
UBOOL AERetinalScannerInteraction::IsAvailable()
{
    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    UBOOL bGrabbing = InteractionPlayerController->GetStateName() == s_Grab;
    if (Level->bMultiplayerMap) {
        APlayerController *Peer = InteractionPlayerController->GetPeerEPC();
        if (Peer) {
            if (Peer->Interaction && Peer->Interaction->IsA(
                    AERetinalScannerInteraction::StaticClass())
                && ((AECoopRetinalScannerInt *)Peer->Interaction)->Scanner == Scanner)
                return 0;
            if (Peer->Interaction && Peer->Interaction->IsA(AEHackingInteraction::StaticClass())
                && ((AEHackingInteraction *)Peer->Interaction)->HackingGameplay->HackedObject
                    == Scanner)
                return 0;
        }
    }
    if (!bGrabbing && !Scanner->eHackingLevel)
        return 0;
    return AEInteractObject::IsAvailable();
}

// AERetinalScannerInteraction::SetInteractLocation: overrides the function of AEInteractObject. The
// character stands before the scanner and looks at it. A player who holds somebody stands back.
void AERetinalScannerInteraction::SetInteractLocation(APawn *interactPawn)
{
    if (!Scanner)
        Scanner = Cast<AERetinalScanner>(Owner);
    FCoords Coords = GMath.UnitCoords / Scanner->Rotation;
    static FName s_RetinalScanner(L"s_RetinalScanner", FNAME_Intrinsic);
    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    FVector MovePos = Scanner->Location;
    MovePos += 15.0f * Coords.XAxis;
    FLOAT Radius;
    if (interactPawn->Controller->GetStateName() == s_RetinalScanner)
        Radius = interactPawn->CollisionRadius;
    else if (interactPawn->Controller->GetStateName() == s_Grab)
        Radius = interactPawn->CollisionRadius * 1.7f;
    else
        Radius = interactPawn->CollisionRadius;
    MovePos += Radius * Coords.XAxis;
    eventAdjustPawnPosition(interactPawn, MovePos);
    if (interactPawn->bIsNPCPawn)
        ((AEPawn *)interactPawn)->m_locationEnd.Z = interactPawn->Location.Z;
    ((AEPawn *)interactPawn)->m_orientationEnd = (-Coords.XAxis).Rotation();
}
