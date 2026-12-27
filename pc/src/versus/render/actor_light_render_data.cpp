// actor_light_render_data.cpp -- the light an actor gives the renderer

#include "actor_light_render_data.h"

// AActor::GetLightRenderData: makes the light at the first call and updates it when it is stale.
FDynamicLight *AActor::GetLightRenderData()
{
    if (!LightRenderData) {
        if (LightEffect == 0x16)
            LightRenderData = new FProjectedLight(this);
        else
            LightRenderData = new FDynamicLight(this);
    }
    if (LightRenderData->Revision != LightRevision)
        LightRenderData->Update();
    return LightRenderData;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LightRenderData(AActor *Actor)
{
    Escape(&GMalloc);
    Escape(Actor->GetLightRenderData());
    Escape(Actor->GetLightRenderData());
}

// The link reads the functions below as context. Other sources record them.

// FProjectedLight::FProjectedLight, RVA 0x92980
FProjectedLight::FProjectedLight(AActor *InActor)
    : FDynamicLight(InActor), unk_298(((InActor->LightFlags >> 17) & 1) * 4)
{
}
