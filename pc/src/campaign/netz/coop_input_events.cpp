// coop_input_events.cpp -- the keys and turns that the players of a co-op session send each other
#include "coop_input_events.h"

namespace Quazal {

// operator<< -- appends a turn to a message.
Message &operator<<(Message &message, const CoopTurnEvent &event)
{
    message << event.m_key;
    message << event.m_action;
    return message << event.m_delta;
}

// operator>> -- takes a turn from a message.
Message &operator>>(Message &message, CoopTurnEvent &event)
{
    message >> event.m_key;
    message >> event.m_action;
    return message >> event.m_delta;
}

// operator<< -- appends a key to a message.
Message &operator<<(Message &message, const CoopKeyEvent &event)
{
    message << event.m_key;
    return message << event.m_action;
}

// operator>> -- takes a key from a message.
Message &operator>>(Message &message, CoopKeyEvent &event)
{
    message >> event.m_key;
    return message >> event.m_action;
}

} // namespace Quazal

// CoopTurnEvent::operator= -- copies all but the vtable.
CoopTurnEvent &CoopTurnEvent::operator=(const CoopTurnEvent &other)
{
    m_key = other.m_key;
    m_action = other.m_action;
    m_delta = other.m_delta;
    return *this;
}

// CoopTurnEvent::operator== -- whether two turns are the same.
bool CoopTurnEvent::operator==(const CoopTurnEvent &other) const
{
    if (m_key != other.m_key) {
        return false;
    }
    if (m_action != other.m_action) {
        return false;
    }
    if (m_delta != other.m_delta) {
        return false;
    }
    return true;
}

// CoopKeyEvent::operator= -- copies all but the vtable.
CoopKeyEvent &CoopKeyEvent::operator=(const CoopKeyEvent &other)
{
    m_key = other.m_key;
    m_action = other.m_action;
    return *this;
}

// CoopKeyEvent::operator== -- whether two keys are the same.
bool CoopKeyEvent::operator==(const CoopKeyEvent &other) const
{
    if (m_key != other.m_key) {
        return false;
    }
    if (m_action == other.m_action) {
        return true;
    }
    return false;
}
