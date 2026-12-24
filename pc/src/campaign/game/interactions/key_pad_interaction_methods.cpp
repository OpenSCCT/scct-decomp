// key_pad_interaction_methods.cpp -- AEKeyPadInteraction: the player types the code of a door
#include "../../actor/level_infos.h"
#include "../../core/app_text.h"
#include "../../engine/input_key.h"
#include "../../level/check_result.h"
#include "../../level/primitive.h"
#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/base_door.h"
#include "../objects/key_button.h"
#include "../objects/key_pad.h"
#include "../objects/swinging_door.h"
#include "../pawn/echelon_pawn.h"
#include "../player/coop_player_controller.h"
#include "key_pad_interaction.h"

// AEKeyPadInteraction::IsAvailable: overrides the function of AEInteractObject. The key pad is idle
// and has power, and its door is not open.
UBOOL AEKeyPadInteraction::IsAvailable()
{
    AEKeyPad *KeyPad = (AEKeyPad *)Owner;
    if (KeyPad && (!KeyPad->LinkedDoor || !KeyPad->LinkedDoor->eStatus)) {
        static FName s_Idle(L"s_Idle", FNAME_Intrinsic);
        if (KeyPad->HasPower() && KeyPad->GetStateName() == s_Idle
                && AEInteractObject::IsAvailable())
            return 1;
    }
    return 0;
}

// AEKeyPadInteraction::FindButtonAtCursorPos: the number of the key under the cursor, or -1.
INT AEKeyPadInteraction::FindButtonAtCursorPos()
{
    APlayerController *PC = (APlayerController *)InteractionController;
    FVector End = PC->ViewportWorldLoc + (PC->ViewportWorldLoc - PC->ViewportCameraLoc) * 200.0f;
    for (INT i = 0; i < MyKeyPad->KeyButtons.Num(); i++) {
        AEKeyButton *Button = MyKeyPad->KeyButtons(i);
        FCheckResult Hit(1.0f);
        if (!((UPrimitive *)Button->StaticMesh)->LineCheck(Hit, Button, End, PC->ViewportWorldLoc,
                FVector(0, 0, 0), 0x20000)
            && Hit.Actor == Button)
            return i;
    }
    return -1;
}

// AEKeyPadInteraction::InitInteract: overrides the function of AEInteractObject. Action 99 hacks
// the key pad.
void AEKeyPadInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AEPlayerController *EPC = (AEPlayerController *)instigator;
    if (actionIdx == 99) {
        if (EPC->bIsPlayer) {
            AEchelonLevelInfo *EchelonLevel = (AEchelonLevelInfo *)Level;
            if (EchelonLevel->bMultiplayerMap) {
                AECoopPlayerController *CoopPC = Cast<AECoopPlayerController>(EPC);
                if (CoopPC)
                    CoopPC->SecondInteraction = this;
                bLock = 1;
            }
            EchelonLevel->GetHackingInstance(EPC, MyKeyPad, 0);
            return;
        }
    } else if (EPC->bIsPlayer) {
        AEKeyPad *HighRes = (AEKeyPad *)EPC->GetHandledObject(EOBJTYPE_Keypad,
            AEKeyPad::StaticClass());
        HighRes->HighResFromLowRes(MyKeyPad, this);
        MyKeyPad = HighRes;
        PopObject = HighRes;
    }

    AEPopObjectInteraction::InitInteract(EPC, actionIdx);
    if (EPC->bIsPlayer)
        eventLockOwner(1);
    static FName s_KeyPadInteract(L"s_KeyPadInteract", FNAME_Intrinsic);
    eventActorGotoState(EPC, s_KeyPadInteract, NAME_None);
}

// AEKeyPadInteraction::PostInteract: overrides the function of AEInteractObject. The player leaves
// the key pad.
void AEKeyPadInteraction::PostInteract(AController *instigator)
{
    if (Level->bMultiplayerMap) {
        AECoopPlayerController *CoopPC = Cast<AECoopPlayerController>(instigator);
        if (CoopPC)
            CoopPC->SecondInteraction = 0;
        bLock = 0;
    }
    if (MyKeyPad->LinkedLowRes) {
        AEKeyPad *HighRes = MyKeyPad;
        HighRes->Interaction = 0;
        MyKeyPad = HighRes->LinkedLowRes;
    }
    AEPopObjectInteraction::PostInteract(instigator);
}

