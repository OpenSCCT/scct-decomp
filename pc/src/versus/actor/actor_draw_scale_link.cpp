// actor_draw_scale_link.cpp -- AActor::SetDrawScale3D, linked in as context
//
// The function itself is recorded from actor/actor_set_b0.cpp. It also takes the actor out of the
// collision hash and puts it back, which this body leaves out.
#include "../game/objects/actor_layout.h"

// AActor::SetDrawScale3D (retail 0x904a0)
// FAKEMATCH: the original also updates the collision hash, before and after the store.
__declspec(noinline) void AActor::SetDrawScale3D(FVector NewScale3D)
{
    DrawScale3D = NewScale3D;
    bReplicateInstigator = 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_SetDrawScale3D(AActor **Actors, FVector *Scales)
{
    Actors[0]->SetDrawScale3D(Scales[0]);
    Actors[1]->SetDrawScale3D(Scales[1]);
}
