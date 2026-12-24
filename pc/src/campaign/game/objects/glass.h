// glass.h -- AEGlass
#ifndef CAMPAIGN_GAME_OBJECTS_GLASS_H
#define CAMPAIGN_GAME_OBJECTS_GLASS_H

#include "gameplay_object.h"

class AActor;

// EchelonIngredient.EGlass: 0x400 bytes, 180 virtual functions
class AEGlass : public AEGameplayObject {
public:
    INT ImpactResistance;

    virtual ~AEGlass() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void NotifyBump(AActor *Other, INT Pill);
    virtual FLOAT GetOpeningFactor(UBOOL DontCheckOther = 0);

    DECLARE_LAZY_CLASS_IN(AEGlass, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_GLASS_H
