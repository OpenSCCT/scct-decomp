// mobile_turret.h -- AEMobileTurret
#ifndef CAMPAIGN_GAME_OBJECTS_MOBILE_TURRET_H
#define CAMPAIGN_GAME_OBJECTS_MOBILE_TURRET_H

#include "base_turret.h"

class USound;

// EchelonIngredient.EMobileTurret: 0x55c bytes, 197 virtual functions
class AEMobileTurret : public AEBaseTurret {
public:
    INT iRailLength;
    FLOAT fRailMoveTime;
    FLOAT fRailStopTime;
    FLOAT fInitialRailMoveTime;
    FLOAT fIncrementer;
    FVector InitialLocation;
    USound *RailStart;
    USound *RailEnd;

    virtual ~AEMobileTurret() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void performPhysics(FLOAT DeltaSeconds);
    virtual void SetSensorRotation(const FRotator &NewRotation);

    DECLARE_LAZY_CLASS_IN(AEMobileTurret, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_MOBILE_TURRET_H
