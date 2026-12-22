// versus_actor_begin_play_events.cpp -- the three script events of a spawned actor
//
// Spawning an actor calls them in turn. Each is skipped when the actor's state ignores it.
#include "versus_script_object_types.h"

class AActor : public UObject {
public:
    void eventPostBeginPlay();
    void eventBeginPlay();
    void eventPreBeginPlay();
};

// The script event PostBeginPlay.
void AActor::eventPostBeginPlay()
{
    if (IsProbing(NAME_PostBeginPlay))
        ProcessEvent(FindFunctionChecked(NAME_PostBeginPlay), 0);
}

// The script event BeginPlay.
void AActor::eventBeginPlay()
{
    if (IsProbing(NAME_BeginPlay))
        ProcessEvent(FindFunctionChecked(NAME_BeginPlay), 0);
}

// The script event PreBeginPlay.
void AActor::eventPreBeginPlay()
{
    if (IsProbing(NAME_PreBeginPlay))
        ProcessEvent(FindFunctionChecked(NAME_PreBeginPlay), 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_BeginPlay(AActor *Actor, AActor *Other)
{
    Actor->eventPreBeginPlay();
    Actor->eventBeginPlay();
    Actor->eventPostBeginPlay();
    Other->eventPreBeginPlay();
    Other->eventBeginPlay();
    Other->eventPostBeginPlay();
}
