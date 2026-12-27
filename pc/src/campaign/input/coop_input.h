// coop_input.h -- the events that UInput sends through the PlayerInput object of a co-op session
//
// The names are invented.
#ifndef CAMPAIGN_INPUT_COOP_INPUT_H
#define CAMPAIGN_INPUT_COOP_INPUT_H

#include "../../unreal_types.h"

// Something that happened to a key.
class CoopInputEvent {
public:
    virtual ~CoopInputEvent() {}
};

// A key that is sent with the others of its step.
class CoopKeyEvent : public CoopInputEvent {
public:
    CoopKeyEvent() {}
    CoopKeyEvent(BYTE InKey, BYTE InAction) : Key(InKey), Action(InAction) {}

    BYTE Key;
    BYTE Action;
};

// Any event of the second queue.
class CoopTurnInputEvent {
public:
    virtual ~CoopTurnInputEvent() {}
};

// A key that is sent with how long it was held.
class CoopTurnEvent : public CoopTurnInputEvent {
public:
    CoopTurnEvent() {}
    CoopTurnEvent(BYTE InKey, BYTE InAction, FLOAT InDelta) : Key(InKey), Action(InAction), Delta(InDelta) {}

    BYTE  Key;
    BYTE  Action;
    FLOAT Delta;
};

// The co-op session as the log of the input reads it. The names are invented.
class CoopStepClock {
public:
    BYTE unk_0[0x5c];
    INT  CurrentStep;       // 0x5c, "CS" in the log
    INT  InputStep;         // 0x60, "IS" in the log
};

extern CoopStepClock *GCoopStepClock;                               // 0x111f55a4

// The keys and axes of the co-op session in the log of the sent and the played input. The names are invented.
void LogRecordedInput(DWORD Keys, INT Action);                      // 0x5e1c0
void LogPlayedInput(DWORD Keys, UBOOL bRemote, INT Action);         // 0x5e280

#endif // CAMPAIGN_INPUT_COOP_INPUT_H
