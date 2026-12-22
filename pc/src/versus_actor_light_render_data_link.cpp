// versus_actor_light_render_data_link.cpp -- the constructor that GetLightRenderData calls, as
// link context. Its unit is recorded from versus_vd4_item_0337.cpp under other names.
#include "versus_actor_light_render_data.h"

// FProjectedLight::FProjectedLight, RVA 0x92980
FProjectedLight::FProjectedLight(AActor *InActor)
    : FDynamicLight(InActor), unk_298(((InActor->LightFlags >> 17) & 1) * 4)
{
}
