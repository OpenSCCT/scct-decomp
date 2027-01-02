// computer_trigger.h -- UComputerTrigger
#ifndef CAMPAIGN_GAME_OBJECTS_COMPUTER_TRIGGER_H
#define CAMPAIGN_GAME_OBJECTS_COMPUTER_TRIGGER_H

#include "computer_access_component.h"

class AActor;
class AEPlayerController;

// EchelonIngredient.ComputerTrigger: 0x74 bytes, 28 virtual functions
class UComputerTrigger : public UComputerAccessComponent {
public:
    TArrayNoInit<AActor *> TriggeredActors;
    FName TriggeredEvent;

    virtual ~UComputerTrigger() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Access(AEPlayerController *epc);

    DECLARE_LAZY_CLASS_IN(UComputerTrigger, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_COMPUTER_TRIGGER_H
