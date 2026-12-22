// versus_level_cleanup_destroyed.cpp -- ULevel::CleanupDestroyed
#include "versus_game_engine_layout.h"

#define MIN_DELETED_ACTORS 16

// ULevel::CleanupDestroyed: makes every actor forget the destroyed ones, then deletes those.
// Without bForce it waits until enough of them have gathered.
void ULevel::CleanupDestroyed(UBOOL bForce)
{
    if (!bForce)
        CompactLists();
    if (!FirstDeleted)
        return;
    if (!bForce) {
        INT Count = 0;
        for (AActor *Actor = FirstDeleted; Actor; Actor = Actor->Deleted)
            Count++;
        if (Count < MIN_DELETED_ACTORS)
            return;
    }

    for (INT i = 0; i < Actors.Num(); i++) {
        if (Actors(i))
            Actors(i)->GetActorClass()->CleanupDestroyed((BYTE *)Actors(i));
    }

    while (FirstDeleted) {
        AActor *ActorToKill = FirstDeleted;
        FirstDeleted = FirstDeleted->Deleted;
        if (ActorToKill->unk_1d4) {
            delete ActorToKill->unk_1d4;
            ActorToKill->unk_1d4 = 0;
        }
        delete ActorToKill;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_CleanupDestroyed(ULevel *A, UGameEngine *Engine)
{
    A->CleanupDestroyed(0);
    Engine->GLevel->CleanupDestroyed(1);
}
