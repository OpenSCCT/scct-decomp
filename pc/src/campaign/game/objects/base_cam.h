// base_cam.h -- AEBaseCam
#ifndef CAMPAIGN_GAME_OBJECTS_BASE_CAM_H
#define CAMPAIGN_GAME_OBJECTS_BASE_CAM_H

#include "sensor.h"

class AEGameplayObject;
class USound;
class UStaticMesh;

// EchelonIngredient.EBaseCam: 0x508 bytes, 193 virtual functions
class AEBaseCam : public AESensor {
public:
    FLOAT IRConeScale;
    AEGameplayObject *IRCone;
    UStaticMesh *IRConeMesh;
    USound *LocationSound;
    USound *SamDetected;
    USound *BodyDetected;
    USound *PlayedSound;
    FLOAT SoundTimer;

    virtual ~AEBaseCam() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual void EnteredState(const eSensorState &newState);
    virtual void SetSensorRotation(const FRotator &NewRotation);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);
    virtual void SetMalfunctionning(UBOOL bOn);

    DECLARE_LAZY_CLASS_IN(AEBaseCam, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_BASE_CAM_H
