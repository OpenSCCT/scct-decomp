// hacking_interaction_methods.cpp -- AEHackingInteraction: the player breaks into a computer or a lock
#include "../../core/app_text.h"
#include "../../engine/input_key.h"
#include "../../level/check_result.h"
#include "../../level/primitive.h"
#include "../../object/class.h"
#include "../objects/computer_system.h"
#include "../objects/hacking_gameplay.h"
#include "../player/echelon_player_controller.h"
#include "hacking_interaction.h"

// AEHackingInteraction::Interact: overrides the function of AEInteractObject.
void AEHackingInteraction::Interact(AController *instigator)
{
    AEInteractObject::Interact(instigator);
}

// AEHackingInteraction::PostInteract: overrides the function of AEInteractObject. The hacked object is free again. A
// computer goes on with its own interaction.
void AEHackingInteraction::PostInteract(AController *instigator)
{
    static FName s_Computer(L"s_Computer", FNAME_Intrinsic);
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    FName StateName = EPC->GetStateName();
    if (HackingGameplay && HackingGameplay->bActive)
        HackingGameplay->SetHackingResult(HCKRES_Aborted, 0);
    EPC->VirtualSlot184(0x25, 0, 0);
    if (HackingGameplay && HackingGameplay->HackedObject && HackingGameplay->HackedObject->Interaction)
        HackingGameplay->HackedObject->Interaction->bLock = 0;
    if (bNoReturnFromState)
        EPC->bInTransition = 0;
    if (HackingGameplay->HackedObject->IsA(AEComputerSystem::StaticClass()) && HackingGameplay
        && HackingGameplay->HackedObject && HackingGameplay->HackedObject->Interaction) {
        bNoReturnFromState = 1;
        AEPopObjectInteraction::PostInteract(EPC);
        InteractionController = 0;
        HackingGameplay->HackedObject->Interaction->InitInteract(EPC, 255);
        return;
    }
    AEPopObjectInteraction::PostInteract(EPC);
}

// AEHackingInteraction::FindBoxIPAtCursorPos: the number of the digit under the cursor in the box, or -1.
INT AEHackingInteraction::FindBoxIPAtCursorPos()
{
    APlayerController *PC = (APlayerController *)InteractionController;
    FVector End = PC->ViewportWorldLoc + (PC->ViewportWorldLoc - PC->ViewportCameraLoc) * 200.0f;
    for (INT i = 0; i < HackingGameplay->BitSet.ip.IpNumbers.Num(); i++) {
        AEGameplayObject *Digit = HackingGameplay->BitSet.ip.IpNumbers(i);
        FCheckResult Hit(1.0f);
        if (Digit
            && !((UPrimitive *)Digit->StaticMesh)->LineCheck(Hit, Digit, End, PC->ViewportWorldLoc, FVector(0, 0, 0),
                0x20000)
            && Hit.Actor == Digit)
            return i;
    }
    return -1;
}

// AEHackingInteraction::FindScannedIPAtCursorPos: the number of the scanned address under the cursor, or -1.
INT AEHackingInteraction::FindScannedIPAtCursorPos()
{
    APlayerController *PC = (APlayerController *)InteractionController;
    FVector End = PC->ViewportWorldLoc + (PC->ViewportWorldLoc - PC->ViewportCameraLoc) * 200.0f;
    for (INT i = 0; i < HackingGameplay->HackingPassBits.Num(); i++) {
        FstHackingPassBit *Bit = &HackingGameplay->HackingPassBits(i);
        if (Bit) {
            for (INT j = 0; j < Bit->ip.IpNumbers.Num(); j++) {
                AEGameplayObject *Digit = Bit->ip.IpNumbers(j);
                if (Digit) {
                    FCheckResult Hit(1.0f);
                    if (!((UPrimitive *)Digit->StaticMesh)->LineCheck(Hit, Digit, End, PC->ViewportWorldLoc,
                            FVector(0, 0, 0), 0x20000)
                        && Hit.Actor == Digit)
                        return i;
                }
            }
        }
    }
    return -1;
}

