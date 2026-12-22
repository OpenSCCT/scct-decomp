// versus_controller_goto_state.cpp -- Engine.Controller.GotoState
#include "versus_core_natives.h"

class AController : public UObject {
public:
    DECLARE_NATIVE(execGotoState)

    BYTE  unk_28[0x2f8 - 0x28];
    FName PreviousState;        // +0x2f8
};

// AController::execGotoState: as UObject's, and it remembers the state it leaves.
void AController::execGotoState(FFrame &Stack, RESULT_DECL)
{
    FName CurrentStateName = StateFrame && StateFrame->StateNode != Class
        ? StateFrame->StateNode->GetFName() : FName(NAME_None);
    FName NewStateName = CurrentStateName;
    Stack.Step(Stack.Object, &NewStateName);
    P_GET_NAME(Label);
    P_GET_UBOOL(bDontSaveCurrentState);
    P_FINISH;

    INT Outcome = 1;
    if (NewStateName != CurrentStateName)
        Outcome = GotoState(NewStateName);
    if (Outcome == 1) {
        if (!bDontSaveCurrentState)
            PreviousState = CurrentStateName;
        if (!GotoLabel(Label == NAME_None ? FName(NAME_Begin) : Label) && Label != NAME_None)
            Stack.Logf(L"GotoState (%s %s): Label not found", *NewStateName, *Label);
    } else if (Outcome == 0) {
        if (NewStateName != NAME_None && NewStateName != NAME_Auto)
            Stack.Logf(L"GotoState (%s %s): State not found", *NewStateName, *Label);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_f1f20()
{
    void (AController::*Function)(FFrame &, void *const) = &AController::execGotoState;
    Escape(&Function);
}
