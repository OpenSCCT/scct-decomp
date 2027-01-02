// owner_updates.cpp -- CheckOwnerUpdated: an actor waits for the tick of those it depends on
//
// The name of the function is in the scripts' C++ blocks.
#include "../core/mem_stack.h"
#include "../level/level.h"
#include "controllers.h"
#include "pawns.h"

extern FMemStack GEngineMem;            // 0x111fa834

// AActor::CheckOwnerUpdated: whether the owner has ticked already. If not the actor goes onto the list of those that
// tick at the end.
UBOOL AActor::CheckOwnerUpdated()
{
    if (Owner && (UBOOL)Owner->bTicked != XLevel->Ticked) {
        XLevel->NewlySpawned = new (GEngineMem) FActorLink(this, XLevel->NewlySpawned);
        return 0;
    }
    return 1;
}

// APawn::CheckOwnerUpdated: the same. A pawn also waits for its controller.
UBOOL APawn::CheckOwnerUpdated()
{
    if (Owner && (UBOOL)Owner->bTicked != XLevel->Ticked) {
        XLevel->NewlySpawned = new (GEngineMem) FActorLink(this, XLevel->NewlySpawned);
        return 0;
    }
    if (Controller && (UBOOL)Controller->bTicked != XLevel->Ticked) {
        XLevel->NewlySpawned = new (GEngineMem) FActorLink(this, XLevel->NewlySpawned);
        return 0;
    }
    return 1;
}
