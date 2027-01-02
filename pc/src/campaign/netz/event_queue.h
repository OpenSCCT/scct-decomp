// event_queue.h -- the data set of SyncEvent: what happened in the game in each step
//
// VIEW: EventQueue, to be joined with sync_event_definition.h. Its base with the members has an
// invented name.
#ifndef CAMPAIGN_NETZ_EVENT_QUEUE_H
#define CAMPAIGN_NETZ_EVENT_QUEUE_H

#include "step_buffers.h"
#include "step_events.h"

namespace Quazal {

// The events of the game in each step.
class GameEventSteps : public StepDataSet {
public:
    STEP_DATA_SET_FUNCTIONS()
    STEP_QUEUE(CoopGameEvent, Event, m_waiting, m_steps)

    CoopGameEvent m_event;                      // +0x04
    EventDeque<CoopGameEvent> m_waiting;        // +0x24: the events that the game has still to take
    StepQueueTable<CoopGameEvent> m_steps;      // +0x3c
};

class EventQueue : public GameEventSteps {
public:
    EventQueue();
    ~EventQueue();
};

} // namespace Quazal

#endif // CAMPAIGN_NETZ_EVENT_QUEUE_H
