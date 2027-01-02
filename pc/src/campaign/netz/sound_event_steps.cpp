// sound_event_steps.cpp -- the sounds that a player of a co-op session made in each step
#include "input_steps.h"

namespace Quazal {

// SoundEventSteps::Describe -- the events have no text. The strings name the members.
bool SoundEventSteps::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"Event") {
        return DescribeValue(m_event, text);
    }
    return false;
}

// SoundEventSteps::Write -- puts the single events into a message. Named after the other data sets.
void SoundEventSteps::Write(Message *message, Time, bool)
{
    WriteValue(message, m_event);
}

// SoundEventSteps::GetMask -- a bit for each queue that has events in a step. The name is invented.
unsigned int SoundEventSteps::GetMask(unsigned int step)
{
    unsigned int mask = 0;
    mask |= HasEvent(step) ? 1 : 0;
    return mask;
}

// SoundEventSteps::WriteStep -- puts the events of a step into a message. The name is invented.
void SoundEventSteps::WriteStep(Message *message, unsigned int step)
{
    EventDeque<CoopSoundEvent> *queue = m_steps.Get(step);
    if (queue) {
        *message << (unsigned char)queue->size();
        for (EventDeque<CoopSoundEvent>::const_iterator it = queue->begin();
            it != queue->end(); it++) {
            WriteEvent(message, *it);
        }
    }
}

// SoundEventSteps::ReadStep -- takes the events of a step from a message. The name is invented.
void SoundEventSteps::ReadStep(Message *message, unsigned int mask, unsigned int step)
{
    if (mask & 1) {
        unsigned char count;
        *message >> count;
        ResetEvent(step);
        while (count != 0) {
            CoopSoundEvent event;
            ReadValue(message, event);
            PushEvent(event, step);
            count--;
        }
    }
}

// SoundEventSteps::PlayStep -- hands the events of a step to those that wait. The name is invented.
bool SoundEventSteps::PlayStep(unsigned int step)
{
    bool played = true;
    played &= PlayEvent(step, true);
    return played;
}

} // namespace Quazal
