// versus_sbase_replicate_mate_link.cpp -- the script event the interactions with a teammate send,
// linked in as context for them. Never a unit of its own.
#include "versus_sbase_defense_engine.h"

// ASHealMateInteraction::eventReplicateMate (0x1b9a70, recorded as
// versus-script-event-replicate-mate-1b9a70)
__declspec(noinline) void ASHealMateInteraction::eventReplicateMate(ASBasePawn *Mate)
{
    ASMateInteraction_eventReplicateMate_Parms Parms;
    Parms.Mate = Mate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}
