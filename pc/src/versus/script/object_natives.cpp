// object_natives.cpp -- state, probe, property and configuration natives of
// Core.Object
#include "core_natives.h"

// UObject::execGotoState
void UObject::execGotoState(FFrame &Stack, RESULT_DECL)
{
    FName CurrentStateName = StateFrame && StateFrame->StateNode != Class
        ? StateFrame->StateNode->GetFName() : FName(NAME_None);
    FName NewStateName = CurrentStateName;
    Stack.Step(Stack.Object, &NewStateName);
    P_GET_NAME(Label);
    P_GET_UBOOL(bForceEvents);
    P_FINISH;

    INT Outcome = 1;
    if (NewStateName != CurrentStateName)
        Outcome = GotoState(NewStateName);
    if (Outcome == 1) {
        if (!GotoLabel(Label == NAME_None ? FName(NAME_Begin) : Label) && Label != NAME_None)
            Stack.Logf(L"GotoState (%s %s): Label not found", *NewStateName, *Label);
    } else if (Outcome == 0) {
        if (NewStateName != NAME_None && NewStateName != NAME_Auto)
            Stack.Logf(L"GotoState (%s %s): State not found", *NewStateName, *Label);
    }
}

// UObject::execEnable
void UObject::execEnable(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(ProbeFunc);
    if (ProbeFunc.GetIndex() >= NAME_ProbeFirst && ProbeFunc.GetIndex() < NAME_ProbeEnd
        && StateFrame) {
        QWORD BaseProbeMask = (Class->ProbeMask | StateFrame->StateNode->ProbeMask)
            & StateFrame->StateNode->IgnoreMask;
        QWORD &ProbeMask = StateFrame->ProbeMask;
        ProbeMask |= BaseProbeMask & ((QWORD)1 << (ProbeFunc.GetIndex() - NAME_ProbeFirst));
    } else {
        Stack.Logf(L"Enable: '%s' is not a probe function", *ProbeFunc);
    }
    P_FINISH;
}

// UObject::execDisable
void UObject::execDisable(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(ProbeFunc);
    P_FINISH;
    if (ProbeFunc.GetIndex() >= NAME_ProbeFirst && ProbeFunc.GetIndex() < NAME_ProbeEnd
        && StateFrame) {
        QWORD &ProbeMask = StateFrame->ProbeMask;
        ProbeMask &= ~((QWORD)1 << (ProbeFunc.GetIndex() - NAME_ProbeFirst));
    } else {
        Stack.Logf(L"Enable: '%s' is not a probe function", *ProbeFunc);
    }
}

// UObject::execObjGarbage
void UObject::execObjGarbage(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    UBOOL SavedFlag = GNoGarbageCollection;
    GNoGarbageCollection = 0;
    CollectGarbage(0x04000000);
    GNoGarbageCollection = SavedFlag;
}

// UObject::execGetPropertyText
void UObject::execGetPropertyText(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(PropName);
    P_FINISH;
    UProperty *Property = FindObjectProperty(Class, *PropName);
    if (Property && (Property->ObjectFlags & 4)) {
        TCHAR Text[1024] = L"";
        Property->ExportText(0, Text, (BYTE *)this, (BYTE *)this, 1);
        *(FString *)Result = Text;
    } else {
        *(FString *)Result = L"";
    }
}

// UObject::execSaveConfig
void UObject::execSaveConfig(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    SaveConfig(0x4000, 0, 1);
}

// UObject::execStaticSaveConfig
void UObject::execStaticSaveConfig(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    ((UObject *)Class->Defaults.Data)->SaveConfig(0x4000, 0, 1);
}

// UObject::execGetStateName
void UObject::execGetStateName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FName *)Result = StateFrame && StateFrame->StateNode ? StateFrame->StateNode->GetFName()
                                                           : FName(NAME_None);
}

// UObject::ProcessDelegate: calls the function a delegate holds, or the delegate's own body when
// it holds none
void UObject::ProcessDelegate(FName DelegateName, FScriptDelegate *Delegate, void *Parms,
                              void *Result)
{
    if (Delegate->Object && Delegate->Object->IsPendingKill()) {
        Delegate->Object = 0;
        Delegate->FunctionName = NAME_None;
    } else if (Delegate->Object) {
        UObject *Target = Delegate->Object;
        Target->ProcessEvent(Target->FindFunction(Delegate->FunctionName), Parms, Result);
        return;
    }
    ProcessEvent(FindFunction(DelegateName), Parms, Result);
}

// Scaffolding for the link, not part of the unit.
void Driver_objects(Native *Out)
{
    Escape(GNatives);
    *Out++ = &UObject::execGotoState;
    *Out++ = &UObject::execEnable;
    *Out++ = &UObject::execDisable;
    *Out++ = &UObject::execObjGarbage;
    *Out++ = &UObject::execGetPropertyText;
    *Out++ = &UObject::execSaveConfig;
    *Out++ = &UObject::execStaticSaveConfig;
    *Out++ = &UObject::execGetStateName;
}

// Scaffolding for the link, not part of the unit: ProcessDelegate is reached through the vtable.
void Driver_vtable()
{
    static UObject Object;
    Escape(&Object);
}
