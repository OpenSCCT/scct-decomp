// versus_sbase_backpack_mate_link.cpp -- the script event the backpack interaction sends, linked in
// as context for it. Never a unit of its own.
#include "versus_sbase_defense_engine.h"

// ASBackPackInteraction::eventReplicateMate (0x1b9a70, recorded as
// versus-script-event-replicate-mate-1b9a70)
__declspec(noinline) void ASBackPackInteraction::eventReplicateMate(ASBasePawn *Mate)
{
    ASMateInteraction_eventReplicateMate_Parms Parms;
    Parms.Mate = Mate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}
