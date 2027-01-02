// coop_rpl_btm_finish.h -- AECoopRplBtmFinish
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_RPL_BTM_FINISH_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_RPL_BTM_FINISH_H

#include "coop_interact_object.h"

class AController;

// Echelon.ECoopRplBtmFinish: 0x2e8 bytes, 176 virtual functions
class AECoopRplBtmFinish : public AECoopInteractObject {
public:

    virtual ~AECoopRplBtmFinish() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual UBOOL IsValidCoopInteraction();

    DECLARE_LAZY_CLASS_IN(AECoopRplBtmFinish, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_RPL_BTM_FINISH_H
