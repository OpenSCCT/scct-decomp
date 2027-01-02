// coop_rappel_bottom.cpp -- AECoopRplBtmInit and AECoopRplBtmFinish: the two ends of climbing a partner's rope
// The names are those of the virtual functions of AActor and AEInteractObject.

#include "../player/echelon_player_controller.h"
#include "coop_rpl_btm_finish.h"
#include "coop_rpl_btm_init.h"
#include "interaction_manager.h"

// AECoopRplBtmInit::PostBeginPlay (0x2fed10) -- gives the interaction its kind and the room in which it is offered.
void AECoopRplBtmInit::PostBeginPlay()
{
    AECoopInteractObject::PostBeginPlay();
    InteractionID = 6;
    SetCollisionSize(50, 10, 0);
}

// AECoopRplBtmInit::Interact (0x2fed60) -- once the climb begins nobody can leave it.
void AECoopRplBtmInit::Interact(AController *instigator)
{
    ((AEPlayerController *)instigator)->IManager->removeInteractionObj(CoopExitInteraction);
    AEInteractObject::Interact(instigator);
}

// AECoopRplBtmInit::PostInteract (0x2fed90) -- takes the way out back as well when the interaction ends.
void AECoopRplBtmInit::PostInteract(AController *instigator)
{
    ((AEPlayerController *)instigator)->IManager->removeInteractionObj(CoopExitInteraction);
    AEInteractObject::PostInteract(instigator);
}

// AECoopRplBtmFinish::PostBeginPlay (0x2fedd0) -- gives the interaction its kind and the room in which it is offered.
void AECoopRplBtmFinish::PostBeginPlay()
{
    AECoopInteractObject::PostBeginPlay();
    InteractionID = 6;
    SetCollisionSize(50, 10, 0);
}
