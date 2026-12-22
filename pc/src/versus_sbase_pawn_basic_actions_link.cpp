// versus_sbase_pawn_basic_actions_link.cpp -- what the start of a pawn's ways of moving calls
//
// Link context, not a unit: it gives the calls the register conventions retail uses.
#include "versus_sbase_pawn_moves.h"

// ASBasePawn::SetFenceAnimations (recorded elsewhere).
__declspec(noinline) void ASBasePawn::SetFenceAnimations()
{
    fBlendCoeffWalkAnim = 120.f;
    fRunSpeedLimit = fWalkSpeedLimit = 1000.f;
    RightAnim = NAME_FencStAlRt0;
    ForwardAnim = NAME_FencStAlUp0;
}

void Escape(void *);

// Lets the link see that code elsewhere may change where the up vector is.
void Driver_BasicActions()
{
    Escape(&GMath_UnitZPtr);
}
