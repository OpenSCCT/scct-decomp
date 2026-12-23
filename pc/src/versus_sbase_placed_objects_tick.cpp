// versus_sbase_placed_objects_tick.cpp -- the frame update of the volumetric sensor and of the
// lightning generator, and which clients hear about the sensor
#include "versus_sbase_placed_objects_layout.h"
#include "versus_sound_radius.h"

FLOAT appFrand();

inline FLOAT Square(FLOAT Value) { return Value * Value; }

// ASVolumetricSensor::Tick: tells the script when the light changed.
UBOOL ASVolumetricSensor::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (bLightState != bLocalLightState)
        eventLightStateChange();
    return 1;
}

// ASVolumetricSensor::IsNetRelevantFor
UBOOL ASVolumetricSensor::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                           const FVector &SrcLocation)
{
    if (bAlwaysRelevant)
        return 1;
    if (bHidden && !AmbientSound)
        return 0;
    if (AmbientSound
        && (Location - Viewer->Location).SizeSquared() < Square(GSoundRadiusScale * SoundRadius))
        return 1;
    FLOAT DistSquared = (Location - SrcLocation).SizeSquared();
    if (DistSquared < 6250000.0f)
        return 1;
    if (DistSquared > 25000000.0f)
        return 0;
    if (bHighVisibilityRange && GetLevel()->Model->FastLineCheck(Location, SrcLocation))
        return 1;
    return 0;
}

// ASFlashGen::Tick: fades the flash and starts or stops a series of them when the server says so.
UBOOL ASFlashGen::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (LightBrightness > 0.0f && LightBrightness < 255.0)
        LightBrightness = Max(LightBrightness - DeltaTime * 510.0, 0.0);
    if (Role != ROLE_Authority) {
        if (bFlashClientSVP && !bEclairsEnCours) {
            bEclairsEnCours = 1;
            LightBrightness = 255.0f;
            TimerCounter = 0.0f;
            TimerRate = (appFrand() + 1.0) * 0.016;
            bTimerLoop = 1;
            fTempsMaxiAtteint = Level->TimeSeconds;
            eNbEclairs = 0;
        } else if (bEclairsEnCours && !bFlashClientSVP) {
            bEclairsEnCours = 0;
            LightBrightness = 254.0f;
            TimerCounter = 0.0f;
            TimerRate = 0.0f;
            bTimerLoop = 0;
        }
    }
    return 1;
}
