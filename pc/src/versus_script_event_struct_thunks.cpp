// versus_script_event_struct_thunks.cpp -- script event thunks with structure parameters.
#include "versus_pawn_action_events.h"

// Each thunk copies its parameters into a block, passes one hardcoded event name to
// UObject::FindFunctionChecked and dispatches the result through UObject::ProcessEvent. The
// event names come from those name constants. The class that owns each event is not
// identified, so every event sits on a placeholder type named after its retail address.
// guess: the parameter and result types. Only their sizes and positions are known.
// The two parameter structures are known by size only.
struct UnkType_10ab2ad0_Parameter {
    BYTE unk_0[0x6c];
};

struct UnkType_10ae73e0_Parameter {
    BYTE unk_0[0x24];
};

class UnkType_10ab2ad0 : public UObject {
public:
    void eventScriptUnreliableReplicateBigServerMove(UnkType_10ab2ad0_Parameter param_1);
};

struct UnkType_10ab2ad0_eventScriptUnreliableReplicateBigServerMove_Parms {
    UnkType_10ab2ad0_Parameter param_1;
};

class UnkType_10ae7380 : public UObject {
public:
    void eventSendPawnActions(INT param_1, INT param_2, INT param_3, FLOAT param_4, BYTE param_5,
        FLOAT param_6, FLOAT param_7, FLOAT param_8);
};

struct UnkType_10ae7380_eventSendPawnActions_Parms {
    INT param_1;
    INT param_2;
    INT param_3;
    FLOAT param_4;
    BYTE param_5;
    FLOAT param_6;
    FLOAT param_7;
    FLOAT param_8;
};

class UnkType_10ae73e0 : public UObject {
public:
    void eventSendPawnPosition(INT param_1, UnkType_10ae73e0_Parameter param_2);
};

struct UnkType_10ae73e0_eventSendPawnPosition_Parms {
    INT param_1;
    UnkType_10ae73e0_Parameter param_2;
};

class UnkType_10ae7430 : public UObject {
public:
    void eventSendPawnPositionAndActions(INT param_1, UnkType_10ae73e0_Parameter param_2,
        FLOAT param_3, INT param_4, FLOAT param_5, BYTE param_6, FLOAT param_7, FLOAT param_8,
            FLOAT param_9);
};

struct UnkType_10ae7430_eventSendPawnPositionAndActions_Parms {
    INT param_1;
    UnkType_10ae73e0_Parameter param_2;
    FLOAT param_3;
    INT param_4;
    FLOAT param_5;
    BYTE param_6;
    FLOAT param_7;
    FLOAT param_8;
    FLOAT param_9;
};

class UnkType_10ae74b0 : public UObject {
public:
    void eventReliableSendPawnPositionAndActions(INT param_1, UnkType_10ae73e0_Parameter param_2,
        FLOAT param_3, INT param_4, FLOAT param_5, BYTE param_6, FLOAT param_7, FLOAT param_8,
            FLOAT param_9);
};

struct UnkType_10ae74b0_eventReliableSendPawnPositionAndActions_Parms {
    INT param_1;
    UnkType_10ae73e0_Parameter param_2;
    FLOAT param_3;
    INT param_4;
    FLOAT param_5;
    BYTE param_6;
    FLOAT param_7;
    FLOAT param_8;
    FLOAT param_9;
};

// ScriptUnreliableReplicateBigServerMove
void UnkType_10ab2ad0::eventScriptUnreliableReplicateBigServerMove(
    UnkType_10ab2ad0_Parameter param_1)
{
    UnkType_10ab2ad0_eventScriptUnreliableReplicateBigServerMove_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_ScriptUnreliableReplicateBigServerMove, 0), &Parms, 0);
}

// SendPawnActions
void UnkType_10ae7380::eventSendPawnActions(INT param_1, INT param_2, INT param_3, FLOAT param_4,
    BYTE param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8)
{
    UnkType_10ae7380_eventSendPawnActions_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnActions, 0), &Parms, 0);
}

// SendPawnPosition
void UnkType_10ae73e0::eventSendPawnPosition(INT param_1, UnkType_10ae73e0_Parameter param_2)
{
    UnkType_10ae73e0_eventSendPawnPosition_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPosition, 0), &Parms, 0);
}

// SendPawnPositionAndActions
void UnkType_10ae7430::eventSendPawnPositionAndActions(INT param_1,
    UnkType_10ae73e0_Parameter param_2, FLOAT param_3, INT param_4, FLOAT param_5, BYTE param_6,
        FLOAT param_7, FLOAT param_8, FLOAT param_9)
{
    UnkType_10ae7430_eventSendPawnPositionAndActions_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    Parms.param_9 = param_9;
    ProcessEvent(FindFunctionChecked(NAME_SendPawnPositionAndActions, 0), &Parms, 0);
}

// ReliableSendPawnPositionAndActions
void UnkType_10ae74b0::eventReliableSendPawnPositionAndActions(INT param_1,
    UnkType_10ae73e0_Parameter param_2, FLOAT param_3, INT param_4, FLOAT param_5, BYTE param_6,
        FLOAT param_7, FLOAT param_8, FLOAT param_9)
{
    UnkType_10ae74b0_eventReliableSendPawnPositionAndActions_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    Parms.param_9 = param_9;
    ProcessEvent(FindFunctionChecked(NAME_ReliableSendPawnPositionAndActions, 0), &Parms, 0);
}

namespace ReconstructedCallers {

// Link scaffolding, not retail code. It stands in for the retail callers of these events so
// the link gives each one its register calling convention.
INT DispatchStructScriptEvents(UObject *Object, INT Event, INT param_1, INT param_2, INT param_3,
    BYTE param_4, FLOAT param_5, UnkType_10ab2ad0_Parameter param_6,
    UnkType_10ae73e0_Parameter param_7)
{
    switch (Event) {
    case 0:
        static_cast<UnkType_10ab2ad0 *>(Object)
            ->eventScriptUnreliableReplicateBigServerMove(param_6);
        break;
    case 1:
        static_cast<UnkType_10ae7380 *>(Object)
            ->eventSendPawnActions(param_1, param_2, param_3, param_5, param_4, param_5, param_5,
                param_5);
        break;
    case 2:
        static_cast<UnkType_10ae73e0 *>(Object)->eventSendPawnPosition(param_1, param_7);
        break;
    case 3:
        static_cast<UnkType_10ae7430 *>(Object)
            ->eventSendPawnPositionAndActions(param_1, param_7, param_5, param_2, param_5, param_4,
                param_5, param_5, param_5);
        break;
    case 4:
        static_cast<UnkType_10ae74b0 *>(Object)
            ->eventReliableSendPawnPositionAndActions(param_1, param_7, param_5, param_2, param_5,
                param_4, param_5, param_5, param_5);
        break;
    }
    return 0;
}

}
