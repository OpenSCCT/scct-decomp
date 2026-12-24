// cryo_blood_vial.h -- AECryoBloodVial
#ifndef CAMPAIGN_GAME_OBJECTS_CRYO_BLOOD_VIAL_H
#define CAMPAIGN_GAME_OBJECTS_CRYO_BLOOD_VIAL_H

#include "inventory_item.h"

// EchelonIngredient.ECryoBloodVial: 0x42c bytes, 180 virtual functions
class AECryoBloodVial : public AEInventoryItem {
public:
    BYTE eMonkeyBloodType;  // eBloodType

    virtual ~AECryoBloodVial() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AECryoBloodVial, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CRYO_BLOOD_VIAL_H
