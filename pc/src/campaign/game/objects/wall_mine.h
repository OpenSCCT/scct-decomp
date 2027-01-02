// wall_mine.h -- AEWallMine
#ifndef CAMPAIGN_GAME_OBJECTS_WALL_MINE_H
#define CAMPAIGN_GAME_OBJECTS_WALL_MINE_H

#include "inventory_item.h"

class AActor;
class AController;
class AEPawn;
class AEVolumeTrigger;

// EchelonIngredient.EWallMine: 0x450 bytes, 181 virtual functions
class AEWallMine : public AEInventoryItem {
public:
    INT DetectionRadius;
    INT DetectionHeight;
    INT MovementThreshold;
    FLOAT ExplosionDelay;
    FLOAT ActivationDelay;
    FLOAT TickNoiseRadius;
    DWORD Emitting : 1;
    DWORD bCannotBeDetonatedByAI : 1;
    AController *Defuser;
    AEVolumeTrigger *DetectionVolume;
    AEPawn *TriggerPawn;

    virtual ~AEWallMine() { ConditionalDestroy(); }
    virtual void VirtualSlot180(INT, INT, INT);  // 180

    // Replaced functions of the base classes.
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0, INT *NextStep = 0);

    DECLARE_LAZY_CLASS_IN(AEWallMine, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_WALL_MINE_H
