// pawn_human_link.cpp -- APawn::IsHumanControlled, linked in as context
//
// Follows the recorded unit at 0xafdf0 (actor/pawn.cpp), which declares its own classes.
#include "pawn_physics_layout.h"

__declspec(noinline) UBOOL APawn::IsHumanControlled()
{
    if (Controller && Controller->bIsAPlayerController)
        return 1;
    return 0;
}
