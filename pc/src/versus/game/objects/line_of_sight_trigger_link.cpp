// line_of_sight_trigger_link.cpp -- the event the line-of-sight trigger sends
//
// Linked beside game/objects/line_of_sight_trigger.cpp. The body is retail's.
#include "../../actor/actor_tick_layout.h"

struct ALineOfSightTrigger_eventPlayerSeesMe_Parms {
    APlayerController *Player;
};

// ALineOfSightTrigger::eventPlayerSeesMe, 0x131350
void ALineOfSightTrigger::eventPlayerSeesMe(APlayerController *Player)
{
    ALineOfSightTrigger_eventPlayerSeesMe_Parms Parms;
    Parms.Player = Player;
    ProcessEvent(FindFunctionChecked(NAME_PlayerSeesMe, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_PlayerSeesMe(ALineOfSightTrigger *A, ALineOfSightTrigger *B, APlayerController *Player)
{
    A->eventPlayerSeesMe(Player);
    B->eventPlayerSeesMe(Player);
}
