// versus_script_event_move_thunks.cpp -- script event thunks for the server move events.
#include "versus_pawn_action_events.h"

// Each thunk copies its parameters into a block, passes one hardcoded event name to
// UObject::FindFunctionChecked and dispatches the result through UObject::ProcessEvent. The
// event names come from those name constants. The class that owns each event is not
// identified, so every event sits on a placeholder type named after its retail address.
// guess: the parameter and result types. Only their sizes and positions are known.
class UnkType_10ab2860 : public UObject {
public:
    void eventScriptMyServerMoveWithPCRot(FLOAT param_1, FLOAT param_2, FLOAT param_3,
        FLOAT param_4, FLOAT param_5, BYTE param_6, FLOAT param_7, BYTE param_8, FLOAT param_9);
};

struct UnkType_10ab2860_eventScriptMyServerMoveWithPCRot_Parms {
    FLOAT param_1;
    FLOAT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    BYTE param_6;
    FLOAT param_7;
    BYTE param_8;
    FLOAT param_9;
};

class UnkType_10ab28e0 : public UObject {
public:
    void eventScriptMyServerMove(FLOAT param_1, FLOAT param_2, FLOAT param_3, FLOAT param_4,
        FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8, BYTE param_9, FLOAT param_10,
            BYTE param_11, FLOAT param_12);
};

struct UnkType_10ab28e0_eventScriptMyServerMove_Parms {
    FLOAT param_1;
    FLOAT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
    FLOAT param_7;
    FLOAT param_8;
    BYTE param_9;
    FLOAT param_10;
    BYTE param_11;
    FLOAT param_12;
};

class UnkType_10ab2970 : public UObject {
public:
    void eventScriptMyShortServerMove(FLOAT param_1, FLOAT param_2, FLOAT param_3, FLOAT param_4,
        FLOAT param_5, BYTE param_6, FLOAT param_7, BYTE param_8, FLOAT param_9);
};

struct UnkType_10ab2970_eventScriptMyShortServerMove_Parms {
    FLOAT param_1;
    FLOAT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    BYTE param_6;
    FLOAT param_7;
    BYTE param_8;
    FLOAT param_9;
};

// ScriptMyServerMoveWithPCRot
void UnkType_10ab2860::eventScriptMyServerMoveWithPCRot(FLOAT param_1, FLOAT param_2,
    FLOAT param_3, FLOAT param_4, FLOAT param_5, BYTE param_6, FLOAT param_7, BYTE param_8,
        FLOAT param_9)
{
    UnkType_10ab2860_eventScriptMyServerMoveWithPCRot_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    Parms.param_9 = param_9;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyServerMoveWithPCRot, 0), &Parms, 0);
}

// ScriptMyServerMove
void UnkType_10ab28e0::eventScriptMyServerMove(FLOAT param_1, FLOAT param_2, FLOAT param_3,
    FLOAT param_4, FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8, BYTE param_9,
        FLOAT param_10, BYTE param_11, FLOAT param_12)
{
    UnkType_10ab28e0_eventScriptMyServerMove_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    Parms.param_9 = param_9;
    Parms.param_10 = param_10;
    Parms.param_11 = param_11;
    Parms.param_12 = param_12;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyServerMove, 0), &Parms, 0);
}

// ScriptMyShortServerMove
void UnkType_10ab2970::eventScriptMyShortServerMove(FLOAT param_1, FLOAT param_2, FLOAT param_3,
    FLOAT param_4, FLOAT param_5, BYTE param_6, FLOAT param_7, BYTE param_8, FLOAT param_9)
{
    UnkType_10ab2970_eventScriptMyShortServerMove_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    Parms.param_9 = param_9;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyShortServerMove, 0), &Parms, 0);
}

namespace ReconstructedCallers {

// Link scaffolding, not retail code. It stands in for the retail callers of these events so
// the link gives each one its register calling convention.
INT DispatchMoveScriptEvents(UObject *Object, INT Event, INT param_1, INT param_2, INT param_3,
    BYTE param_4, FVector param_5, FVector param_6, FName param_7, FName param_8,
    FLOAT param_9)
{
    switch (Event) {
    case 0:
        static_cast<UnkType_10ab2860 *>(Object)
            ->eventScriptMyServerMoveWithPCRot(param_9, param_9, param_9, param_9, param_9,
                param_4, param_9, param_4, param_9);
        break;
    case 1:
        static_cast<UnkType_10ab28e0 *>(Object)
            ->eventScriptMyServerMove(param_9, param_9, param_9, param_9, param_9, param_9,
                param_9, param_9, param_4, param_9, param_4, param_9);
        break;
    case 2:
        static_cast<UnkType_10ab2970 *>(Object)
            ->eventScriptMyShortServerMove(param_9, param_9, param_9, param_9, param_9, param_4,
                param_9, param_4, param_9);
        break;
    }
    return 0;
}

}
