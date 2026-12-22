// versus_level_sort_actor.cpp -- puts a new actor in the level's lists
#include "versus_level_actor_lists.h"

// ULevel::SortActor. ULevel::SpawnActor calls it with the actor it made.
void ULevel::SortActor(AActor *Actor)
{
    if (NeedsNetwork(Actor))
        List_dc(List_dc.Add()) = Actor;

    if (Actor->IsA(GListClass_9241c))
        List_5c(List_5c.Add()) = Actor;
    else if (Actor->IsA(GListClass_92420))
        List_6c(List_6c.Add()) = Actor;
    else if (IsKind_7c(Actor))
        List_7c(List_7c.Add()) = Actor;
    else if (IsKind_8c(Actor))
        List_8c(List_8c.Add()) = Actor;
    else if (IsKind_9c(Actor))
        List_9c.AddItem(Actor);
    else if (IsKind_ac(Actor))
        List_ac.AddItem(Actor);
    else if (IsKind_bc(Actor))
        List_bc.AddItem(Actor);
    else if (IsKind_cc(Actor))
        List_cc.AddItem(Actor);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_f50f0(ULevel *Level, AActor *Actor)
{
    Escape(&GListClass_9241c);
    Escape(&GListClass_92420);
    Level->SortActor(Actor);
}
