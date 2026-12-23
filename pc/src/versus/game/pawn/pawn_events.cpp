// pawn_events.cpp -- script event thunks the pawn action code calls.
#include "pawn_action_events.h"

// guess: every event here belongs to ASBasePawn. ASBasePawn::ExecuteAction and the pawn
// movement code beside it call them on the pawn itself. The shared header's ASBasePawn does
// not declare them, so they sit on this placeholder type until that header gains them.
class UnkType_10ae7530 : public UObject {
public:
    void eventRemoveBTWArmControl();
    void eventAnimateBTW();
    void eventExecuteActionForGoggle(INT param_1);
    void eventTopPipeCrouch(INT param_1);
    void eventOrthoPipeH(INT param_1);
    void eventRestoreSkins();
    void eventNoGE();
    void eventTopSynchro();
    void eventDropAttack(INT param_1);
    void eventStickyBlast(INT param_1);
};

// guess: the single four-byte parameter of each one-parameter event is an INT.
struct UnkType_10ae7530_eventExecuteActionForGoggle_Parms {
    INT param_1;
};

struct UnkType_10ae7530_eventTopPipeCrouch_Parms {
    INT param_1;
};

struct UnkType_10ae7530_eventOrthoPipeH_Parms {
    INT param_1;
};

struct UnkType_10ae7530_eventDropAttack_Parms {
    INT param_1;
};

struct UnkType_10ae7530_eventStickyBlast_Parms {
    INT param_1;
};

// RemoveBTWArmControl
void UnkType_10ae7530::eventRemoveBTWArmControl()
{
    ProcessEvent(FindFunctionChecked(NAME_RemoveBTWArmControl, 0), 0, 0);
}

// AnimateBTW
void UnkType_10ae7530::eventAnimateBTW()
{
    ProcessEvent(FindFunctionChecked(NAME_AnimateBTW, 0), 0, 0);
}

// ExecuteActionForGoggle
void UnkType_10ae7530::eventExecuteActionForGoggle(INT param_1)
{
    UnkType_10ae7530_eventExecuteActionForGoggle_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_ExecuteActionForGoggle, 0), &Parms, 0);
}

// TopPipeCrouch
void UnkType_10ae7530::eventTopPipeCrouch(INT param_1)
{
    UnkType_10ae7530_eventTopPipeCrouch_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_TopPipeCrouch, 0), &Parms, 0);
}

// OrthoPipeH
void UnkType_10ae7530::eventOrthoPipeH(INT param_1)
{
    UnkType_10ae7530_eventOrthoPipeH_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_OrthoPipeH, 0), &Parms, 0);
}

// RestoreSkins
void UnkType_10ae7530::eventRestoreSkins()
{
    ProcessEvent(FindFunctionChecked(NAME_RestoreSkins, 0), 0, 0);
}

// NoGE
void UnkType_10ae7530::eventNoGE()
{
    ProcessEvent(FindFunctionChecked(NAME_NoGE, 0), 0, 0);
}

// TopSynchro
void UnkType_10ae7530::eventTopSynchro()
{
    ProcessEvent(FindFunctionChecked(NAME_TopSynchro, 0), 0, 0);
}

// DropAttack
void UnkType_10ae7530::eventDropAttack(INT param_1)
{
    UnkType_10ae7530_eventDropAttack_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_DropAttack, 0), &Parms, 0);
}

// StickyBlast
void UnkType_10ae7530::eventStickyBlast(INT param_1)
{
    UnkType_10ae7530_eventStickyBlast_Parms Parms;
    Parms.param_1 = param_1;
    ProcessEvent(FindFunctionChecked(NAME_StickyBlast, 0), &Parms, 0);
}

namespace ReconstructedCallers {

// Scaffolding for the link: stands in for ASBasePawn::ExecuteAction and the movement functions that
// send these events.
void DispatchPawnScriptEvents(UnkType_10ae7530 *Pawn, INT Action, INT param_1)
{
    switch (Action) {
    case 0:
        Pawn->eventRemoveBTWArmControl();
        break;
    case 1:
        Pawn->eventAnimateBTW();
        break;
    case 2:
        Pawn->eventExecuteActionForGoggle(param_1);
        break;
    case 3:
        Pawn->eventTopPipeCrouch(param_1);
        break;
    case 4:
        Pawn->eventOrthoPipeH(param_1);
        break;
    case 5:
        Pawn->eventRestoreSkins();
        break;
    case 6:
        Pawn->eventNoGE();
        break;
    case 7:
        Pawn->eventTopSynchro();
        break;
    case 8:
        Pawn->eventDropAttack(param_1);
        break;
    case 9:
        Pawn->eventStickyBlast(param_1);
        break;
    }
}

}
