// flash_light_methods.cpp -- AEFlashLight: the lamp on a weapon
#include "../../script/script_frame.h"
#include "../../actor/level_infos.h"
#include "../../actor/lights.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../particles/particle_emitter.h"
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

// AEFlashLight::Tick: overrides the virtual function in slot 44. While a pawn or nobody holds the lamp the visible
// cone ends where the light meets something. The cone of a lamp that lies on another thing is off.
UBOOL AEFlashLight::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType) || !ConeFlashlight || !Light || Light->LightType != LT_Steady)
        return 0;
    if (Base && !Base->bIsPawn) {
        for (INT i = 0; i < 16; i++) {
            if (ConeFlashlight->Emitters(i))
                ConeFlashlight->Emitters(i)->Disabled = 1;
        }
        if (Light)
            Light->DiffuseRadius = 0;
    } else {
        FCheckResult Hit(1.0f);
        GetLevel()->SingleLineCheck(Hit, this, Location + Rotation.Vector() * 500.0f, Location, 0x80000,
            GDefaultVector);
        if (Hit.Actor) {
            FLOAT Reach = Hit.Time * 25.0f + 0.75f;
            for (INT i = 0; i < 16; i++) {
                if (i < Reach) {
                    if (ConeFlashlight->Emitters(i))
                        ConeFlashlight->Emitters(i)->Disabled = 0;
                } else if (ConeFlashlight->Emitters(i))
                    ConeFlashlight->Emitters(i)->Disabled = 1;
            }
            if (Light)
                Light->DiffuseRadius = Hit.Time * 500.0f + 100.0f;
        } else {
            for (INT i = 0; i < 16; i++) {
                if (ConeFlashlight->Emitters(i))
                    ConeFlashlight->Emitters(i)->Disabled = 0;
            }
        }
    }
    Region.Zone->SetDynamicPermeating();
    return 1;
}
