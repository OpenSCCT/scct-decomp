// motion_sensor.h -- AEMotionSensor
#ifndef CAMPAIGN_GAME_OBJECTS_MOTION_SENSOR_H
#define CAMPAIGN_GAME_OBJECTS_MOTION_SENSOR_H

#include "switch_object.h"
#include "../ingredient_event_names.h"

class UMaterial;
class UTexture;

enum eMotionLightState {
    EMOTIONSTATE_Off,
    EMOTIONSTATE_On,
    EMOTIONSTATE_OnDetected,
};

enum eMotionDetectionType {
    MSDT_All,
    MSDT_Npc,
    MSDT_Player,
};

enum eMotionType {
    MST_Standard,
    MST_Door,
};

// EchelonIngredient.EMotionSensor: 0x43c bytes, 182 virtual functions
class AEMotionSensor : public AESwitchObject {
public:
    INT DetectionAngle;
    FLOAT DetectionAngleRadian;
    FLOAT DetectionDistance;
    FLOAT DetectionThreshold;
    FLOAT DetectionTimer;
    BYTE MotionType;  // eMotionType
    BYTE eDetectionType;  // eMotionDetectionType
    FLOAT DeactivationTime;
    DWORD bRealTrigger : 1;
    UMaterial *GreenGlass;
    BYTE eLightState;  // eMotionLightState

    virtual ~AEMotionSensor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void Spawned();
    virtual void PostPropEditChange(FName ChangedProp);
    virtual void PostBeginPlay();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void CheckForErrors();
    virtual void TriggerAll();
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits);

    void RefreshDetectionRadius();

    // Events that the scripts define.
    void eventDetection()
    {
        ProcessEvent(FindFunctionChecked(INGREDIENT_Detection), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEMotionSensor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_MOTION_SENSOR_H