// AEKeyPadInteraction::GetValidKey: the number of the key that types the next digit of the code, or
// -1.
INT AEKeyPadInteraction::GetValidKey()
{
    INT Typed = MyKeyPad->InputedCode.Len();
    for (INT i = 0; i < MyKeyPad->KeyButtons.Num(); i++) {
        if (MyKeyPad->KeyButtons(i)->value == *MyKeyPad->AccessCode.Mid(Typed, 1))
            return i;
    }
    return -1;
}

// AEKeyPadInteraction::KeyEvent: overrides the function of AEInteractObject. The player chooses a
// key and pushes it.
UBOOL AEKeyPadInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
    UBOOL bAuto)
{
    UBOOL bResult = AEPopObjectInteraction::KeyEvent(key, action, delta, iKey, bAuto);
    FString Key = key;
    if (bAuto) {
        action = IST_Press;
        Key = L"Interaction";
        MyKeyPad->SelectedButton = GetValidKey();
        if (MyKeyPad->SelectedButton == -1)
            return bResult;
    }

    static FName s_Use(L"s_Use", FNAME_Intrinsic);
    if (MyKeyPad->GetStateName() == s_Use) {
        if (action == IST_Axis) {
            if (iKey == IK_MouseX || iKey == IK_MouseY) {
                INT Button = FindButtonAtCursorPos();
                if (Button >= 0 && Button < 12)
                    MyKeyPad->SelectedButton = Button;
                else
                    MyKeyPad->SelectedButton = -1;
                MyKeyPad->GlowSelected();
            }
        } else if (action == IST_Press) {
            if (iKey == IK_LeftMouse) {
                INT Button = FindButtonAtCursorPos();
                if (Button >= 0 && Button < 12) {
                    MyKeyPad->SelectedButton = Button;
                    MyKeyPad->GlowSelected();
                    MyKeyPad->KeyPushed();
                    return 1;
                }
            } else if (iKey >= IK_NumPad0 && iKey <= IK_NumPad9) {
                INT Digit = iKey - IK_NumPad0;
                MyKeyPad->SelectedButton = Digit ? Digit - 1 : 10;
                MyKeyPad->GlowSelected();
                MyKeyPad->KeyPushed();
                return 1;
            } else if (iKey == IK_GreyStar || iKey == IK_Backspace || iKey == IK_Delete) {
                MyKeyPad->SelectedButton = 9;
                MyKeyPad->GlowSelected();
                MyKeyPad->KeyPushed();
                return 1;
            } else if (iKey == IK_NumPadPeriod) {
                MyKeyPad->SelectedButton = 11;
                MyKeyPad->GlowSelected();
                MyKeyPad->KeyPushed();
                return 1;
            } else if (Key == L"AnalogUp" || Key == L"MoveForward") {
                if (MyKeyPad->SelectedButton > 2)
                    MyKeyPad->SelectedButton -= 3;
            } else if (Key == L"AnalogDown" || Key == L"MoveBackward") {
                if (MyKeyPad->SelectedButton < 9)
                    MyKeyPad->SelectedButton += 3;
            } else if (Key == L"AnalogLeft" || Key == L"StrafeLeft") {
                if (MyKeyPad->SelectedButton > 0 && MyKeyPad->SelectedButton % 3)
                    MyKeyPad->SelectedButton--;
            } else if (Key == L"AnalogRight" || Key == L"StrafeRight") {
                if (MyKeyPad->SelectedButton < 11 && (MyKeyPad->SelectedButton + 1) % 3)
                    MyKeyPad->SelectedButton++;
            } else if (Key == L"Interaction") {
                MyKeyPad->KeyPushed();
            }
            MyKeyPad->GlowSelected();
        }
    }
    return bResult;
}
