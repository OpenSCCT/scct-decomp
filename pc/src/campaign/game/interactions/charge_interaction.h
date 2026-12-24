// charge_interaction.h -- AEChargeInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_CHARGE_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_CHARGE_INTERACTION_H

#include "objective_interaction.h"

class UClass;
class AController;
class AEPlaceableCharge;
class AEPlayerController;
class APawn;
class APlayerController;

// EchelonIngredient.EChargeInteraction: 0x300 bytes, 175 virtual functions
class AEChargeInteraction : public AEObjectiveInteraction {
public:
    UClass *ChargeClass;  // class<EchelonIngredient.EPlaceableCharge>
    AEPlaceableCharge *charge;
    DWORD bPlacedOnWall : 1;
    AEPlayerController *PlacedBy;
    DWORD bAllowDetonation : 1;
    DWORD bIrrelevantToAI : 1;
    FLOAT fDetonationMinRange;
    FLOAT fDetonationRange;
    FLOAT fDetonationTimer;
    FLOAT fDetonationMinRadius;
    FLOAT fDetonationMaxRadius;
    FName placePatternID;
    FName placeLabel;

    virtual ~AEChargeInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AEChargeInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_CHARGE_INTERACTION_H
