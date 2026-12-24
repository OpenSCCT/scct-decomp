// pop_object_interaction_methods.cpp -- AEPopObjectInteraction: an object that the player handles
// from close by
#include "../../engine/input_key.h"
#include "../../object/class.h"
#include "../objects/gameplay_object.h"
#include "../player/coop_player_controller.h"
#include "key_pad_interaction.h"
#include "pop_object_interaction.h"

// AEPopObjectInteraction::InitInteract: overrides the function of AEInteractObject. Shows the
// object in front of the camera. Action 123 keeps the view as it is.
void AEPopObjectInteraction::InitInteract(AController *instigator, BYTE actionIdx)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    InteractionController = EPC;
    static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
    if (EPC->GetStateName() == s_CoopHackRopePrimary)
        EPC->SecondInteraction = this;
    else
        EPC->Interaction = this;
    bNoReturnFromState = 0;
    EPC->mouseWheelFactorEnabled = 0;
    if (EPC->bIsPlayer) {
        EPC->ShowHandledObject((eObjectType)PopObjectType, 1, actionIdx == 123);
        PopObject->CustomizeViewPosRot(ViewRelativeLocation, ViewRelativeRotation);
        PopObject->SetBase(EPC);
        PopObject->SetRelativeRotation(ViewRelativeRotation);
        PopObject->SetRelativeLocation(ViewRelativeLocation);
    }
    AEInteractObject::InitInteract(EPC, actionIdx);
}

// AEPopObjectInteraction::PostInteract: overrides the function of AEInteractObject. Hides the
// object.
void AEPopObjectInteraction::PostInteract(AController *instigator)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
    AEInteractObject *&Current =
        EPC->GetStateName() == s_CoopHackRopePrimary ? EPC->SecondInteraction : EPC->Interaction;
    EPC->mouseWheelFactorEnabled = 1;
    if (PopObject && EPC->bIsPlayer && Current == this)
        EPC->ShowHandledObject((eObjectType)PopObjectType, 0, 0);
    static FName s_Idle(L"s_Idle", FNAME_Intrinsic);
    if (PopObject)
        eventActorGotoState(PopObject, s_Idle, NAME_None);
    Current = 0;
    if (EPC->bIsPlayer && !bNoReturnFromState)
        EPC->eventReturnFromInteraction();
    AEInteractObject::PostInteract(EPC);
}

// AEPopObjectInteraction::KeyEvent: overrides the function of AEInteractObject. The escape key and
// the crouch key end the interaction. The digits of a key pad do not.
UBOOL AEPopObjectInteraction::KeyEvent(const FString &key, EInputAction action, FLOAT delta,
    INT iKey, UBOOL bAuto)
{
    UBOOL bResult = 0;
    if (action == IST_Press && iKey == IK_Escape) {
        if (InteractionController)
            PostInteract(InteractionController);
        return 1;
    }
    if (key == L"Duck" && InteractionController) {
        if (IsA(AEKeyPadInteraction::StaticClass()) && iKey >= IK_NumPad0 && iKey <= IK_NumPad9)
            bResult = 0;
        else {
            PostInteract(InteractionController);
            bResult = 1;
        }
    }
    return bResult;
}
