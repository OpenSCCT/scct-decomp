// door_opener.h -- AEDoorOpener
#ifndef CAMPAIGN_GAME_OBJECTS_DOOR_OPENER_H
#define CAMPAIGN_GAME_OBJECTS_DOOR_OPENER_H

#include "gameplay_object.h"

class AActor;
class AEBaseDoor;
class APawn;

// Echelon.EDoorOpener: 0x414 bytes, 182 virtual functions
class AEDoorOpener : public AEGameplayObject {
public:
    TArrayNoInit<AActor *> TriggeredObjects;
    TArrayNoInit<AEBaseDoor *> LinkedActors;

    virtual ~AEDoorOpener() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void CheckForErrors();

    // New virtual functions, with their slots.
    virtual void AssignedTo(AEBaseDoor *door) {}  // 180
    virtual void DoorClosed();  // 181

    void LinkActor(AEBaseDoor *linkedActor);
    AEDoorOpener *GetLinkedOpener(AEDoorOpener *opener, const INT idx = 0);
    void ToggleInteraction(UBOOL b);
    void TriggerLinkedActors(APawn *pawn);
    void TriggerObjects(APawn *pawn, const UBOOL &b);

    // Functions that scripts call.
    void execTriggerLinkedActors(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEDoorOpener, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_DOOR_OPENER_H
