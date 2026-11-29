// versus_interaction_initialize.cpp -- Interaction.Initialize, the script native that starts
// an interaction
#include "versus_build.h"
#include "versus_interaction_natives.h"

// UInteraction::execInitialize
void UInteraction::execInitialize(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    VirtualSlot14();
    eventUnnamed_114c();
}
