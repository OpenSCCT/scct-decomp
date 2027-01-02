// lightning_edit.cpp -- AELightning: what the editor does with its lights
// The name is that of the virtual function of AActor.

#include "echelon_light.h"
#include "lightning_views.h"

// Where a light stands in a list of lights, or -1. The name is invented.
static inline INT FindLight(const TArray<AELight *> &List, AELight *Light)
{
    for (INT i = 0; i < List.Num(); i++) {
        if (List(i) == Light)
            return i;
    }
    return -1;
}

// AELightning::PostEditChange (0x3066d0) -- gives a light that is no longer its own the kind it had before, and keeps the
// kind of every light it has now.
void AELightning::PostEditChange()
{
    AActor::PostEditChange();
    for (INT i = 0; i < ed_ELights.Num(); i++) {
        if (FindLight(ELights, ed_ELights(i).ELight) == -1 && ed_ELights(i).ELight)
            ed_ELights(i).ELight->LightType = ed_ELights(i).initialType;
    }
    ed_ELights.Reset();
    for (INT j = 0; j < ELights.Num(); j++) {
        AELight *Light = ELights(j);
        if (Light) {
            if (Light->LightType)
                Light->InitialLightType = Light->LightType;
            FLightningEdLight Entry;
            Entry.ELight = Light;
            Entry.initialType = Light->InitialLightType;
            ed_ELights.AddItem(Entry);
        }
    }
    if (!SyncLightsWithFlash) {
        for (INT k = 0; k < ELights.Num(); k++) {
            AELight *Light = ELights(k);
            if (Light)
                Light->LightType = Light->InitialLightType;
        }
    } else
        Flash(99999.0f);
}
