// look_at_object.h -- AELookAtObject
#ifndef CAMPAIGN_GAME_OBJECTS_LOOK_AT_OBJECT_H
#define CAMPAIGN_GAME_OBJECTS_LOOK_AT_OBJECT_H

#include "gameplay_object.h"

class AActor;

// Echelon.ELookAtObject: 0x424 bytes, 180 virtual functions
class AELookAtObject : public AEGameplayObject {
public:
    AActor *lookAtActor;
    FVector scaleAngle;
    FRangeVector clampAngle;

    virtual ~AELookAtObject() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostEditChange();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    DECLARE_LAZY_CLASS_IN(AELookAtObject, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_LOOK_AT_OBJECT_H
