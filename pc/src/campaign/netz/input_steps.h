// input_steps.h -- the data sets of PlayerInput: what a player of a co-op session does in each step
//
// The strings of Describe name the members. The names of the classes are those of
// player_input_definition.h, the others are invented. Each data set has a base with the members, as
// its constructor shows.
// VIEW: part of the data sets of PlayerInput, to be joined with player_input_definition.h
#ifndef CAMPAIGN_NETZ_INPUT_STEPS_H
#define CAMPAIGN_NETZ_INPUT_STEPS_H

#include "step_buffers.h"
#include "step_events.h"

namespace Quazal {

// The keys that were pressed and those that were released.
class ControllerInput : public StepDataSet {
public:
    STEP_DATA_SET_FUNCTIONS()
    STEP_VALUE(unsigned int, KeyPressState, m_keyPressState)
    STEP_VALUE(unsigned int, KeyReleaseState, m_keyReleaseState)

    StepValue<unsigned int> m_keyPressState;        // +0x004
    StepValue<unsigned int> m_keyReleaseState;      // +0x158
};

// How far the sticks are pushed.
class AxisSteps : public StepDataSet {
public:
    StepValue<float> m_forward;                     // +0x004
    StepValue<float> m_lookUp;                      // +0x158
    StepValue<float> m_r;                           // +0x2ac
    StepValue<float> m_strafe;                      // +0x400
    StepValue<float> m_turn;                        // +0x554
    StepValue<float> m_u;                           // +0x6a8
};

class AxisInput : public AxisSteps {
public:
    AxisInput();
};

// The keys and the turns that reach the game as events.
class KeySteps : public StepDataSet {
public:
    STEP_DATA_SET_FUNCTIONS()
    STEP_QUEUE(CoopKeyEvent, NetKeyEvent, m_waitingKeys, m_keySteps)
    STEP_QUEUE(CoopTurnEvent, NetMouseEvent, m_waitingTurns, m_turnSteps)

    CoopKeyEvent m_netKeyEvent;                     // +0x004
    EventDeque<CoopKeyEvent> m_waitingKeys;         // +0x00c: the keys that the game has still to take
    StepQueueTable<CoopKeyEvent> m_keySteps;        // +0x024
    CoopTurnEvent m_netMouseEvent;                  // +0x484
    EventDeque<CoopTurnEvent> m_waitingTurns;       // +0x490
    StepQueueTable<CoopTurnEvent> m_turnSteps;      // +0x4a8
};

class KeyInputQueues : public KeySteps {
public:
    KeyInputQueues();
    ~KeyInputQueues();
};

// Whether the streamer of a player still loads.
class MiscSteps : public StepDataSet {
public:
    STEP_DATA_SET_FUNCTIONS()
    STEP_VALUE(unsigned int, Streaming, m_streaming)

    StepValue<unsigned int> m_streaming;            // +0x004
};

class MiscInput : public MiscSteps {
public:
    MiscInput();
};

// The sounds of a player.
class SoundEventSteps : public StepDataSet {
public:
    STEP_DATA_SET_FUNCTIONS()
    STEP_QUEUE(CoopSoundEvent, Event, m_waiting, m_steps)

    CoopSoundEvent m_event;                         // +0x004
    EventDeque<CoopSoundEvent> m_waiting;           // +0x00c: the sounds that the game has still to take
    StepQueueTable<CoopSoundEvent> m_steps;         // +0x024
};

class SoundEvents : public SoundEventSteps {
public:
    SoundEvents();
    ~SoundEvents();
};

// How loud the surroundings of a player are.
class SoundInput : public StepDataSet {
public:
    STEP_DATA_SET_FUNCTIONS()
    STEP_VALUE(float, Masking, m_masking)
    STEP_VALUE(float, Nonmasking, m_nonmasking)

    StepValue<float> m_masking;                     // +0x004
    StepValue<float> m_nonmasking;                  // +0x158
};

} // namespace Quazal

#endif // CAMPAIGN_NETZ_INPUT_STEPS_H
