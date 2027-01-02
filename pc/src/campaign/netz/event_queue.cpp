// event_queue.cpp -- the events of the game that every station of a co-op session has to replay
#include "event_queue.h"

namespace Quazal {

// GameEventSteps::Describe -- the events have no text. The strings name the members.
bool GameEventSteps::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"Event") {
        return DescribeValue(m_event, text);
    }
    return false;
}

// GameEventSteps::Write -- puts the single events into a message. Named after the other data sets.
void GameEventSteps::Write(Message *message, Time, bool)
{
    WriteValue(message, m_event);
}

// GameEventSteps::GetMask -- a bit for each queue that has events in a step. The name is invented.
unsigned int GameEventSteps::GetMask(unsigned int step)
{
    unsigned int mask = 0;
    mask |= HasEvent(step) ? 1 : 0;
    return mask;
}

// GameEventSteps::WriteStep -- puts the events of a step into a message. The name is invented.
void GameEventSteps::WriteStep(Message *message, unsigned int step)
{
    EventDeque<CoopGameEvent> *queue = m_steps.Get(step);
    if (queue) {
        *message << (unsigned char)queue->size();
        for (EventDeque<CoopGameEvent>::const_iterator it = queue->begin();
            it != queue->end(); it++) {
            WriteEvent(message, *it);
        }
    }
}

// GameEventSteps::ReadStep -- takes the events of a step from a message. The name is invented.
void GameEventSteps::ReadStep(Message *message, unsigned int mask, unsigned int step)
{
    if (mask & 1) {
        unsigned char count;
        *message >> count;
        ResetEvent(step);
        while (count != 0) {
            CoopGameEvent event;
            ReadValue(message, event);
            PushEvent(event, step);
            count--;
        }
    }
}

// GameEventSteps::PlayStep -- hands the events of a step to those that wait. The name is invented.
bool GameEventSteps::PlayStep(unsigned int step)
{
    bool played = true;
    played &= PlayEvent(step, true);
    return played;
}

// EventQueue::EventQueue -- all queues are empty. The name is that of sync_event_definition.h.
EventQueue::EventQueue()
{
}

// EventQueue::~EventQueue -- gives the queues back. The name is that of sync_event_definition.h.
EventQueue::~EventQueue()
{
}

} // namespace Quazal
