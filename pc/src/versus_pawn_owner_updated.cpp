// versus_pawn_owner_updated.cpp -- APawn::CheckOwnerUpdated (0x12f870): postpones the tick of a pawn
// whose owner or controller has not ticked yet.
#include "versus_level_tick_layout.h"
#include "versus_mem_stack.h"

extern FMemStack GMem;          // the engine's memory stack, 0x10c8bbe0

// FAKEMATCH: the original has one inline operator new. The inliner expands its first use here and
// calls the ordinary copy (0x9e4d0) for the second.
void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align);

// APawn::CheckOwnerUpdated, 0x12f870 (name invented)
UBOOL APawn::CheckOwnerUpdated()
{
    if (Owner && (INT)Owner->bTicked != GetLevel()->Ticked) {
        GetLevel()->NewlySpawned = new (GMem) FActorLink(this, GetLevel()->NewlySpawned);
        return 0;
    }
    if (Controller && (INT)Controller->bTicked != GetLevel()->Ticked) {
        GetLevel()->NewlySpawned = new (GMem, 1, 8) FActorLink(this, GetLevel()->NewlySpawned);
        return 0;
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_12f870(APawn *Pawn, APawn *Other)
{
    return Pawn->APawn::CheckOwnerUpdated() + Other->APawn::CheckOwnerUpdated();
}
