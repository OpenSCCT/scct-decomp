// object_natives.cpp -- functions at file offsets 0x3ee070 to 0x3f4e70.

#include "script_frame_partial.h"
#include "../object/field_partial.h"
#include "../object/class_partial.h"
#include "../core/containers_partial.h"

// UObject::execSaveConfig
void UObject::execSaveConfig(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    SaveConfig();
}

// UObject::execResetConfig
void UObject::execResetConfig(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    ResetConfig(GetClass(), L"", 1);
}

// UObject::execIsInState
void UObject::execIsInState(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(StateName);
    P_FINISH;
    if (StateFrame)
        for (UState *Test = StateFrame->StateNode; Test; Test = Test->GetSuperState())
            if (Test->GetFName() == StateName)
            {
                *(DWORD *)Result = 1;
                return;
            }
    *(DWORD *)Result = 0;
}

// UObject::execIsA
void UObject::execIsA(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(ClassName);
    P_FINISH;
    UClass *TempClass;
    for (TempClass = GetClass(); TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass->GetFName() == ClassName)
            break;
    *(DWORD *)Result = TempClass != 0;
}

// UObject::execChr
void UObject::execChr(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(i);
    P_FINISH;
    TCHAR Temp[2];
    Temp[0] = i;
    Temp[1] = 0;
    *(FString *)Result = Temp;
}

// UObject::execClassIsChildOf
void UObject::execClassIsChildOf(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UClass, TestClass);
    P_GET_OBJECT(UClass, ParentClass);
    P_FINISH;
    *(DWORD *)Result = (ParentClass && TestClass) ? TestClass->IsChildOf(ParentClass) : 0;
}

// UObject::execGetStateName
void UObject::execGetStateName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FName *)Result = (StateFrame && StateFrame->StateNode) ? StateFrame->StateNode->GetFName()
                                                              : FName(NAME_None);
}

// UObject::execGotoLabel
void UObject::execGotoLabel(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Label);
    if (!GotoLabel(Label, 0, 0))
        Stack.Logf(L"GotoLabel (%s): Label not found", *Label);
}
