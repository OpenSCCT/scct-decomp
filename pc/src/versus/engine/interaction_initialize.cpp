// interaction_initialize.cpp -- Interaction.Initialize, the script native that starts
// an interaction
#include "../build.h"
#include "interaction_natives.h"

// UInteraction::execInitialize
void UInteraction::execInitialize(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    InitExecution();
    eventUnnamed_114c();
}
