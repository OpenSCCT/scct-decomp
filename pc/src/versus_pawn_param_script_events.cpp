// versus_pawn_param_script_events.cpp -- script event wrappers of the pawn and its controller
// that take one parameter.
#include "versus_pawn_action_events.h"

// FAKEMATCH: eventExecuteActionForGoggle is a member of ASBasePawn. The header that declares
// ASBasePawn belongs to other units, so a derived stand-in class declares it here.
class ASBasePawnParamScriptEvents : public ASBasePawn {
public:
    void eventExecuteActionForGoggle(INT Action);
};

// FAKEMATCH: the four wrappers below are members of the class of APawn::Controller that declares
// these script events: AController or a class derived from it, not yet known which. A derived
// stand-in class declares them here. The parameters are not named or typed from the scripts yet:
// the callers pass a flag to the first two and a pawn to the last two.
class AControllerParamScriptEvents : public AController {
public:
    void eventTopPipeCrouch(UBOOL unk_0);
    void eventOrthoPipeH(UBOOL unk_0);
    void eventDropAttack(APawn *unk_0);
    void eventStickyBlast(APawn *unk_0);
};

struct ASBasePawn_eventExecuteActionForGoggle_Parms {
    INT Action;
};

// ASBasePawn::eventExecuteActionForGoggle
void ASBasePawnParamScriptEvents::eventExecuteActionForGoggle(INT Action)
{
    ASBasePawn_eventExecuteActionForGoggle_Parms Parms;
    Parms.Action = Action;
    ProcessEvent(FindFunctionChecked(NAME_ExecuteActionForGoggle, 0), &Parms, 0);
}

struct eventTopPipeCrouch_Parms {
    UBOOL unk_0;
};

// eventTopPipeCrouch of the controller's class.
void AControllerParamScriptEvents::eventTopPipeCrouch(UBOOL unk_0)
{
    eventTopPipeCrouch_Parms Parms;
    Parms.unk_0 = unk_0;
    ProcessEvent(FindFunctionChecked(NAME_TopPipeCrouch, 0), &Parms, 0);
}

struct eventOrthoPipeH_Parms {
    UBOOL unk_0;
};

// eventOrthoPipeH of the controller's class.
void AControllerParamScriptEvents::eventOrthoPipeH(UBOOL unk_0)
{
    eventOrthoPipeH_Parms Parms;
    Parms.unk_0 = unk_0;
    ProcessEvent(FindFunctionChecked(NAME_OrthoPipeH, 0), &Parms, 0);
}

struct eventDropAttack_Parms {
    APawn *unk_0;
};

// eventDropAttack of the controller's class.
void AControllerParamScriptEvents::eventDropAttack(APawn *unk_0)
{
    eventDropAttack_Parms Parms;
    Parms.unk_0 = unk_0;
    ProcessEvent(FindFunctionChecked(NAME_DropAttack, 0), &Parms, 0);
}

struct eventStickyBlast_Parms {
    APawn *unk_0;
};

// eventStickyBlast of the controller's class.
void AControllerParamScriptEvents::eventStickyBlast(APawn *unk_0)
{
    eventStickyBlast_Parms Parms;
    Parms.unk_0 = unk_0;
    ProcessEvent(FindFunctionChecked(NAME_StickyBlast, 0), &Parms, 0);
}

// Link scaffolding. ASBasePawn::ExecuteAction passes its own action number to the goggle event;
// the retail callers of the controller's wrappers pass APawn::Controller as the receiver.
void Driver_PawnParamScriptEvents(ASBasePawnParamScriptEvents *Pawn, APawn *Other, INT Action)
{
    switch (Action) {
    case 0:
        Pawn->eventExecuteActionForGoggle(Action);
        break;
    case 1:
        ((AControllerParamScriptEvents *)Pawn->Controller)->eventTopPipeCrouch(Pawn->bIsCrouched);
        break;
    case 2:
        ((AControllerParamScriptEvents *)Pawn->Controller)->eventOrthoPipeH(Pawn->bIsCrouched);
        break;
    case 3:
        ((AControllerParamScriptEvents *)Pawn->Controller)->eventDropAttack(Other);
        break;
    case 4:
        ((AControllerParamScriptEvents *)Pawn->Controller)->eventStickyBlast(Other);
        break;
    }
}
