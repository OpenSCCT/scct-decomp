// versus_lan_client_events_link.cpp -- link context, not recorded: the script event an
// SLANClientLink raises, kept out of line as in retail
#include "versus_lan_links.h"

// ASLANClientLink::eventEventSLANClientLink
__declspec(noinline) void ASLANClientLink::eventEventSLANClientLink(BYTE EventType)
{
    SLANClientLink_eventEventSLANClientLink_Parms Parms;
    Parms.EventType = EventType;
    ProcessEvent(FindFunctionChecked(NAME_EventSLANClientLink), &Parms, 0);
}
