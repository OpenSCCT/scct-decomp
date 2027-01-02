// computer_image.h -- UComputerImage
#ifndef CAMPAIGN_GAME_OBJECTS_COMPUTER_IMAGE_H
#define CAMPAIGN_GAME_OBJECTS_COMPUTER_IMAGE_H

#include "computer_access_component.h"

class AEPlayerController;
class UMaterial;

// EchelonIngredient.ComputerImage: 0x74 bytes, 28 virtual functions
class UComputerImage : public UComputerAccessComponent {
public:
    TArrayNoInit<UMaterial *> Images;
    INT ImageIdx;

    virtual ~UComputerImage() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Access(AEPlayerController *epc);

    DECLARE_LAZY_CLASS_IN(UComputerImage, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_COMPUTER_IMAGE_H
