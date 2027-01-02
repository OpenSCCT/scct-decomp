// computer_object_control.h -- UComputerObjectControl
#ifndef CAMPAIGN_GAME_OBJECTS_COMPUTER_OBJECT_CONTROL_H
#define CAMPAIGN_GAME_OBJECTS_COMPUTER_OBJECT_CONTROL_H

#include "computer_access_component.h"

class AActor;
class AEBaseCam;
class AEPlayerController;

// EchelonIngredient.ComputerObjectControl: 0x74 bytes, 28 virtual functions
class UComputerObjectControl : public UComputerAccessComponent {
public:
    TArrayNoInit<AEBaseCam *> Cameras;
    INT CameraIdx;

    virtual ~UComputerObjectControl() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Access(AEPlayerController *epc);
    virtual UBOOL Exit(AEPlayerController *epc);
    virtual void CheckForErrors(AActor *owner, INT i);

    DECLARE_LAZY_CLASS_IN(UComputerObjectControl, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_COMPUTER_OBJECT_CONTROL_H
