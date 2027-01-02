// destructed_event_call.h -- the Destructed event where retail calls its copy outside the class
#ifndef CAMPAIGN_GAME_OBJECTS_DESTRUCTED_EVENT_CALL_H
#define CAMPAIGN_GAME_OBJECTS_DESTRUCTED_EVENT_CALL_H

#include "gameplay_object.h"

// VIEW: part of AEGameplayObject, to be joined with gameplay_object.h. The same function as eventDestructed there
// (0x2eaf10). Some callers in retail call it, and the compiler puts the version of gameplay_object.h in line.
class AEGameplayObjectDestructedEvent : public AEGameplayObject {
public:
    void DestructedOutside();
};

#endif // CAMPAIGN_GAME_OBJECTS_DESTRUCTED_EVENT_CALL_H
