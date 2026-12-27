// Work item 0397: AProjector editor/attachment virtuals (RVA 0xa7850-0xa78ea).
// Slot names follow Unreal Engine 2 AProjector (PostEditChange -> Detach(1); Attach()).
// VirtualSlotN entries stand for engine virtual methods not used here.
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../actor/projectors.h"


// RVA 0xa7850
void AProjector::PostEditChange()
{
    AActor::PostEditChange();
    Detach(1);
    Attach();
}

// RVA 0xa7870
void AProjector::PostEditMove()
{
    if (OldLocation.X != Location.X || OldLocation.Y != Location.Y || OldLocation.Z != Location.Z)
    {
        Detach(1);
        Attach();
    }
}

// RVA 0xa78d0
void AProjector::PostEditLoad()
{
    SetZone(0, 0);
    Attach();
}
