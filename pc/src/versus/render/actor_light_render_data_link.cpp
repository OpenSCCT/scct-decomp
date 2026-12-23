// actor_light_render_data_link.cpp -- the constructor that GetLightRenderData calls, as
// link context. Its unit is recorded from actor/actor_events_get_center_and_extents.cpp under other
// names.
#include "actor_light_render_data.h"

// FProjectedLight::FProjectedLight, RVA 0x92980
FProjectedLight::FProjectedLight(AActor *InActor)
    : FDynamicLight(InActor), unk_298(((InActor->LightFlags >> 17) & 1) * 4)
{
}
