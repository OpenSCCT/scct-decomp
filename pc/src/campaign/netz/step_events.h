// step_events.h -- the events that the players of a co-op session send each other
//
// VIEW: CoopKeyEvent and CoopTurnEvent, to be joined with input/coop_input.h. The vtables name these
// two classes, the other names are invented.
#ifndef CAMPAIGN_NETZ_STEP_EVENTS_H
#define CAMPAIGN_NETZ_STEP_EVENTS_H

#include "../lib/quazal/message.h"

// Something that happened in the game and has to happen on every station.
class CoopGameEventBase {
public:
    // CoopGameEventBase -- an event of no kind yet
    CoopGameEventBase() {}

    // CoopGameEventBase -- a copy of another event
    CoopGameEventBase(const CoopGameEventBase &other) : m_kind(other.m_kind)
    {
        for (int i = 0; i < 24; i++) {
            m_data[i] = other.m_data[i];
        }
    }

    virtual ~CoopGameEventBase() {}

    CoopGameEventBase &operator=(const CoopGameEventBase &other);
    bool operator==(const CoopGameEventBase &other) const;

    unsigned char m_kind;               // +0x04
    unsigned char m_data[24];           // +0x05
};

// An event of the game in the queue of a step.
class CoopGameEvent : public CoopGameEventBase {
};

// A sound that a player made.
class CoopSoundEventBase {
public:
    virtual ~CoopSoundEventBase() {}

    CoopSoundEventBase &operator=(const CoopSoundEventBase &other);

    unsigned int m_value;               // +0x04
};

// A sound in the queue of a step.
class CoopSoundEvent : public CoopSoundEventBase {
};

// Something that happened to a key.
class CoopInputEvent {
public:
    virtual ~CoopInputEvent() {}

    CoopInputEvent &operator=(const CoopInputEvent &other);

    unsigned char m_key;                // +0x04
    unsigned char m_action;             // +0x05
};

// A key in the queue of a step.
class CoopKeyEvent : public CoopInputEvent {
};

// A key or a stick that turns the player.
class CoopTurnInputEvent {
public:
    virtual ~CoopTurnInputEvent() {}

    CoopTurnInputEvent &operator=(const CoopTurnInputEvent &other);

    unsigned char m_key;                // +0x04
    unsigned char m_action;             // +0x05
    float m_delta;                      // +0x08
};

// A turn in the queue of a step.
class CoopTurnEvent : public CoopTurnInputEvent {
};

namespace Quazal {

void operator<<(Message &message, const CoopGameEventBase &event);          // 0x1fea40
void operator>>(Message &message, CoopGameEventBase &event);                // 0x1fea80
void operator<<(Message &message, const CoopSoundEventBase &event);
void operator>>(Message &message, CoopSoundEventBase &event);               // 0x2039e0
void operator<<(Message &message, const CoopInputEvent &event);             // 0x203940
void operator>>(Message &message, CoopInputEvent &event);
void operator<<(Message &message, const CoopTurnInputEvent &event);         // 0x203890
void operator>>(Message &message, CoopTurnInputEvent &event);

} // namespace Quazal

#endif // CAMPAIGN_NETZ_STEP_EVENTS_H
