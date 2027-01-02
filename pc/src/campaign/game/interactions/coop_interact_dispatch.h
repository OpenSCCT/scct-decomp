// coop_interact_dispatch.h -- AECoopInteractDispatch
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_DISPATCH_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_DISPATCH_H

#include "interact_object.h"
#include "coop_interact_volume.h"

class AController;
class AECoopInteractObject;
class AECoopInteractVolume;
class AECoopPlayerController;

// Echelon.ECoopInteractDispatch: 0x2d4 bytes, 175 virtual functions
class AECoopInteractDispatch : public AEInteractObject {
public:
    AECoopInteractVolume *CoopVolume;
    AECoopInteractObject *InteractionObject;
    DWORD dispatched : 1;

    virtual ~AECoopInteractDispatch() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void InitInteract(AController *instigator, BYTE actionIdx);

    void SpawnInteraction(_CoopInteraction action, AECoopPlayerController *instigator);

    // Functions that scripts call.
    void execSpawnInteraction(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AECoopInteractDispatch, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_INTERACT_DISPATCH_H
