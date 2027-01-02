// coop_rpl_btm_init.h -- AECoopRplBtmInit
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_RPL_BTM_INIT_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_RPL_BTM_INIT_H

#include "coop_interact_object.h"

class AController;
class AEInteractObject;
class AERapelRopeActor;
class APlayerController;

// Echelon.ECoopRplBtmInit: 0x300 bytes, 176 virtual functions
class AECoopRplBtmInit : public AECoopInteractObject {
public:
    AERapelRopeActor *Rope;
    AEInteractObject *CoopExitInteraction;
    FLOAT fRight;
    FLOAT fLeft;
    DWORD fromTop : 1;
    FLOAT fLength;

    virtual ~AECoopRplBtmInit() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual UBOOL IsValidCoopInteraction();

    DECLARE_LAZY_CLASS_IN(AECoopRplBtmInit, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_RPL_BTM_INIT_H
