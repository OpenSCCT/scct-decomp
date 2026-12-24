// coop_retinal_scanner_int_methods.cpp -- AECoopRetinalScannerInt: a retinal scanner that two players can use
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"
#include "../../core/app_text.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/hacking_gameplay.h"
#include "../objects/retinal_scanner.h"
#include "../pawn/echelon_pawn.h"
#include "../player/coop_player_controller.h"
#include "coop_alt_comm_sync.h"
#include "coop_retinal_scanner_int.h"
#include "hacking_interaction.h"

// AECoopRetinalScannerInt::PostBeginPlay: overrides the function of AEInteractObject.
void AECoopRetinalScannerInt::PostBeginPlay()
{
    AECoopInteractObject::PostBeginPlay();
    InteractionID = 7;
    SyncInteraction = 1;
}

// AECoopRetinalScannerInt::IsValidCoopInteraction: overrides the function of AEInteractObject. The victim opens it.
UBOOL AECoopRetinalScannerInt::IsValidCoopInteraction()
{
    if (!InteractionPlayerController)
        return 0;
    AERetinalScanner *OwnScanner = (AERetinalScanner *)Owner;
    OwnScanner->eventIsGranted((AEPawn *)((AEPlayerController *)InteractionPlayerController)->m_AttackTarget->Controller->Pawn, 0);
    if (OwnScanner->RequiredClass)
        return OwnScanner->GrantedByRequiredPawn;
    return 1;
}

// AECoopRetinalScannerInt::InitInteract: overrides the function of AEInteractObject. Over the net two players without
// headsets agree first. Action 99 hacks the scanner.
void AECoopRetinalScannerInt::InitInteract(AController *instigator, BYTE actionIdx)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    if (!Scanner)
        Scanner = (AERetinalScanner *)Owner;
    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    UBOOL bGrabbing = EPC->GetStateName() == s_Grab;
    static UBOOL s_bHeadsetPresent = XLevel->GetLevelInfo()->HeadsetPresent();
    EPC->Interaction = this;
    if (XLevel->Engine->bMultiplayer && XLevel->Engine->bOnline && !s_bHeadsetPresent && !Synched && bGrabbing) {
        EPC->AltCommSyncInteraction->HostInteraction = this;
        EPC->AltCommSyncInteraction->InitInteract(EPC, actionIdx);
        return;
    }
    if (actionIdx == 99 && EPC->bIsPlayer) {
        ((AEchelonLevelInfo *)Level)->GetHackingInstance(EPC, Scanner, 0);
        return;
    }

    AEInteractObject::InitInteract(EPC, actionIdx);
    static FName s_UseCoop(L"s_UseCoop", FNAME_Intrinsic);
    static FName s_RetinalScan(L"RetinalScan", FNAME_Intrinsic);
    static FName s_RetinalScanner(L"s_RetinalScanner", FNAME_Intrinsic);
    static FName s_coopSyncAction(L"s_coopSyncAction", FNAME_Intrinsic);
    eventActorGotoState(Scanner, s_UseCoop, NAME_None);
    if (EPC->GetStateName() == s_coopSyncAction)
        eventActorGotoState(EPC, s_coopSyncAction, s_RetinalScan);
    else if (bGrabbing)
        eventActorGotoState(EPC, s_Grab, s_RetinalScan);
    else
        eventActorGotoState(EPC, s_RetinalScanner, NAME_None);
}

// AECoopRetinalScannerInt::Interact: overrides the function of AEInteractObject. The scanner reads the eye.
void AECoopRetinalScannerInt::Interact(AController *instigator)
{
    static FName s_Grabbed(L"s_Grabbed", FNAME_Intrinsic);
    if (!instigator->bIsPlayer) {
        if (instigator->GetStateName() == s_Grabbed)
            Owner->eventTrigger(this, instigator->Pawn, NAME_None);
        Scanner->eventValidateCoopUser(instigator->Pawn, IsMaster);
    }
    AEInteractObject::Interact(instigator);
}

// AECoopRetinalScannerInt::GetDescription: overrides the function of AEInteractObject.
void AECoopRetinalScannerInt::GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc)
{
    if (!Scanner) {
        Scanner = (AERetinalScanner *)Owner;
        if (!Scanner) {
            AddAction(actions, FString(L"ERROR"));
            return;
        }
    }
    static FName s_coopSyncAction(L"s_coopSyncAction", FNAME_Intrinsic);
    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    UBOOL bGrabbing = epc->GetStateName() == s_Grab;
    static UBOOL s_bHeadsetPresent = XLevel->GetLevelInfo()->HeadsetPresent();
    if (XLevel->Engine->bMultiplayer && XLevel->Engine->bOnline && !s_bHeadsetPresent && !Synched) {
        if (bGrabbing) {
            ((AECoopPlayerController *)epc)->AltCommSyncInteraction->GetDescription(actions, epc);
            return;
        }
    } else if (bGrabbing) {
        AddAction(actions, Localize(L"Interaction", L"RetScan", L"Localization\\HUD", 0, 0, 1));
        return;
    }
    if (Scanner->eHackingLevel)
        AddAction(actions, Localize(L"Interaction", L"RetScanHack", L"Localization\\HUD", 0, 0, 1), 99);
}

// AECoopRetinalScannerInt::IsAvailable: overrides the function of AEInteractObject. The other player does not use the
// same scanner.
UBOOL AECoopRetinalScannerInt::IsAvailable()
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)InteractionPlayerController;
    if (!EPC)
        return 0;
    if (!Scanner)
        Scanner = Cast<AERetinalScanner>(Owner);
    AECoopPlayerController *Peer = (AECoopPlayerController *)EPC->GetPeerEPC();
    if (!Peer)
        return 0;
    if (Peer->Interaction && Peer->Interaction->IsA(AECoopRetinalScannerInt::StaticClass())
        && ((AECoopRetinalScannerInt *)Peer->Interaction)->Scanner == Scanner)
        return 0;
    if (Peer->Interaction && Peer->Interaction->IsA(AEHackingInteraction::StaticClass())
        && ((AEHackingInteraction *)Peer->Interaction)->HackingGameplay->HackedObject == Scanner)
        return 0;

    static FName s_Grab(L"s_Grab", FNAME_Intrinsic);
    static FName s_coopSyncAction(L"s_coopSyncAction", FNAME_Intrinsic);
    static UBOOL s_bHeadsetPresent = XLevel->GetLevelInfo()->HeadsetPresent();
    if (XLevel->Engine->bMultiplayer && XLevel->Engine->bOnline && !s_bHeadsetPresent && !Synched
        && EPC->GetStateName() == s_Grab) {
        if (Peer->SecondInteraction && Peer->SecondInteraction->IsA(AECoopAltCommSync::StaticClass())
            && Peer->AltCommSyncInteraction->HostInteraction == this)
            return 0;
        if (EPC->GetStateName() != s_coopSyncAction) {
            EPC->AltCommSyncInteraction->InteractionPlayerController = EPC;
            return EPC->AltCommSyncInteraction->IsAvailable();
        }
    }
    return 1;
}
