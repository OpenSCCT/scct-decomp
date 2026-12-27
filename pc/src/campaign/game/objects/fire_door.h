// fire_door.h -- AEFireDoor
#ifndef CAMPAIGN_GAME_OBJECTS_FIRE_DOOR_H
#define CAMPAIGN_GAME_OBJECTS_FIRE_DOOR_H

#include "swinging_door.h"

class APawn;

// EchelonIngredient.EFireDoor: 0x5bc bytes, 196 virtual functions
class AEFireDoor : public AESwingingDoor {
public:
    BYTE NoInteractionSide;  // eDoorSide

    virtual ~AEFireDoor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void GetActions(APawn *pawn, stDoorAction &op, stDoorAction &st, stDoorAction &ba,
        stDoorAction &br, stDoorAction &cl, stDoorAction &pi, stDoorAction &opt);

    DECLARE_LAZY_CLASS_IN(AEFireDoor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_FIRE_DOOR_H
