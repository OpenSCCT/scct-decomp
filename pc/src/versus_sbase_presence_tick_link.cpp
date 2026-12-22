// versus_sbase_presence_tick_link.cpp -- the script events the presence detector sends, linked in as
// context for its tick. Never a unit of its own; each event is recorded from
// versus_script_event_thunks.cpp or versus_script_event_wide_thunks.cpp.
#include "versus_sbase_presence_tick.h"

struct ASInteractObject_eventChangePresenceDetected_Parms {
    UBOOL _b;
};

struct ASPlayerController_eventAddMessageOnHud_Parms {
    INT Message;
};

struct ASGameInfo_eventBroadcastTeamLocalizedMessage_Parms {
    BYTE Team;
    UClass *MessageClass;
    INT Switch;
    APlayerReplicationInfo *RelatedPRI_1;
    APlayerReplicationInfo *RelatedPRI_2;
    UObject *OptionalObject;
};

// ASInteractObject::eventChangePresenceDetected (0x1bd9c0)
__declspec(noinline) void ASInteractObject::eventChangePresenceDetected(UBOOL _b)
{
    ASInteractObject_eventChangePresenceDetected_Parms Parms;
    Parms._b = _b;
    ProcessEvent(FindFunctionChecked(NAME_ChangePresenceDetected, 0), &Parms, 0);
}

// ASPlayerController::eventAddMessageOnHud (0x1a2ed0)
__declspec(noinline) void ASPlayerController::eventAddMessageOnHud(INT Message)
{
    ASPlayerController_eventAddMessageOnHud_Parms Parms;
    Parms.Message = Message;
    ProcessEvent(FindFunctionChecked(NAME_AddMessageOnHud, 0), &Parms, 0);
}

// ASBasicGamePlayObject::eventAddOnHud (0x1bd9a0)
__declspec(noinline) void ASBasicGamePlayObject::eventAddOnHud()
{
    ProcessEvent(FindFunctionChecked(NAME_AddOnHud, 0), 0, 0);
}

// ASBasicGamePlayObject::eventRemoveFromHud (0x1bd980)
__declspec(noinline) void ASBasicGamePlayObject::eventRemoveFromHud()
{
    ProcessEvent(FindFunctionChecked(NAME_RemoveFromHud, 0), 0, 0);
}

// ASGameInfo::eventBroadcastTeamLocalizedMessage (0x1a2c70)
__declspec(noinline) void ASGameInfo::eventBroadcastTeamLocalizedMessage(
    BYTE Team, UClass *MessageClass, INT Switch, APlayerReplicationInfo *RelatedPRI_1,
    APlayerReplicationInfo *RelatedPRI_2, UObject *OptionalObject)
{
    ASGameInfo_eventBroadcastTeamLocalizedMessage_Parms Parms;
    Parms.Team = Team;
    Parms.MessageClass = MessageClass;
    Parms.Switch = Switch;
    Parms.RelatedPRI_1 = RelatedPRI_1;
    Parms.RelatedPRI_2 = RelatedPRI_2;
    Parms.OptionalObject = OptionalObject;
    ProcessEvent(FindFunctionChecked(NAME_BroadcastTeamLocalizedMessage, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_PresenceEvents(ASGameInfo *Game, BYTE Team, INT Switch, UObject *Object)
{
    Game->eventBroadcastTeamLocalizedMessage(Team, ASGameMessages::StaticClass(), Switch, 0, 0,
                                             Object);
}
