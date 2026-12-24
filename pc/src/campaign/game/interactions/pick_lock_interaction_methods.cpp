// pick_lock_interaction_methods.cpp -- AEPickLockInteraction: picks a lock
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "pick_lock_interaction.h"

// AEPickLockInteraction::execshittyInterInitInteract: script native. Starts the interaction for a
// character.
void AEPickLockInteraction::execshittyInterInitInteract(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AController, Instigator);
    P_FINISH;
    InitInteract(Instigator, 0);
}
