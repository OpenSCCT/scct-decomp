// coop_interact_dispatch_start.cpp -- AECoopInteractDispatch::InitInteract
// The name is that of the virtual function of AEInteractObject.

#include "../../object/class.h"
#include "../player/coop_player_controller.h"
#include "coop_hack_rope.h"
#include "coop_interact_dispatch.h"
#include "coop_interact_volume.h"
#include "coop_rpl_btm_init.h"
#include "coop_teammate_shoulders.h"

// AECoopInteractDispatch::InitInteract (0x302580) -- starts what the volume offers to two players. When the partner has
// started it already the player joins him, otherwise the interaction is made here.
void AECoopInteractDispatch::InitInteract(AController *instigator, BYTE actionIdx)
{
    AECoopPlayerController *EPC = (AECoopPlayerController *)instigator;
    APlayerController *Peer = EPC->GetPeerEPC();
    _CoopInteraction Action = (_CoopInteraction)CoopVolume->CoopInteraction;
    if (!InteractionObject) {
        switch (CoopVolume->CoopInteraction) {
        case DualRappellingUpStart:
            if (Peer->Interaction && Peer->Interaction->IsA(AECoopRplBtmInit::StaticClass()))
                Action = DualRappellingUpFinish;
        case DualRappellingUpFinish:
            SpawnInteraction(Action, EPC);
            if (InteractionObject && Action == DualRappellingUpStart)
                ((AECoopRplBtmInit *)InteractionObject)->fLength = CoopVolume->RopeLength;
            break;
        case HangoverWithRope:
            if (Peer->Interaction && Peer->Interaction->IsA(AECoopHackRope::StaticClass()))
                InteractionObject = (AECoopInteractObject *)Peer->Interaction;
            else {
                SpawnInteraction(Action, EPC);
                if (InteractionObject)
                    ((AECoopHackRope *)InteractionObject)->fLength = CoopVolume->RopeLength;
            }
            break;
        case ClimbOnTeammateShoulders:
            if (Peer->Interaction && Peer->Interaction->IsA(AECoopTeammateShoulders::StaticClass()))
                InteractionObject = (AECoopInteractObject *)Peer->Interaction;
            else
                SpawnInteraction(Action, EPC);
            break;
        }
        if (InteractionObject) {
            instigator->Interaction = InteractionObject;
            InteractionObject->InitInteract(instigator, actionIdx);
            dispatched = 1;
        }
    }
    AEInteractObject::InitInteract(instigator, actionIdx);
}
