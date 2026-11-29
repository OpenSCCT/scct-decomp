// versus_script_event_wide_thunks.cpp -- script event thunks with wider parameter blocks.
#include "versus_pawn_action_events.h"

// Each thunk copies its parameters into a block, passes one hardcoded event name to
// UObject::FindFunctionChecked and dispatches the result through UObject::ProcessEvent. The
// event names come from those name constants. The class that owns each event is not
// identified, so every event sits on a placeholder type named after its retail address.
// guess: the parameter and result types. Only their sizes and positions are known.
class UnkType_10a64430 : public UObject {
public:
    void eventMoveFocused(INT param_1, INT param_2, INT param_3, FLOAT param_4, FLOAT param_5,
        FLOAT param_6, FLOAT param_7);
};

struct UnkType_10a64430_eventMoveFocused_Parms {
    INT param_1;
    INT param_2;
    INT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
    FLOAT param_7;
};

class UnkType_10a86140 : public UObject {
public:
    void eventTakeDamage(INT param_1, INT param_2, FLOAT param_3, FLOAT param_4, FLOAT param_5,
        FLOAT param_6, FLOAT param_7, FLOAT param_8, BYTE param_9, FLOAT param_10);
};

struct UnkType_10a86140_eventTakeDamage_Parms {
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
};

class UnkType_10a86540 : public UObject {
public:
    void eventClientShake(INT param_1, INT param_2, INT param_3, FLOAT param_4, FLOAT param_5,
        FLOAT param_6);
};

struct UnkType_10a86540_eventClientShake_Parms {
    INT param_1;
    INT param_2;
    INT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
};

class UnkType_10aa2bc0 : public UObject {
public:
    void eventSpawnCam(INT param_1, INT param_2, FLOAT param_3, FLOAT param_4, FLOAT param_5,
        FLOAT param_6, FLOAT param_7, FLOAT param_8, FLOAT param_9, FLOAT param_10);
};

struct UnkType_10aa2bc0_eventSpawnCam_Parms {
    INT param_1;
    INT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
    FLOAT param_7;
    FLOAT param_8;
    FLOAT param_9;
    FLOAT param_10;
};

class UnkType_10aa2c70 : public UObject {
public:
    void eventBroadcastTeamLocalizedMessage(BYTE param_1, INT param_2, INT param_3, FLOAT param_4,
        FLOAT param_5, FLOAT param_6);
};

struct UnkType_10aa2c70_eventBroadcastTeamLocalizedMessage_Parms {
    BYTE param_1;
    INT param_2;
    INT param_3;
    FLOAT param_4;
    FLOAT param_5;
    FLOAT param_6;
};

class UnkType_10aa3410 : public UObject {
public:
    void eventGoInSmoke(FLOAT param_1, FLOAT param_2, FLOAT param_3, FLOAT param_4);
};

struct UnkType_10aa3410_eventGoInSmoke_Parms {
    FLOAT param_1;
    FLOAT param_2;
    FLOAT param_3;
    FLOAT param_4;
};

class UnkType_10ae7720 : public UObject {
public:
    INT eventMyNotifyLanded(FLOAT param_1, FLOAT param_2, FLOAT param_3, FLOAT param_4,
        FLOAT param_5);
};

struct UnkType_10ae7720_eventMyNotifyLanded_Parms {
    FLOAT param_1;
    FLOAT param_2;
    FLOAT param_3;
    FLOAT param_4;
    FLOAT param_5;
    INT ReturnValue;
};

// MoveFocused
void UnkType_10a64430::eventMoveFocused(INT param_1, INT param_2, INT param_3, FLOAT param_4,
    FLOAT param_5, FLOAT param_6, FLOAT param_7)
{
    UnkType_10a64430_eventMoveFocused_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    Parms.param_7 = param_7;
    ProcessEvent(FindFunctionChecked(NAME_MoveFocused, 0), &Parms, 0);
}

