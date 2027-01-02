// wall_hit.h -- AEWallHit
#ifndef CAMPAIGN_GAME_OBJECTS_WALL_HIT_H
#define CAMPAIGN_GAME_OBJECTS_WALL_HIT_H

#include "../../actor/actor.h"

class AActor;
class UMaterial;
class USound;

// Echelon.EWallHit: 0x2c4 bytes, 166 virtual functions
class AEWallHit : public AActor {
public:
    USound *SndBullet;
    UMaterial *HitMaterial;
    FLOAT dbValue;
    DWORD UseOcc : 1;

    virtual ~AEWallHit() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostScriptDestroyed();

    void Setup(const AActor *hit, UMaterial *material, const FVector &incidence, UBOOL bOcc = 0);

    DECLARE_LAZY_CLASS_IN(AEWallHit, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_WALL_HIT_H
