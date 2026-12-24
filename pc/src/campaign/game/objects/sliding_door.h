// sliding_door.h -- AESlidingDoor
#ifndef CAMPAIGN_GAME_OBJECTS_SLIDING_DOOR_H
#define CAMPAIGN_GAME_OBJECTS_SLIDING_DOOR_H

#include "base_door.h"

class AActor;
class AEDoorOpener;
class AEInteractObject;
class APawn;

// EchelonIngredient.ESlidingDoor: 0x578 bytes, 196 virtual functions
class AESlidingDoor : public AEBaseDoor {
public:
    FVector SlideOffset;
    DWORD bForceStand : 1;
    AActor *ZoneBackup;

    virtual ~AESlidingDoor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void DoOpen();
    virtual void FinishedClosing();
    virtual AEInteractObject *GetInteraction(APawn *pawn);
    virtual void GetActions(APawn *pawn, stDoorAction &op, stDoorAction &st, stDoorAction &ba,
        stDoorAction &br, stDoorAction &cl, stDoorAction &pi, stDoorAction &opt);
    virtual void OpenerTrigger(AEDoorOpener *other, APawn *instigator);
    virtual UBOOL CanDoTrigger(AActor *other, APawn *instigator);
    virtual FLOAT GetOpeningFactor(UBOOL DontCheckOther = 0);
    virtual AActor *GetZone();

    DECLARE_LAZY_CLASS_IN(AESlidingDoor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SLIDING_DOOR_H
