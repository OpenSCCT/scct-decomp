// telemetric_lock_interaction.h -- AETelemetricLockInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_TELEMETRIC_LOCK_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_TELEMETRIC_LOCK_INTERACTION_H

#include "interact_object.h"

class AController;
class AEDualLock;
class AEPlayerController;
class AETelemetricDevice;
class APawn;
class APlayerController;

// EchelonIngredient.ETelemetricLockInteraction: 0x2d4 bytes, 175 virtual functions
class AETelemetricLockInteraction : public AEInteractObject {
public:
    AEPlayerController *EPC;
    AEDualLock *LockedDevice;
    AETelemetricDevice *TelemetricDevice;

    virtual ~AETelemetricLockInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AETelemetricLockInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_TELEMETRIC_LOCK_INTERACTION_H
