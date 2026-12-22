// versus_splayer_view_link.cpp -- APlayerController::SetViewTarget, linked in as context of the
// player's views
//
// The body is that of the recorded unit in versus_vd9_item_0232.cpp, on the full class. Never a
// unit.
#include "versus_splayer_moves.h"

// Engine.PlayerController.SetViewTarget
void APlayerController::SetViewTarget(AActor *NewViewTarget)
{
    ViewTarget = NewViewTarget;
    if (ViewTarget == this)
        RealViewTarget = 0;
    else
        RealViewTarget = Cast<AController>(ViewTarget);
    VirtualSlot79();
    if (ViewTarget == this)
        RealViewTarget = 0;
}
