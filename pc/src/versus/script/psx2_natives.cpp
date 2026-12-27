// psx2_natives.cpp -- PlayStation 2 natives of Core.Object
//
// The service of the console does not exist here. Each native reads its parameters and answers 0.
// The names of the two structures are guesses from the names of the natives. Their members follow
// from the frame of the function.
#include "core_natives.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

struct FPSX2NetCnfCombination {
    INT Number;
    INT Status;
    FString unk_08;
    FString unk_14;
    FString unk_20;
    ~FPSX2NetCnfCombination();
};

// FPSX2NetCnfCombination::~FPSX2NetCnfCombination
FPSX2NetCnfCombination::~FPSX2NetCnfCombination() {}

struct FPSX2NetCtlStatus {
    INT Status;
    INT Error;
    FString unk_08;
    FString unk_14;
    INT unk_20[4];
    ~FPSX2NetCtlStatus();
};

// FPSX2NetCtlStatus::~FPSX2NetCtlStatus
FPSX2NetCtlStatus::~FPSX2NetCtlStatus() {}

// UObject::execPSX2McCheckPort
void UObject::execPSX2McCheckPort(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT_REF(Port0);
    P_GET_INT_REF(Port1);
    P_FINISH;
    *(UBOOL *)Result = 0;
}

// UObject::execPSX2DNASProgress
void UObject::execPSX2DNASProgress(FFrame &Stack, RESULT_DECL)
{
    INT Progress = 0;
    GPropAddr = 0;
    Stack.Step(Stack.Object, &Progress);
    if (GPropObject)
        GPropObject->NetDirty(GProperty);
    P_FINISH;
    *(UBOOL *)Result = 0;
}

// UObject::execPSX2NetCnfGetCombinationList
void UObject::execPSX2NetCnfGetCombinationList(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(List);
    P_FINISH;
    *(UBOOL *)Result = 0;
}

// UObject::execPSX2NetCnfGetCombination
void UObject::execPSX2NetCnfGetCombination(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_GET_STRUCT_REF(FPSX2NetCnfCombination, Combination);
    P_FINISH;
    *(UBOOL *)Result = 0;
}

// UObject::execPSX2NetCtlGetStatus
void UObject::execPSX2NetCtlGetStatus(FFrame &Stack, RESULT_DECL)
{
    P_GET_STRUCT_REF(FPSX2NetCtlStatus, Status);
    P_FINISH;
    *(UBOOL *)Result = 0;
}

// Scaffolding for the link, not part of the units.
void Driver_psx2(Native *Out)
{
    Escape(&GPropObject);
    Escape(&GProperty);
    Escape(GNatives);
    *Out++ = &UObject::execPSX2McCheckPort;
    *Out++ = &UObject::execPSX2DNASProgress;
    *Out++ = &UObject::execPSX2NetCnfGetCombinationList;
    *Out++ = &UObject::execPSX2NetCnfGetCombination;
    *Out++ = &UObject::execPSX2NetCtlGetStatus;
}
