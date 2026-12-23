// versus_actor_draw_scale_link.cpp -- link context for the callers of AActor::SetDrawScale3D. The
// function itself is recorded from versus_vd3_item_0327.cpp, which also takes the actor out of the
// collision hash and puts it back. This body leaves that out: the link then passes the actor in eax,
// as in retail.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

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
