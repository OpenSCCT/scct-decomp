// key_pad_interaction_hanged_methods.cpp -- AEKeyPadInteractionHanged: a key pad that a player on a rope can reach
#include <math.h>
#include "../../actor/level_infos.h"
#include "../../actor/pawns.h"

#include "../../object/class.h"
#include "../mission/echelon_level_info.h"
#include "../objects/key_pad.h"
#include "../player/coop_player_controller.h"
#include "key_pad_interaction_hanged.h"

// AEKeyPadInteractionHanged::InitInteract: overrides the function of AEKeyPadInteraction. Action 99 hacks the key pad.
void AEKeyPadInteractionHanged::InitInteract(AController *instigator, BYTE actionIdx)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    AEInteractObject *PreviousInteraction = EPC->Interaction;
    static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
    static FName s_KeypadStart(L"KeypadStart", FNAME_Intrinsic);
    EPC->SecondInteraction = 0;
    if (actionIdx == 99 && EPC->bIsPlayer) {
        bLock = 1;
        ((AEchelonLevelInfo *)Level)->GetHackingInstance(EPC, MyKeyPad, 0);
        return;
    }

    EPC->SecondInteraction = this;
    InteractionController = EPC;
    if (EPC->bIsPlayer) {
        AEKeyPad *HighRes = (AEKeyPad *)EPC->GetHandledObject(EOBJTYPE_Keypad, AEKeyPad::StaticClass());
        HighRes->HighResFromLowRes(MyKeyPad, this);
        MyKeyPad = HighRes;
        PopObject = HighRes;
    }
    AEPopObjectInteraction::InitInteract(EPC, actionIdx);
    if (EPC->bIsPlayer)
        eventLockOwner(1);
    if (EPC->GetStateName() == s_CoopHackRopePrimary) {
        EPC->Interaction = PreviousInteraction;
        eventActorGotoState(EPC, s_CoopHackRopePrimary, s_KeypadStart);
    } else {
        static FName s_KeyPadInteract(L"s_KeyPadInteract", FNAME_Intrinsic);
        eventActorGotoState(EPC, s_KeyPadInteract, NAME_None);
    }
}

// AEKeyPadInteractionHanged::PostInteract: overrides the function of AEKeyPadInteraction. The player on the rope goes
// on with what he did before.
void AEKeyPadInteractionHanged::PostInteract(AController *instigator)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    bLock = 0;
    if (MyKeyPad->LinkedLowRes) {
        AEKeyPad *HighRes = MyKeyPad;
        HighRes->Interaction = 0;
        MyKeyPad = HighRes->LinkedLowRes;
    }
    if (PopObject && EPC->bIsPlayer && (EPC->Interaction == this || EPC->SecondInteraction == this))
        EPC->ShowHandledObject((eObjectType)PopObjectType, 0, 0);
    static FName s_Idle(L"s_Idle", FNAME_Intrinsic);
    if (PopObject)
        eventActorGotoState(PopObject, s_Idle, NAME_None);

    static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
    static FName s_KeypadStop(L"KeypadStop", FNAME_Intrinsic);
    if (EPC->GetStateName() == s_CoopHackRopePrimary) {
        AEInteractObject::PostInteract(EPC);
        EPC->SecondInteraction = 0;
        eventActorGotoState(EPC, s_CoopHackRopePrimary, s_KeypadStop);
        InteractionController = 0;
        return;
    }
    if (EPC->bIsPlayer)
        EPC->eventReturnFromInteraction();
    EPC->Interaction = 0;
    InteractionController = 0;
}

// AEKeyPadInteractionHanged::IsAvailable: overrides the function of AEKeyPadInteraction. The other player does not use
// the same key pad. A player on the rope hangs at its height.
UBOOL AEKeyPadInteractionHanged::IsAvailable()
{
    if (!InteractionPlayerController)
        return 0;
    APlayerController *Peer = InteractionPlayerController->GetPeerEPC();
    if (!Peer)
        return 0;
    if (Peer->Interaction && Peer->Interaction->IsA(AEKeyPadInteractionHanged::StaticClass())
        && ((AEKeyPadInteractionHanged *)Peer->Interaction)->MyKeyPad == MyKeyPad)
        return 0;
    static FName s_InteractWithObject(L"s_InteractWithObject", FNAME_Intrinsic);
    if (Peer->GetStateName() == s_InteractWithObject)
        return 0;
    static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
    if (InteractionPlayerController->GetStateName() == s_CoopHackRopePrimary) {
        FLOAT Height = fabs(InteractionPlayerController->Pawn->Location.Z - Location.Z);
        if (Height > 45.0f && Height < 55.0f)
            return AEKeyPadInteraction::IsAvailable();
        return 0;
    }
    return AEKeyPadInteraction::IsAvailable();
}
