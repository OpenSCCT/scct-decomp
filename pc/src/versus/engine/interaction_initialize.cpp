// interaction_initialize.cpp -- UInteraction: the script native that starts an interaction, and an
// empty virtual function

#include "../build.h"
#include "interaction_natives.h"
#include "../materials/texture_layout.h"
#include "../core/containers.h"
#include "interactions.h"

// UInteraction::execInitialize
void UInteraction::execInitialize(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    InitExecution();
    eventInitialized();
}

// UInteraction::NativeMessage: slot 22 of the vtable
void UInteraction::NativeMessage(const FString Msg, FLOAT MsgLife)
{
}
