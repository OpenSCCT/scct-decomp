// versus_script_event_mixed_thunks.cpp -- script event thunks with mixed parameter types.
#include "versus_pawn_action_events.h"

// Each thunk copies its parameters into a block, passes one hardcoded event name to
// UObject::FindFunctionChecked and dispatches the result through UObject::ProcessEvent. The
// event names come from those name constants. The class that owns each event is not
// identified, so every event sits on a placeholder type named after its retail address.
// guess: the parameter and result types. Only their sizes and positions are known.
class UnkType_10a81830 : public UObject {
public:
    void eventResolved(FName param_1, FName param_2);
};

struct UnkType_10a81830_eventResolved_Parms {
    FName param_1;
    FName param_2;
};

class UnkType_10a864c0 : public UObject {
public:
    void eventUntriggerEvent(FName param_1, INT param_2, INT param_3);
};

struct UnkType_10a864c0_eventUntriggerEvent_Parms {
    FName param_1;
    INT param_2;
    INT param_3;
};

class UnkType_10a86500 : public UObject {
public:
    void eventTriggerEvent(FName param_1, INT param_2, INT param_3);
};

struct UnkType_10a86500_eventTriggerEvent_Parms {
    FName param_1;
    INT param_2;
    INT param_3;
};

class UnkType_10aa2d50 : public UObject {
public:
    void eventSpawnNoiseEmitter(INT param_1, INT param_2, FVector param_3, FVector param_4,
        FLOAT param_5);
};

struct UnkType_10aa2d50_eventSpawnNoiseEmitter_Parms {
    INT param_1;
    INT param_2;
    FVector param_3;
    FVector param_4;
    FLOAT param_5;
};

class UnkType_10aa2df0 : public UObject {
public:
    void eventDamagePawn(INT param_1, INT param_2, FVector param_3, FVector param_4, FName param_5);
};

struct UnkType_10aa2df0_eventDamagePawn_Parms {
    INT param_1;
    INT param_2;
    FVector param_3;
    FVector param_4;
    FName param_5;
};

class UnkType_10ab27d0 : public UObject {
public:
    void eventSwitchMode(FName param_1);
};

struct UnkType_10ab27d0_eventSwitchMode_Parms {
    FName param_1;
};

class UnkType_10ab2800 : public UObject {
public:
    void eventChangeState(FName param_1, FName param_2, INT param_3);
};

struct UnkType_10ab2800_eventChangeState_Parms {
    FName param_1;
    FName param_2;
    INT param_3;
};

class UnkType_10ae76c0 : public UObject {
public:
    void eventChangeLedge(INT param_1, FVector param_2, FVector param_3);
};

struct UnkType_10ae76c0_eventChangeLedge_Parms {
    INT param_1;
    FVector param_2;
    FVector param_3;
};

class UnkType_10ae9590 : public UObject {
public:
    void eventAddImpact(INT param_1, FVector param_2, FVector param_3);
};

struct UnkType_10ae9590_eventAddImpact_Parms {
    INT param_1;
    FVector param_2;
    FVector param_3;
};

class UnkType_10af60b0 : public UObject {
public:
    void eventSetDesiredGlassValue(BYTE param_1, FLOAT param_2);
};

struct UnkType_10af60b0_eventSetDesiredGlassValue_Parms {
    BYTE param_1;
    FLOAT param_2;
};

// Resolved
void UnkType_10a81830::eventResolved(FName param_1, FName param_2)
{
    UnkType_10a81830_eventResolved_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_Resolved, 0), &Parms, 0);
}

// UntriggerEvent
void UnkType_10a864c0::eventUntriggerEvent(FName param_1, INT param_2, INT param_3)
{
    UnkType_10a864c0_eventUntriggerEvent_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    ProcessEvent(FindFunctionChecked(NAME_UntriggerEvent, 0), &Parms, 0);
}

// TriggerEvent
void UnkType_10a86500::eventTriggerEvent(FName param_1, INT param_2, INT param_3)
{
    UnkType_10a86500_eventTriggerEvent_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}

