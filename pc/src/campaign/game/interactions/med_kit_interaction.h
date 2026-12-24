// med_kit_interaction.h -- AEMedKitInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_MED_KIT_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_MED_KIT_INTERACTION_H

#include "interact_object.h"

class AController;
class AEGameplayObject;
class AEMedKit;
class AEPlayerController;
class APawn;
class APlayerController;

// EchelonIngredient.EMedKitInteraction: 0x2d4 bytes, 175 virtual functions
class AEMedKitInteraction : public AEInteractObject {
public:
    AEMedKit *MedKit;
    AEGameplayObject *PickedMedicament;
    AEPlayerController *EPC;

    virtual ~AEMedKitInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    DECLARE_LAZY_CLASS_IN(AEMedKitInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_MED_KIT_INTERACTION_H
