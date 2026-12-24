// volume_trigger.h -- AEVolumeTrigger
#ifndef CAMPAIGN_GAME_OBJECTS_VOLUME_TRIGGER_H
#define CAMPAIGN_GAME_OBJECTS_VOLUME_TRIGGER_H

#include "../../actor/triggers.h"

class AActor;

// Echelon.EVolumeTrigger: 0x300 bytes, 166 virtual functions
class AEVolumeTrigger : public ATrigger {
public:
    AActor *AssociatedActor;
    DWORD bLiquid : 1;
    DWORD bFlammable : 1;
    INT iDirtynessFactor;
    FLOAT fSpeedThreshold;
    FName TriggerEventID;
    DWORD bForwardTouchingEvent : 1;

    virtual ~AEVolumeTrigger() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEVolumeTrigger, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_VOLUME_TRIGGER_H
