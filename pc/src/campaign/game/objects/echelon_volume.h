// echelon_volume.h -- AEVolume
#ifndef CAMPAIGN_GAME_OBJECTS_ECHELON_VOLUME_H
#define CAMPAIGN_GAME_OBJECTS_ECHELON_VOLUME_H

#include "../../actor/volumes.h"

class UClass;
class AActor;
class AEGameplayObject;
class AEPawn;

enum EProximity {
    PlayerProximity,
    NPCProximity,
    PawnProximity,
};

// Echelon.EVolume: 0x400 bytes, 168 virtual functions
class AEVolume : public APhysicsVolume {
public:
    BYTE ProximityType;  // EProximity
    AActor *PlayerPawn;
    FName PatternID;
    FName JumpLabel;
    DWORD bTriggerOnlyOnce : 1;
    DWORD bIsUseAsATrigger : 1;
    FName DynamicEventName;
    AEPawn *PawnTrigger;
    DWORD bDetectCarriedPawn : 1;
    AEGameplayObject *SwitchObject;
    DWORD bAlreadyVisited : 1;
    DWORD bExplosiveVolume : 1;
    FName ExplosivePatternID;
    FName ExplosiveLabel;
    UClass *ExplosiveEmitter;  // class<Engine.Emitter>
    FLOAT fExplosionMomentum;
    INT iExplosionDamage;
    FVector ExplosivePosition;
    BYTE VolumeSize;  // EVolumeSize
    DWORD bColdZone : 1;
    DWORD bLiquid : 1;
    DWORD bDyingZone : 1;
    INT iDirtynessFactor;
    FName PlayCinematicName;

    virtual ~AEVolume() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL HasPatternInfo(const FString &id);

    void CheckExplosive(const FVector &explosiveLocation);

    // Functions that scripts call.
    void execEVolCheckExplosive(FFrame &Stack, void *const Result);

    void EVolCheckExplosive(const FVector &Loc);

    DECLARE_LAZY_CLASS_IN(AEVolume, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_ECHELON_VOLUME_H