// TakeDamage
void UnkType_10a86140::eventTakeDamage(INT param_1, INT param_2, FLOAT param_3, FLOAT param_4,
    FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8, BYTE param_9, FLOAT param_10)
{
    UnkType_10a86140_eventTakeDamage_Parms Parms;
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
    ProcessEvent(FindFunctionChecked(NAME_TakeDamage, 0), &Parms, 0);
}

// ClientShake
void UnkType_10a86540::eventClientShake(INT param_1, INT param_2, INT param_3, FLOAT param_4,
    FLOAT param_5, FLOAT param_6)
{
    UnkType_10a86540_eventClientShake_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    ProcessEvent(FindFunctionChecked(NAME_ClientShake, 0), &Parms, 0);
}

// SpawnCam
void UnkType_10aa2bc0::eventSpawnCam(INT param_1, INT param_2, FLOAT param_3, FLOAT param_4,
    FLOAT param_5, FLOAT param_6, FLOAT param_7, FLOAT param_8, FLOAT param_9, FLOAT param_10)
{
    UnkType_10aa2bc0_eventSpawnCam_Parms Parms;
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
    ProcessEvent(FindFunctionChecked(NAME_SpawnCam, 0), &Parms, 0);
}

// BroadcastTeamLocalizedMessage
void UnkType_10aa2c70::eventBroadcastTeamLocalizedMessage(BYTE param_1, INT param_2, INT param_3,
    FLOAT param_4, FLOAT param_5, FLOAT param_6)
{
    UnkType_10aa2c70_eventBroadcastTeamLocalizedMessage_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.param_6 = param_6;
    ProcessEvent(FindFunctionChecked(NAME_BroadcastTeamLocalizedMessage, 0), &Parms, 0);
}

// GoInSmoke
void UnkType_10aa3410::eventGoInSmoke(FLOAT param_1, FLOAT param_2, FLOAT param_3, FLOAT param_4)
{
    UnkType_10aa3410_eventGoInSmoke_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    ProcessEvent(FindFunctionChecked(NAME_GoInSmoke, 0), &Parms, 0);
}

// MyNotifyLanded
INT UnkType_10ae7720::eventMyNotifyLanded(FLOAT param_1, FLOAT param_2, FLOAT param_3,
    FLOAT param_4, FLOAT param_5)
{
    UnkType_10ae7720_eventMyNotifyLanded_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_MyNotifyLanded, 0), &Parms, 0);
    return Parms.ReturnValue;
}

namespace ReconstructedCallers {

// Link scaffolding, not retail code. It stands in for the retail callers of these events so
// the link gives each one its register calling convention.
INT DispatchWideScriptEvents(UObject *Object, INT Event, INT param_1, INT param_2, INT param_3,
    BYTE param_4, FLOAT param_5)
{
    switch (Event) {
    case 0:
        static_cast<UnkType_10a64430 *>(Object)
            ->eventMoveFocused(param_1, param_1, param_1, param_5, param_5, param_5, param_5);
        break;
    case 1:
        static_cast<UnkType_10a86140 *>(Object)
            ->eventTakeDamage(param_1, param_1, param_5, param_5, param_5, param_5, param_5,
                param_5, param_4, param_5);
        break;
    case 2:
        static_cast<UnkType_10a86540 *>(Object)
            ->eventClientShake(param_1, param_1, param_1, param_5, param_5, param_5);
        break;
    case 3:
        static_cast<UnkType_10aa2bc0 *>(Object)
            ->eventSpawnCam(param_1, param_1, param_5, param_5, param_5, param_5, param_5, param_5,
                param_5, param_5);
        break;
    case 4:
        static_cast<UnkType_10aa2c70 *>(Object)
            ->eventBroadcastTeamLocalizedMessage(param_4, param_1, param_1, param_5, param_5,
                param_5);
        break;
    case 5:
        static_cast<UnkType_10aa3410 *>(Object)->eventGoInSmoke(param_5, param_5, param_5, param_5);
        break;
    case 6:
        return static_cast<UnkType_10ae7720 *>(Object)
            ->eventMyNotifyLanded(param_5, param_5, param_5, param_5, param_5);
    }
    return 0;
}

}
