// coop_input_events.h -- the keys and turns that the players of a co-op session send each other
#ifndef CAMPAIGN_NETZ_COOP_INPUT_EVENTS_H
#define CAMPAIGN_NETZ_COOP_INPUT_EVENTS_H

#include "../lib/quazal/message.h"

// The events that are sent with their step. VIEW: to be joined with input/coop_input.h
class CoopInputEvent {
public:
    virtual ~CoopInputEvent() {}
};

// A key that is sent with the others of its step. The vtable names the class.
class CoopKeyEvent : public CoopInputEvent {
public:
    CoopKeyEvent() {}

    CoopKeyEvent &operator=(const CoopKeyEvent &other);
    bool operator==(const CoopKeyEvent &other) const;

    unsigned char m_key;             // +0x04
    unsigned char m_action;          // +0x05
};

// Any event of the second queue. The name is invented.
class CoopTurnInputEvent {
public:
    virtual ~CoopTurnInputEvent() {}
};

// A key or a stick that turns the player. The vtable names the class.
class CoopTurnEvent : public CoopTurnInputEvent {
public:
    CoopTurnEvent() {}

    CoopTurnEvent &operator=(const CoopTurnEvent &other);
    bool operator==(const CoopTurnEvent &other) const;

    unsigned char m_key;             // +0x04
    unsigned char m_action;          // +0x05
    float m_delta;                   // +0x08
};

namespace Quazal {

Message &operator<<(Message &message, const CoopKeyEvent &event);
Message &operator>>(Message &message, CoopKeyEvent &event);
Message &operator<<(Message &message, const CoopTurnEvent &event);
Message &operator>>(Message &message, CoopTurnEvent &event);

} // namespace Quazal

#endif // CAMPAIGN_NETZ_COOP_INPUT_EVENTS_H
