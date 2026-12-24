// knob.h -- AEKnob
#ifndef CAMPAIGN_GAME_OBJECTS_KNOB_H
#define CAMPAIGN_GAME_OBJECTS_KNOB_H

#include "door_opener.h"

// EchelonIngredient.EKnob: 0x414 bytes, 182 virtual functions
class AEKnob : public AEDoorOpener {
public:

    virtual ~AEKnob() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEKnob, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_KNOB_H
