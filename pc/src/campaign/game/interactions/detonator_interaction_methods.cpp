// detonator_interaction_methods.cpp -- AEDetonatorInteraction: the player opens a detonator and
// cuts one of its wires
#include "../../core/app_text.h"
#include "../../actor/level_infos.h"
#include "../../object/class.h"
#include "../objects/detonator.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "detonator_interaction.h"

// AEDetonatorInteraction::InitInteract: overrides the function of AEInteractObject. Shows the
// detonator from close by.
void AEDetonatorInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    Detonator = Cast<AEDetonator>(Owner);
    Detonator->Defuser = EPC;
    AEDetonator *HighRes = (AEDetonator *)EPC->GetHandledObject(EOBJTYPE_Detonator,
        AEDetonator::StaticClass());
    Detonator->LinkHighRes(HighRes);
    PopObject = HighRes;
    EPC->eventAltComCancel(0);
    AEPopObjectInteraction::InitInteract(instigator, actionIdx);

    static FName s_KeyPadInteract(L"s_KeyPadInteract", FNAME_Intrinsic);
    static FName s_Use(L"s_Use", FNAME_Intrinsic);
    eventActorGotoState(EPC, s_KeyPadInteract, NAME_None);
    eventActorGotoState(Detonator, s_Use, NAME_None);
}

// AEDetonatorInteraction::PostInteract: overrides the function of AEInteractObject. The player lets
// go.
void AEDetonatorInteraction::PostInteract(AController *instigator)
{
    AEPopObjectInteraction::PostInteract(instigator);
    if (Detonator && Detonator->LinkedHighRes) {
        Detonator->LinkedHighRes->Interaction = 0;
        Detonator->LinkedHighRes = 0;
    }
    if (Detonator->eState < DETSTATE_Defused && Detonator->Defuser) {
        Detonator->Defuser->eventAltComCancel(1);
        static FName s_Idle(L"s_Idle", FNAME_Intrinsic);
        eventActorGotoState(Detonator, s_Idle, NAME_None);
    }
    if (Detonator)
        Detonator->Defuser = 0;
}

// AEDetonatorInteraction::KeyEvent: overrides the function of AEInteractObject. Chooses a wire and
// cuts it. In a co-op game both players must be ready.
UBOOL AEDetonatorInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta,
    INT iKey, UBOOL bAuto)
{
    UBOOL bResult = AEPopObjectInteraction::KeyEvent(key, action, delta, iKey, bAuto);
    if (Detonator && action == IST_Press) {
        if (key == L"AnalogUp" || key == L"MoveForward") {
        } else if (key == L"AnalogDown" || key == L"MoveBackward") {
        } else if (key == L"AnalogLeft" || key == L"StrafeLeft") {
            Detonator->SelectWire(0);
        } else if (key == L"AnalogRight" || key == L"StrafeRight") {
            Detonator->SelectWire(1);
        } else if (key == L"Interaction") {
            if (!Detonator->Defuser->Level->HeadsetPresent()) {
                UBOOL bPeerReady =
                    ((AEPlayerController *)Detonator->Defuser->GetPeerEPC())->bAltComReady;
                if (!Detonator->Defuser->bAltComReady
                        && Detonator->iSelectedWire == Detonator->iChosenWire)
                    Detonator->Defuser->eventAltComReady(!bPeerReady);
                if (Detonator->Defuser->bAltComReady && bPeerReady) {
                    Detonator->Defuser->eventPlayAltComGo();
                    Detonator->PendingCut();
                    Detonator->LinkedDetonator->PendingCut();
                }
            } else {
                Detonator->PendingCut();
            }
        }
    }
    return bResult;
}

// AEDetonatorInteraction::GetDescription: overrides the function of AEInteractObject.
void AEDetonatorInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"Defuse", L"Localization\\HUD", 0, 0, 1));
}
