// flash_light_methods.cpp -- AEFlashLight: the lamp on a weapon
#include "../../script/script_frame.h"
#include "../../actor/lights.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "dynamic_light.h"
#include "flash_light.h"

// AEFlashLight::IsOn: whether the light burns. The C++ block of the script class declares it.
UBOOL AEFlashLight::IsOn()
{
    bool bOn = Light->LightType == LT_Steady;
    return bOn;
}

// AEFlashLight::execIsLightOn: script native. Whether the light burns.
void AEFlashLight::execIsLightOn(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(UBOOL *)Result = IsOn();
}

// AEFlashLight::PostBeginPlay: overrides the function of AEGameplayObject. Makes the light and the
// visible cone.
void AEFlashLight::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();
    Light = Cast<AEDynamicLight>(XLevel->SpawnActor(
        AEDynamicLight::StaticClass(), NAME_None, GDefaultVector, FRotator(0, 0, 0)));
    Light->SetBase(this);
    Light->SetRelativeLocation(FVector(15.0f, 0, 0));
    Light->SetRelativeRotation(FRotator(0, 0, 0));
    Light->LightEffect = LE_EPP_Spotlight;
    Light->SpotTexture = lightSpotMaterial;
    Light->VisibilityIntensityHack = 1.5f;
    Light->bEnableSpecular = 0;
    Light->SpotNearWidth = 50.0f;
    Light->SpotNearHeight = 50.0f;
    Light->SpotCenterZ = 140.0f;
    Light->bCastShadows = 0;
    Light->bInvalidateLightCachingIfMoved = 1;
    Light->DiffuseRadius = 500.0f;
    Light->LightBrightness = 100;
    Light->LightHue = 150;
    Light->LightSaturation = 240;
    Light->bForceLightInclusion = 1;
    Light->LightType = LT_Steady;
    ConeFlashlight = Cast<AEmitter>(
        XLevel->SpawnActor(ConeFlashlightClass, NAME_None, Location, Rotation, 0, 0, 0, this));
    ConeFlashlight->SetBase(this);
    ConeFlashlight->SetCollision(0);
    ConeFlashlight->HeatOpacity = 0;
    ConeFlashlight->AutoDestroy = 0;
}
