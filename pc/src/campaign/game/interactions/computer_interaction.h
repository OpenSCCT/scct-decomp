// computer_interaction.h -- AEComputerInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_COMPUTER_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_COMPUTER_INTERACTION_H

#include "interact_object.h"

class AController;
class AEComputerSystem;
class AEPlayerController;
class APawn;
class APlayerController;

enum eComputerActions {
    COMPACT_Boot,
    COMPACT_Shutdown,
    COMPACT_Use,
};

// EchelonIngredient.EComputerInteraction: 0x2d4 bytes, 175 virtual functions
class AEComputerInteraction : public AEInteractObject {
public:
    AEPlayerController *EPC;
    AEComputerSystem *Computer;
    BYTE MyActionType;  // eComputerActions

    virtual ~AEComputerInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    DECLARE_LAZY_CLASS_IN(AEComputerInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COMPUTER_INTERACTION_H
