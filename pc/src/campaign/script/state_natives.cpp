// state_natives.cpp -- states of a script object: labels, transitions and probe functions
#include "script_frame.h"
#include "../object/class.h"
#include "../object/field_iterator.h"

// A label of a state's code. The table of them stands in the bytecode and ends with an entry without a name.
struct FLabelEntry {
    FName Name;
    INT   Offset;       // in UStruct::Script
};

// UObject::GotoLabel: the state code goes on at a label, in this state or one it extends
UBOOL UObject::GotoLabel(FName Label, INT Option2, INT Option3)
{
    if (StateFrame) {
        if (Label != NAME_None) {
            UState *State = StateFrame->StateNode;
            while (State) {
                if (State->LabelTableOffset != MAXWORD) {
                    for (FLabelEntry *Entry = (FLabelEntry *)&State->Script(State->LabelTableOffset);
                         Entry->Name != NAME_None; Entry++) {
                        if (Entry->Name == Label) {
                            StateFrame->LatentAction = 0;
                            StateFrame->Node = State;
                            StateFrame->Code = &State->Script(Entry->Offset);
                            return 1;
                        }
                    }
                }
                FName StateName = State->GetFName();
                State = State->GetSuperState();
                if (Option3 && State && StateName != State->GetFName())
                    State = FindState(State->GetFName());
            }
        }
        if (!Option2) {
            StateFrame->LatentAction = 0;
            StateFrame->Code = 0;
        }
    }
    return 0;
}

// UObject::execGotoState: enters a state of the script, at a label if one is given
void UObject::execGotoState(FFrame &Stack, RESULT_DECL)
{
    FName CurrentStateName = StateFrame && StateFrame->StateNode != Class ? StateFrame->StateNode->GetFName()
                                                                          : FName(NAME_None);
    P_GET_NAME_OPTX(S, CurrentStateName);
    P_GET_NAME(L);
    P_FINISH;
    INT Result1 = 1;
    if (S != CurrentStateName && (S != NAME_Auto || CurrentStateName == NAME_None))
        Result1 = GotoState(S);
    if (Result1 == 1) {
        if (!GotoLabel(L == NAME_None ? FName(NAME_Begin) : L, 0, 0) && L != NAME_None)
            Stack.Logf(L"GotoState (%s %s): Label not found", *S, *L);
    } else if (Result1 == 0) {
        if (S != NAME_None && S != NAME_Auto)
            Stack.Logf(L"GotoState (%s %s): State not found", *S, *L);
    }
}

// UObject::execEnable: lets a probe function of the state run again
void UObject::execEnable(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(N);
    if (N.GetIndex() >= NAME_ProbeFirst && N.GetIndex() < NAME_ProbeEnd && StateFrame) {
        unsigned __int64 BaseProbeMask =
            (Class->ProbeMask | StateFrame->StateNode->ProbeMask) & StateFrame->StateNode->IgnoreMask;
        StateFrame->ProbeMask |= BaseProbeMask & ((unsigned __int64)1 << (N.GetIndex() - NAME_ProbeFirst));
    } else {
        Stack.Logf(L"Enable: '%s' is not a probe function", *N);
    }
    P_FINISH;
}

// UObject::execDisable: switches a probe function of the state off
void UObject::execDisable(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(N);
    P_FINISH;
    if (N.GetIndex() >= NAME_ProbeFirst && N.GetIndex() < NAME_ProbeEnd && GetStateFrame())
        GetStateFrame()->ProbeMask &= ~((unsigned __int64)1 << (N.GetIndex() - NAME_ProbeFirst));
    else
        Stack.Logf(L"Enable: '%s' is not a probe function", *N);
}

// TFieldIterator<UState>::TFieldIterator: UObject::GotoState looks for the state marked auto with it
template TFieldIterator<UState>::TFieldIterator(UStruct *InStruct);
