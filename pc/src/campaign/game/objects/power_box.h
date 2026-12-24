// power_box.h -- AEPowerBox
#ifndef CAMPAIGN_GAME_OBJECTS_POWER_BOX_H
#define CAMPAIGN_GAME_OBJECTS_POWER_BOX_H

#include "gameplay_object.h"

class AEGameplayObject;
class APawn;

// Echelon.EPowerBox: 0x40c bytes, 180 virtual functions
class AEPowerBox : public AEGameplayObject {
public:
    TArrayNoInit<AEGameplayObject *> PoweredObjects;
    DWORD bPowered : 1;

    virtual ~AEPowerBox() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL HasPower();

    void SwitchPower(UBOOL bOn, APawn *pawnInstigator);

    // Functions that scripts call.
    void execSwitchPower(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEPowerBox, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_POWER_BOX_H
