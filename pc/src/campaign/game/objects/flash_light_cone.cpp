// flash_light_cone.cpp -- AEFlashLight: switching the light and its visible cone
// The names come from the script natives and from the virtual function of AActor.

#include "../../actor/pawns.h"
#include "../../level/level.h"
#include "../../object/checked_cast.h"
#include "../../particles/emitter.h"
#include "../../particles/particle_emitter.h"
#include "dynamic_light.h"
#include "flash_light.h"

// AEFlashLight::IsBlockedBy (0x2f1c50) -- neither a door nor a pawn stops the light.
INT AEFlashLight::IsBlockedBy(const AActor *Other, DWORD TraceFlags) const
{
    if (Other && (Other->bIsDoor || Other->bIsPawn))
        return 0;
    return AActor::IsBlockedBy(Other, TraceFlags);
}

// AEFlashLight::ToggleLight (0x2f25e0) -- turns the light on or off. The cone appears with the light. Its particles are
// stopped when the light goes out.
void AEFlashLight::ToggleLight(UBOOL bOn)
{
    UBOOL bOff = !bOn;
    Light->LightType = bOn != 0;
    ObjectState = bOff;
    if (bOn) {
        if (!ConeFlashlight) {
            ConeFlashlight = Cast<AEmitter>(
                XLevel->SpawnActor(ConeFlashlightClass, NAME_None, Location, Rotation, 0, 0, 0, this));
            ConeFlashlight->SetBase(this);
            ConeFlashlight->SetCollision(0);
            ConeFlashlight->HeatOpacity = 0.0f;
            ConeFlashlight->AutoDestroy = 0;
            Light->LightType = 1;
        }
    } else {
        for (INT i = 0; i < 16; i++) {
            if (ConeFlashlight->Emitters(i))
                ConeFlashlight->Emitters(i)->Disabled = 1;
        }
    }
}