// AEHackingInteraction::InitInteract: overrides the function of AEInteractObject. The view changes to the hacking
// device.
void AEHackingInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    AEPopObjectInteraction::InitInteract(EPC, actionIdx);
    static FName s_EEV(L"s_EEV", FNAME_Intrinsic);
    static FName s_Computer(L"s_Computer", FNAME_Intrinsic);
    static FName s_InteractWithObject(L"s_InteractWithObject", FNAME_Intrinsic);
    static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
    FName StateName = EPC->GetStateName();
    if (StateName == s_EEV) {
        EPC->VirtualSlot184(8, 0, 0);
        EPC->eventRestoreView(ePlayerView_EEV);
    } else if (StateName == s_Computer) {
        EPC->VirtualSlot184(8, 0, 0);
    } else if (StateName == s_CoopHackRopePrimary) {
        bNoReturnFromState = 1;
        EPC->bInTransition = 1;
        EPC->VirtualSlot184(8, 0, 0);
    } else {
        eventActorGotoState(EPC, s_InteractWithObject, NAME_None);
    }
    EPC->VirtualSlot184(0x25, 1, 0);
    EPC->bViewBlurred = 1;
}

// AEHackingInteraction::KeyEvent: overrides the function of AEInteractObject. The keys and the mouse choose a scanned
// address and a digit.
UBOOL AEHackingInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey, UBOOL bAuto)
{
    UBOOL bHandled = 0;
    if (action == IST_Axis) {
        if (iKey == IK_MouseX || iKey == IK_MouseY) {
            INT Index = FindBoxIPAtCursorPos();
            if (Index != -1) {
                HackingGameplay->iSelectedBit = Index;
                HackingGameplay->UpdateBitsetBox(0);
            } else {
                Index = FindScannedIPAtCursorPos();
                if (Index != -1 && !HackingGameplay->HackingPassBits(Index).bEliminated) {
                    HackingGameplay->iSelectedPassBit = Index;
                    HackingGameplay->UpdateScannedIP(0);
                }
            }
        }
    } else if (action == IST_Press) {
        if (iKey == IK_Escape) {
            HackingGameplay->SetHackingResult(HCKRES_Aborted, 1);
            bHandled = 1;
        }
    } else if (action == IST_Release) {
        if (key == L"AnalogUp" || key == L"MoveForward")
            HackingGameplay->GetNewSelection(1);
        else if (key == L"AnalogDown" || key == L"MoveBackward")
            HackingGameplay->GetNewSelection(0);
        if (key == L"AnalogLeft" || key == L"StrafeLeft") {
            HackingGameplay->GetNewBit(1);
        } else if (key == L"AnalogRight" || key == L"StrafeRight") {
            HackingGameplay->GetNewBit(0);
        } else if (key == L"Scope") {
            HackingGameplay->LockBit();
            bHandled = 1;
        } else if (key == L"Interaction") {
            HackingGameplay->SetHackingResult(HCKRES_ChosenPassBit, 1);
            bHandled = 1;
        } else if (key == L"Duck") {
            HackingGameplay->SetHackingResult(HCKRES_Aborted, 1);
        } else if (iKey == IK_LeftMouse) {
            if (FindBoxIPAtCursorPos() != -1) {
                HackingGameplay->LockBit();
                bHandled = 1;
            } else {
                INT Index = FindScannedIPAtCursorPos();
                if (Index != -1 && !HackingGameplay->HackingPassBits(Index).bEliminated)
                    HackingGameplay->SetHackingResult(HCKRES_ChosenPassBit, 1);
                bHandled = 1;
            }
        }
    }

    if (InteractionController) {
        static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
        FName StateName = InteractionController->GetStateName();
        if (StateName == s_CoopHackRopePrimary)
            return bHandled || AEPopObjectInteraction::KeyEvent(key, action, delta, 0, 0);
    }
    if (!bHandled && !AEPopObjectInteraction::KeyEvent(key, action, delta, iKey, bAuto))
        return 0;
    return 1;}
