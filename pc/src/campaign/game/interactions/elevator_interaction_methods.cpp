// elevator_interaction_methods.cpp -- AEElevatorInteraction: the player pushes a button of a lift
#include "../../core/app_text.h"
#include "../../engine/input_key.h"
#include "../../level/check_result.h"
#include "../../level/primitive.h"
#include "../../object/class.h"
#include "../objects/elevator_panel.h"
#include "../objects/key_button.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "elevator_interaction.h"

// AEElevatorInteraction::PostInteract: overrides the function of AEInteractObject.
void AEElevatorInteraction::PostInteract(AController *instigator)
{
    AEPopObjectInteraction::PostInteract(instigator);
}

// AEElevatorInteraction::FindButtonAtCursorPos: the number of the button under the cursor, or -1.
INT AEElevatorInteraction::FindButtonAtCursorPos()
{
    APlayerController *PC = (APlayerController *)InteractionController;
    FVector End = PC->ViewportWorldLoc + (PC->ViewportWorldLoc - PC->ViewportCameraLoc) * 2000.0f;
    for (INT i = 0; i < Panel->LinkedHighRes->KeyButtons.Num(); i++) {
        AEKeyButton *Button = Panel->LinkedHighRes->KeyButtons(i);
        FCheckResult Hit(1.0f);
        if (!((UPrimitive *)Button->StaticMesh)->LineCheck(Hit, Button, End, PC->ViewportWorldLoc,
                FVector(0, 0, 0), 0x20000)
            && Hit.Actor == Button)
            return i;
    }
    return -1;
}

// AEElevatorInteraction::InitInteract: overrides the function of AEInteractObject. Nothing happens
// without power.
void AEElevatorInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    Panel = Cast<AEElevatorPanel>(Owner);
    if (Panel->HasPower()) {
        AEElevatorPanel *HighRes = (AEElevatorPanel *)EPC->GetHandledObject(EOBJTYPE_Elevator,
            AEElevatorPanel::StaticClass());
        Panel->LinkHighRes(HighRes);
        PopObject = HighRes;
        AEPopObjectInteraction::InitInteract(EPC, actionIdx);

        static FName s_KeyPadInteract(L"s_KeyPadInteract", FNAME_Intrinsic);
        static FName s_ElevatorInteract(L"s_ElevatorInteract", FNAME_Intrinsic);
        static FName s_Use(L"s_Use", FNAME_Intrinsic);
        if (EPC->bIsPlayer) {
            eventActorGotoState(EPC, s_KeyPadInteract, NAME_None);
            eventActorGotoState(Panel, s_Use, NAME_None);
        } else {
            eventActorGotoState(EPC, s_ElevatorInteract, NAME_None);
        }
    } else if (EPC->bIsPlayer) {
        EPC->eventReturnFromInteraction();
    }
}

// AEElevatorInteraction::GetDescription: overrides the function of AEInteractObject.
void AEElevatorInteraction::GetDescription(TArray<FstInteractionInfo> &actions,
    APlayerController *epc)
{
    AddAction(actions, Localize(L"Interaction", L"Elevator", L"Localization\\HUD", 0, 0, 1));
}

// AEElevatorInteraction::KeyEvent: overrides the function of AEInteractObject. The player chooses a
// button and pushes it. A script call goes up as long as there is a floor above.
UBOOL AEElevatorInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta,
    INT iKey, UBOOL bAuto)
{
    UBOOL bResult = AEPopObjectInteraction::KeyEvent(key, action, delta, iKey, bAuto);
    FString Key = key;
    if (bAuto) {
        Key = L"Interaction";
        action = IST_Press;
        if (Panel->SelectedFloor < Panel->Floors.Num() - 1)
            Panel->SelectedButton = 2;
        else
            Panel->SelectedButton = 1;
    }

    if (action == IST_Axis) {
        if (iKey == IK_MouseX || iKey == IK_MouseY) {
            INT Button = FindButtonAtCursorPos();
            if (Button >= 0 && Button < Panel->KeyButtons.Num()) {
                Panel->SelectedButton = Button;
                Panel->GlowSelected();
            }
        }
    } else if (action == IST_Press) {
        if (iKey == IK_LeftMouse) {
            INT Button = FindButtonAtCursorPos();
            if (Button >= 0 && Button < Panel->KeyButtons.Num()) {
                Panel->SelectedButton = Button;
                Panel->GlowSelected();
                Panel->KeyPushed();
                return 1;
            }
        } else if (Key == L"AnalogUp" || Key == L"MoveForward") {
            if (Panel->SelectedButton > 0)
                Panel->SelectedButton--;
        } else if (Key == L"AnalogDown" || Key == L"MoveBackward") {
            if (Panel->SelectedButton < Panel->KeyButtons.Num() - 1)
                Panel->SelectedButton++;
        } else if (Key == L"AnalogLeft" || Key == L"StrafeLeft") {
        } else if (Key == L"AnalogRight" || Key == L"StrafeRight") {
        } else if (Key == L"Interaction") {
            Panel->KeyPushed();
        }
        Panel->GlowSelected();
    }
    return bResult;
}

// AEElevatorInteraction::SetInteractLocation: overrides the function of AEInteractObject. The
// player stands before the panel, a little to its side, and looks at it.
void AEElevatorInteraction::SetInteractLocation(APawn *interactPawn)
{
    AEPawn *InteractEPawn = (AEPawn *)interactPawn;
    FCoords Coords = GMath.UnitCoords / Owner->Rotation;
    FVector MovePos = Owner->Location;
    MovePos -= InteractEPawn->CollisionRadius * 0.5f * Coords.YAxis;
    MovePos += InteractEPawn->CollisionRadius * 1.25 * Coords.XAxis;
    MovePos.Z = InteractEPawn->bIsPlayerPawn ? InteractEPawn->Location.Z : Owner->Location.Z;
    InteractEPawn->m_locationStart = InteractEPawn->Location;
    InteractEPawn->m_orientationStart = InteractEPawn->Rotation;
    InteractEPawn->m_locationEnd = MovePos;
    InteractEPawn->m_orientationEnd = (-Coords.XAxis).Rotation();
}
