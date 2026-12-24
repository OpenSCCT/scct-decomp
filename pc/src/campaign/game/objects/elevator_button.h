// elevator_button.h -- AEElevatorButton
#ifndef CAMPAIGN_GAME_OBJECTS_ELEVATOR_BUTTON_H
#define CAMPAIGN_GAME_OBJECTS_ELEVATOR_BUTTON_H

#include "gameplay_object.h"

class AEElevatorPanel;
class AEKeyButton;
class UMaterial;
class UTexture;

// EchelonIngredient.EElevatorButton: 0x408 bytes, 180 virtual functions
class AEElevatorButton : public AEGameplayObject {
public:
    AEElevatorPanel *ControllerPanel;
    AEKeyButton *Button;
    UMaterial *selMaterial;

    virtual ~AEElevatorButton() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits = 0);

    DECLARE_LAZY_CLASS_IN(AEElevatorButton, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_ELEVATOR_BUTTON_H
