// coop_revive.h -- AECoopRevive
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_REVIVE_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_REVIVE_H

#include "coop_interact_object.h"

class AController;
class APlayerController;

// Echelon.ECoopRevive: 0x2ec bytes, 176 virtual functions
class AECoopRevive : public AECoopInteractObject {
public:
    DWORD bReviveTimerRunning : 1;

    virtual ~AECoopRevive() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual UBOOL IsValidCoopInteraction();

    DECLARE_LAZY_CLASS_IN(AECoopRevive, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_REVIVE_H
