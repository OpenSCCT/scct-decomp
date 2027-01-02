// actor_changes.cpp -- AActor: the list of the actors that changed and that guards may notice
#include "actor_changes.h"
#include "level_infos.h"

// AActor::IsChangedActor: whether the actor is on the list. The name is invented.
UBOOL AActorChanges::IsChangedActor()
{
    for (AActor *Actor = Level->ChangedActorsList; Actor; Actor = Actor->nextChangedActor)
        if (Actor == this)
            return 1;
    return 0;
}

// AActor::AddChangedActor: puts the actor on the list, in the order of the kind of change. The name is that of the
// native.
void AActorChanges::AddChangedActor(BYTE NewChangeType)
{
    if (bDontAddChangedActor)
        return;
    RemoveChangedActor(1);
    ChangeType = NewChangeType;
    AActor *Previous = Level->ChangedActorsList;
    AActor *Next = Level->ChangedActorsList;
    while (Next && Next->ChangeType > ChangeType) {
        Previous = Next;
        Next = Next->nextChangedActor;
    }
    if (Previous == Next) {
        Level->ChangedActorsList = this;
        nextChangedActor = Next;
    } else {
        Previous->nextChangedActor = this;
        nextChangedActor = Next;
    }
}
