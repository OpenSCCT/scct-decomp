// cryo_tank_interaction.h -- AECryoTankInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_CRYO_TANK_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_CRYO_TANK_INTERACTION_H

#include "pop_object_interaction.h"

class AController;
class AECryoTank;
class AECryoTankSide;
class AEGameplayObject;
class APawn;
class APlayerController;

enum eCryoTankLetter {
    eCryo_A,
    eCryo_B,
};

// EchelonIngredient.ECryoTankInteraction: 0x300 bytes, 175 virtual functions
class AECryoTankInteraction : public AEPopObjectInteraction {
public:
    AECryoTank *MainCryoTank;
    AEGameplayObject *CryoConsole;
    BYTE CryoLetter;  // eCryoTankLetter
    AECryoTankSide *PlayerCryoSide;

    virtual ~AECryoTankInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    DECLARE_LAZY_CLASS_IN(AECryoTankInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_CRYO_TANK_INTERACTION_H
