// versus_script_event_block_thunks.cpp -- script event thunks with longer parameter blocks.
#include "versus_pawn_action_events.h"

// Each thunk copies its parameters into a block, passes one hardcoded event name to
// UObject::FindFunctionChecked and dispatches the result through UObject::ProcessEvent. The
// event names come from those name constants. The class that owns each event is not
// identified, so every event sits on a placeholder type named after its retail address.
// guess: the parameter and result types. Only their sizes and positions are known.
class UnkType_10a861c0 : public UObject {
public:
    void eventPawnTakeDamage(INT param_1, INT param_2, FLOAT param_3, FLOAT param_4, FLOAT param_5,
        FLOAT param_6, FLOAT param_7, FLOAT param_8, BYTE param_9, FLOAT param_10, FLOAT param_11);
};

struct UnkType_10a861c0_eventPawnTakeDamage_Parms {
    INT param_1;
    INT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
    FLOAT param_7;
    FLOAT param_8;
    BYTE param_9;
    FLOAT param_10;
    FLOAT param_11;
};

class UnkType_10aa2e60 : public UObject {
public:
    void eventThrowGren(INT param_1, FLOAT param_2, FLOAT param_3, FLOAT param_4, FLOAT param_5,
        FLOAT param_6, FLOAT param_7, FLOAT param_8);
};

struct UnkType_10aa2e60_eventThrowGren_Parms {
    INT param_1;
    FLOAT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
    FLOAT param_7;
    FLOAT param_8;
};

class UnkType_10aa2f90 : public UObject {
public:
    void eventSpawnMine(INT param_1, INT param_2, FLOAT param_3, FLOAT param_4, FLOAT param_5,
        FLOAT param_6, FLOAT param_7, FLOAT param_8);
};

struct UnkType_10aa2f90_eventSpawnMine_Parms {
    INT param_1;
    INT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
    FLOAT param_7;
    FLOAT param_8;
};

class UnkType_10ab2b10 : public UObject {
public:
    void eventScriptMyClientAdjustPosition(FLOAT param_1, FLOAT param_2, FLOAT param_3,
        FLOAT param_4, FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8);
};

struct UnkType_10ab2b10_eventScriptMyClientAdjustPosition_Parms {
    FLOAT param_1;
    FLOAT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
    FLOAT param_7;
    FLOAT param_8;
};

class UnkType_10ab2b80 : public UObject {
public:
    void eventScriptMyShortClientAdjustPosition(FLOAT param_1, FLOAT param_2, FLOAT param_3,
        FLOAT param_4, FLOAT param_5);
};

struct UnkType_10ab2b80_eventScriptMyShortClientAdjustPosition_Parms {
    FLOAT param_1;
    FLOAT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
};

// PawnTakeDamage
void UnkType_10a861c0::eventPawnTakeDamage(INT param_1, INT param_2, FLOAT param_3, FLOAT param_4,
    FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8, BYTE param_9, FLOAT param_10,
        FLOAT param_11)
{
    UnkType_10a861c0_eventPawnTakeDamage_Parms Parms;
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
    ProcessEvent(FindFunctionChecked(NAME_PawnTakeDamage, 0), &Parms, 0);
}

// ThrowGren
void UnkType_10aa2e60::eventThrowGren(INT param_1, FLOAT param_2, FLOAT param_3, FLOAT param_4,
    FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8)
{
    UnkType_10aa2e60_eventThrowGren_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    ProcessEvent(FindFunctionChecked(NAME_ThrowGren, 0), &Parms, 0);
}

// SpawnMine
void UnkType_10aa2f90::eventSpawnMine(INT param_1, INT param_2, FLOAT param_3, FLOAT param_4,
    FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8)
{
    UnkType_10aa2f90_eventSpawnMine_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    ProcessEvent(FindFunctionChecked(NAME_SpawnMine, 0), &Parms, 0);
}

// ScriptMyClientAdjustPosition
void UnkType_10ab2b10::eventScriptMyClientAdjustPosition(FLOAT param_1, FLOAT param_2,
    FLOAT param_3, FLOAT param_4, FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8)
{
    UnkType_10ab2b10_eventScriptMyClientAdjustPosition_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    Parms.param_8 = param_8;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyClientAdjustPosition, 0), &Parms, 0);
}

// ScriptMyShortClientAdjustPosition
void UnkType_10ab2b80::eventScriptMyShortClientAdjustPosition(FLOAT param_1, FLOAT param_2,
    FLOAT param_3, FLOAT param_4, FLOAT param_5)
{
    UnkType_10ab2b80_eventScriptMyShortClientAdjustPosition_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    ProcessEvent(FindFunctionChecked(NAME_ScriptMyShortClientAdjustPosition, 0), &Parms, 0);
}

namespace ReconstructedCallers {

// Link scaffolding, not retail code. It stands in for the retail callers of these events so
// the link gives each one its register calling convention.
INT DispatchBlockScriptEvents(UObject *Object, INT Event, INT param_1, INT param_2, INT param_3,
    BYTE param_4, FLOAT param_5)
{
    switch (Event) {
    case 0:
        static_cast<UnkType_10a861c0 *>(Object)
            ->eventPawnTakeDamage(param_1, param_1, param_5, param_5, param_5, param_5, param_5,
                param_5, param_4, param_5, param_5);
        break;
    case 1:
        static_cast<UnkType_10aa2e60 *>(Object)
            ->eventThrowGren(param_1, param_5, param_5, param_5, param_5, param_5, param_5,
                param_5);
        break;
    case 2:
        static_cast<UnkType_10aa2f90 *>(Object)
            ->eventSpawnMine(param_1, param_1, param_5, param_5, param_5, param_5, param_5,
                param_5);
        break;
    case 3:
        static_cast<UnkType_10ab2b10 *>(Object)
            ->eventScriptMyClientAdjustPosition(param_5, param_5, param_5, param_5, param_5,
                param_5, param_5, param_5);
        break;
    case 4:
        static_cast<UnkType_10ab2b80 *>(Object)
            ->eventScriptMyShortClientAdjustPosition(param_5, param_5, param_5, param_5, param_5);
        break;
    }
    return 0;
}

}
