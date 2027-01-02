// trigger_event_call.h -- the Trigger event where retail calls its copy outside the class
#ifndef CAMPAIGN_GAME_OBJECTS_TRIGGER_EVENT_CALL_H
#define CAMPAIGN_GAME_OBJECTS_TRIGGER_EVENT_CALL_H

#include "../../actor/actor.h"

// VIEW: part of AActor, to be joined with actor.h. The same function as eventTrigger there (0x9a240). Some callers in
// retail call it, and the compiler puts the version of actor.h in line.
class AActorTriggerEvent : public AActor {
public:
    void TriggerOutside(AActor *Other, APawn *EventInstigator, FName EventID);
};

#endif // CAMPAIGN_GAME_OBJECTS_TRIGGER_EVENT_CALL_H
