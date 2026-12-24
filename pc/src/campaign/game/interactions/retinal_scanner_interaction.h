// retinal_scanner_interaction.h -- AERetinalScannerInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_RETINAL_SCANNER_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_RETINAL_SCANNER_INTERACTION_H

#include "interact_object.h"

class AController;
class AERetinalScanner;
class APawn;
class APlayerController;

// EchelonIngredient.ERetinalScannerInteraction: 0x2cc bytes, 175 virtual functions
class AERetinalScannerInteraction : public AEInteractObject {
public:
    AERetinalScanner *Scanner;

    virtual ~AERetinalScannerInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    void GetScanner();

    DECLARE_LAZY_CLASS_IN(AERetinalScannerInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_RETINAL_SCANNER_INTERACTION_H
