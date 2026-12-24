// elevator_interaction.h -- AEElevatorInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_ELEVATOR_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_ELEVATOR_INTERACTION_H

#include "pop_object_interaction.h"

class AController;
class AEElevatorPanel;
class APawn;
class APlayerController;

// EchelonIngredient.EElevatorInteraction: 0x2f4 bytes, 175 virtual functions
class AEElevatorInteraction : public AEPopObjectInteraction {
public:
    AEElevatorPanel *Panel;

    virtual ~AEElevatorInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    INT FindButtonAtCursorPos();

    DECLARE_LAZY_CLASS_IN(AEElevatorInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_ELEVATOR_INTERACTION_H
