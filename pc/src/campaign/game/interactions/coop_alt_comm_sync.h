// coop_alt_comm_sync.h -- AECoopAltCommSync
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_ALT_COMM_SYNC_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_ALT_COMM_SYNC_H

#include "interact_object.h"

class AEInteractObject;
class AController;
class AECoopInteractObject;
class APlayerController;

// Echelon.ECoopAltCommSync: 0x2d0 bytes, 175 virtual functions
class AECoopAltCommSync : public AEInteractObject {
public:
    AEInteractObject *CoopExitInteraction;
    AECoopInteractObject *HostInteraction;

    virtual ~AECoopAltCommSync() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);

    DECLARE_LAZY_CLASS_IN(AECoopAltCommSync, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_ALT_COMM_SYNC_H
