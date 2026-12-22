// versus_pawn_human_link.cpp -- APawn::IsHumanControlled, linked in as context
//
// Follows the recorded unit at 0xafdf0 (versus_vd5_item_0103.cpp), which declares its own classes.
#include "versus_pawn_physics_layout.h"

__declspec(noinline) UBOOL APawn::IsHumanControlled()
{
    if (Controller && Controller->bIsAPlayerController)
        return 1;
    return 0;
}
