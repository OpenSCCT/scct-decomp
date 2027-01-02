// key_steps.cpp -- the keys and turns of a player of a co-op session in each step
#include "input_steps.h"

namespace Quazal {

// KeySteps::Describe -- the events have no text. The strings name the members.
bool KeySteps::Describe(NameQuery *member, String *text)
{
    if (member->GetName() == L"NetKeyEvent") {
        return DescribeValue(m_netKeyEvent, text);
    }
    if (member->GetName() == L"NetMouseEvent") {
        return DescribeValue(m_netMouseEvent, text);
    }
    return false;
}

// KeySteps::Write -- puts the single events into a message. Named after the other data sets.
void KeySteps::Write(Message *message, Time, bool)
{
    WriteValue(message, m_netKeyEvent);
    WriteValue(message, m_netMouseEvent);
}

// KeySteps::GetMask -- a bit for each queue that has events in a step. The name is invented.
unsigned int KeySteps::GetMask(unsigned int step)
{
    unsigned int mask = 0;
    mask |= HasNetKeyEvent(step) ? 1 : 0;
    mask |= HasNetMouseEvent(step) ? 2 : 0;
    return mask;
}

// KeySteps::WriteStep -- puts the events of a step into a message. The name is invented.
void KeySteps::WriteStep(Message *message, unsigned int step)
{
    EventDeque<CoopKeyEvent> *keys = m_keySteps.Get(step);
    if (keys) {
        *message << (unsigned char)keys->size();
        for (EventDeque<CoopKeyEvent>::const_iterator it = keys->begin(); it != keys->end(); it++) {
            WriteEvent(message, *it);
        }
    }
    EventDeque<CoopTurnEvent> *turns = m_turnSteps.Get(step);
    if (turns) {
        *message << (unsigned char)turns->size();
        for (EventDeque<CoopTurnEvent>::const_iterator it = turns->begin();
            it != turns->end(); it++) {
            WriteEvent(message, *it);
        }
    }
}

// KeySteps::ReadStep -- takes the events of a step from a message. The name is invented.
void KeySteps::ReadStep(Message *message, unsigned int mask, unsigned int step)
{
    if (mask & 1) {
        unsigned char count;
        *message >> count;
        ResetNetKeyEvent(step);
        while (count != 0) {
            CoopKeyEvent event;
            ReadValue(message, event);
            PushNetKeyEvent(event, step);
            count--;
        }
    }
    if (mask & 2) {
        unsigned char count;
        *message >> count;
        ResetNetMouseEvent(step);
        while (count != 0) {
            CoopTurnEvent event;
            ReadValue(message, event);
            PushNetMouseEvent(event, step);
            count--;
        }
    }
}

// KeySteps::PlayStep -- hands the events of a step to those that wait. The name is invented.
bool KeySteps::PlayStep(unsigned int step)
{
    bool played = true;
    played &= PlayNetKeyEvent(step, true);
    played &= PlayNetMouseEvent(step, true);
    return played;
}

} // namespace Quazal
