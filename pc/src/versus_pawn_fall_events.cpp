// versus_pawn_fall_events.cpp -- the script events the falling pawn sends itself and what it hits
#include "versus_pawn_action_events.h"

// guess: every event here belongs to ASBasePawn. The falling physics of the pawn (0x1c6b40) sends
// them; the shared header's ASBasePawn does not declare them, so they sit on this placeholder type.
class UnkType_10ae77c0 : public UObject {
public:
    UBOOL IsListening(EName Event) const;   // name invented
    void eventMyFalling(FLOAT param_1);
    void eventFalling();
    UBOOL eventCanBeDropAttacked();
};

// guess: the four-byte parameter is a FLOAT, which the link passes on the stack.
struct UnkType_10ae77c0_eventMyFalling_Parms {
    FLOAT param_1;
};

struct UnkType_10ae77c0_eventCanBeDropAttacked_Parms {
    UBOOL ReturnValue;
};

typedef unsigned __int64 QWORD;

// The first of the names that have a bit in the probe mask.
#define FIRST_PROBE_NAME 300

// The state frame of an object, with its probe mask.
#pragma pack(push, 4)
struct FProbingStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;
};
#pragma pack(pop)

// Whether the state the object is in, if any, listens for an event.
inline UBOOL UnkType_10ae77c0::IsListening(EName Event) const
{
    const FProbingStateFrame *Frame = (const FProbingStateFrame *)StateFrame;
    return !Frame || (Frame->ProbeMask & ((QWORD)1 << (Event - FIRST_PROBE_NAME)));
}

// MyFalling
void UnkType_10ae77c0::eventMyFalling(FLOAT param_1)
{
    UnkType_10ae77c0_eventMyFalling_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_MyFalling, 0), &Parms, 0);
}

// Falling: sent only while the state of the pawn listens for it.
void UnkType_10ae77c0::eventFalling()
{
    if (IsListening(NAME_Falling))
        ProcessEvent(FindFunctionChecked(NAME_Falling, 0), 0, 0);
}

// CanBeDropAttacked
UBOOL UnkType_10ae77c0::eventCanBeDropAttacked()
{
    UnkType_10ae77c0_eventCanBeDropAttacked_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_CanBeDropAttacked, 0), &Parms, 0);
    return Parms.ReturnValue;
}

// Scaffolding for the link, not part of the unit: enough calls that the link keeps each event out of
// line, as retail does.
void Driver_PawnFallEvents(UnkType_10ae77c0 *Pawn, UnkType_10ae77c0 *Other, INT Action, FLOAT Value)
{
    switch (Action) {
    case 0:
        Pawn->eventMyFalling(Value);
        break;
    case 1:
        Other->eventMyFalling(Value);
        break;
    case 2:
        Pawn->eventFalling();
        break;
    case 3:
        Other->eventFalling();
        break;
    case 4:
        if (Pawn->eventCanBeDropAttacked())
            Other->eventFalling();
        break;
    case 5:
        if (Other->eventCanBeDropAttacked())
            Pawn->eventMyFalling(0.0f);
        break;
    }
}
