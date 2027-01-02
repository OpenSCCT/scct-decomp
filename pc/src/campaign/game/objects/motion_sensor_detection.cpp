// motion_sensor_detection.cpp -- AEMotionSensor: a switch that somebody in motion sets off
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../../math/app_math.h"
#include "../../math/vector_size_call.h"
#include "../../actor/level_infos.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../actor/volumes.h"
#include "../../materials/material.h"
#include "motion_sensor.h"

// AEMotionSensor::TriggerAll: overrides the virtual function in slot 180. Only a detection passes the event on.
void AEMotionSensor::TriggerAll()
{
    if (bRealTrigger)
        AESwitchObject::TriggerAll();
}

// AEMotionSensor::CollectTextures: overrides the virtual function in slot 142. Adds the glass of the working sensor.
UBOOL AEMotionSensor::CollectTextures(TArray<UTexture *> &tex, const FZoneBits *_zonebits)
{
    if (AEGameplayObject::CollectTextures(tex, _zonebits)) {
        if (GreenGlass)
            GreenGlass->CollectStreamedTextures(tex);
        return 1;
    }
    return 0;
}

// VIEW: part of AEMotionSensor, to be joined with motion_sensor.h. The same function as eventDetection there
// (0x35db50): retail calls it, and the compiler puts the version of the header in line.
class AEMotionSensorEvent : public AEMotionSensor {
public:
    void DetectionOutside();
};

// AEMotionSensor::Tick: overrides the virtual function in slot 44. Looks for somebody who moves fast enough in
// front of the sensor. Whoever it is sets off all linked objects and the alarm.
UBOOL AEMotionSensor::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (eState != SWOBJ_On)
        return 0;
    if (!Touching.Num())
        return 0;
    for (INT i = 0; i < Touching.Num(); i++) {
        AActor *Actor = Touching(i);
        if (!Actor || Actor->bHidden)
            continue;
        switch (eDetectionType) {
        case MSDT_Player:
            if (!Actor->bIsPlayerPawn)
                goto Next;
            break;
        case MSDT_Npc:
            if (!Actor->bIsNPCPawn)
                goto Next;
            break;
        case MSDT_All:
            for (INT j = 0; j < TriggeredObjects.Num(); j++) {
                if (TriggeredObjects(j) == Actor)
                    goto Next;
            }
            break;
        }
        if (((FVectorSize &)Actor->Velocity).SizeOutside() < DetectionThreshold)
            continue;
        FVector Target = Actor->Location;
        Target.Z = Location.Z;
        FVector Way = Target - Location;
        Way.Normalize();
        if ((Way | Rotation.Vector()) < DetectionAngleRadian)
            continue;
        ULevel *MyLevel = XLevel;
        if (MyLevel->Model->FastLineCheck(Actor->Location, Location)) {
            SendPattern(GOEV_Detection, 0);
            bRealTrigger = 1;
            mEventInstigator = Actor->bIsPawn ? (APawn *)Actor : 0;
            TriggerAll();
            bRealTrigger = 0;
            ((AEMotionSensorEvent *)this)->DetectionOutside();
            if (AIZone && Actor->bIsPawn)
                AIZone->StartAlarm(0, (APawn *)Actor, Location, 0, Actor);
            return 1;
        }
Next:;
    }
    return 1;
}