// SpawnNoiseEmitter
void UnkType_10aa2d50::eventSpawnNoiseEmitter(INT param_1, INT param_2, FVector param_3,
    FVector param_4, FLOAT param_5)
{
    UnkType_10aa2d50_eventSpawnNoiseEmitter_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    ProcessEvent(FindFunctionChecked(NAME_SpawnNoiseEmitter, 0), &Parms, 0);
}

// DamagePawn
void UnkType_10aa2df0::eventDamagePawn(INT param_1, INT param_2, FVector param_3, FVector param_4,
    FName param_5)
{
    UnkType_10aa2df0_eventDamagePawn_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    Parms.param_4 = param_4;
    Parms.param_5 = param_5;
    ProcessEvent(FindFunctionChecked(NAME_DamagePawn, 0), &Parms, 0);
}

// SwitchMode
void UnkType_10ab27d0::eventSwitchMode(FName param_1)
{
    UnkType_10ab27d0_eventSwitchMode_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_SwitchMode, 0), &Parms, 0);
}

// ChangeState
void UnkType_10ab2800::eventChangeState(FName param_1, FName param_2, INT param_3)
{
    UnkType_10ab2800_eventChangeState_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    ProcessEvent(FindFunctionChecked(NAME_ChangeState, 0), &Parms, 0);
}

// ChangeLedge
void UnkType_10ae76c0::eventChangeLedge(INT param_1, FVector param_2, FVector param_3)
{
    UnkType_10ae76c0_eventChangeLedge_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    ProcessEvent(FindFunctionChecked(NAME_ChangeLedge, 0), &Parms, 0);
}

// AddImpact
void UnkType_10ae9590::eventAddImpact(INT param_1, FVector param_2, FVector param_3)
{
    UnkType_10ae9590_eventAddImpact_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    Parms.param_3 = param_3;
    ProcessEvent(FindFunctionChecked(NAME_AddImpact, 0), &Parms, 0);
}

// SetDesiredGlassValue
void UnkType_10af60b0::eventSetDesiredGlassValue(BYTE param_1, FLOAT param_2)
{
    UnkType_10af60b0_eventSetDesiredGlassValue_Parms Parms;
    Parms.param_1 = param_1;
    Parms.param_2 = param_2;
    ProcessEvent(FindFunctionChecked(NAME_SetDesiredGlassValue, 0), &Parms, 0);
}

namespace ReconstructedCallers {

// Link scaffolding, not retail code. It stands in for the retail callers of these events so
// the link gives each one its register calling convention.
INT DispatchMixedScriptEvents(UObject *Object, INT Event, INT param_1, INT param_2, INT param_3,
    BYTE param_4, FVector param_5, FVector param_6, FName param_7, FName param_8,
    FLOAT param_9)
{
    switch (Event) {
    case 0:
        static_cast<UnkType_10a81830 *>(Object)->eventResolved(param_7, param_8);
        break;
    case 1:
        static_cast<UnkType_10a864c0 *>(Object)->eventUntriggerEvent(param_7, param_2, param_3);
        break;
    case 2:
        static_cast<UnkType_10a86500 *>(Object)->eventTriggerEvent(param_7, param_2, param_3);
        break;
    case 3:
        static_cast<UnkType_10aa2d50 *>(Object)
            ->eventSpawnNoiseEmitter(param_1, param_2, param_5, param_6, param_9);
        break;
    case 4:
        static_cast<UnkType_10aa2df0 *>(Object)
            ->eventDamagePawn(param_1, param_2, param_5, param_6, param_7);
        break;
    case 5:
        static_cast<UnkType_10ab27d0 *>(Object)->eventSwitchMode(param_7);
        break;
    case 6:
        static_cast<UnkType_10ab2800 *>(Object)->eventChangeState(param_7, param_8, param_3);
        break;
    case 7:
        static_cast<UnkType_10ae76c0 *>(Object)->eventChangeLedge(param_1, param_5, param_6);
        break;
    case 8:
        static_cast<UnkType_10ae9590 *>(Object)->eventAddImpact(param_1, param_5, param_6);
        break;
    case 9:
        static_cast<UnkType_10af60b0 *>(Object)->eventSetDesiredGlassValue(param_4, param_9);
        break;
    }
    return 0;
}

}
