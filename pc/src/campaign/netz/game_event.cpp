// game_event.cpp -- what a station of a co-op session tells the others about the game
#include "step_buffers.h"
#include "step_events.h"

// CoopGameEventBase::operator== -- whether two events say the same. The name of the class is invented.
bool CoopGameEventBase::operator==(const CoopGameEventBase &other) const
{
    if (m_kind != other.m_kind) {
        return false;
    }
    for (int i = 0; i < 24; i++) {
        if (m_data[i] != other.m_data[i]) {
            return false;
        }
    }
    return true;
}

namespace Quazal {

// operator<< -- puts an event of the game into a message
void operator<<(Message &message, const CoopGameEventBase &event)
{
    WriteValue(&message, event.m_kind);
    for (unsigned int i = 0; i < 24; i++) {
        WriteValue(&message, event.m_data[i]);
    }
}

// operator>> -- takes an event of the game from a message
void operator>>(Message &message, CoopGameEventBase &event)
{
    ReadValue(&message, event.m_kind);
    for (unsigned int i = 0; i < 24; i++) {
        ReadValue(&message, event.m_data[i]);
    }
}

} // namespace Quazal
