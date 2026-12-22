// versus_sbase_pawn_walk_link.cpp -- FVector::IsNearlyZero for the link of the simulated walk
#include "versus_sbase_mine_types.h"

// FVector::IsNearlyZero: true when every component is below 0.0001.
__declspec(noinline) UBOOL FVector::IsNearlyZero() const
{
    return Abs(X) < 0.0001f && Abs(Y) < 0.0001f && Abs(Z) < 0.0001f;
}

// Scaffolding for the link, not part of a unit: the member's address escapes here, which keeps the
// ordinary calling convention that retail's copy has.
UBOOL Escape(void *Address);
void Driver_IsNearlyZero()
{
    UBOOL (FVector::*Member)() const = &FVector::IsNearlyZero;
    Escape(&Member);
}
