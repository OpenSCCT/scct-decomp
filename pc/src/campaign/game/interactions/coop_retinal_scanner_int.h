// coop_retinal_scanner_int.h -- AECoopRetinalScannerInt
#ifndef CAMPAIGN_GAME_INTERACTIONS_COOP_RETINAL_SCANNER_INT_H
#define CAMPAIGN_GAME_INTERACTIONS_COOP_RETINAL_SCANNER_INT_H

#include "coop_interact_object.h"

class AController;
class AERetinalScanner;
class APlayerController;

// EchelonIngredient.ECoopRetinalScannerInt: 0x2ec bytes, 176 virtual functions
class AECoopRetinalScannerInt : public AECoopInteractObject {
public:
    AERetinalScanner *Scanner;

    virtual ~AECoopRetinalScannerInt() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual UBOOL IsValidCoopInteraction();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);

    DECLARE_LAZY_CLASS_IN(AECoopRetinalScannerInt, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COOP_RETINAL_SCANNER_INT_H
