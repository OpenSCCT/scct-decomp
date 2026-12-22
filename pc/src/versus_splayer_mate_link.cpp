// versus_splayer_mate_link.cpp -- the script event the search for a team mate sends, linked in as
// context
//
// Never a unit of its own: the search takes the event's register convention from this body.
#include "versus_splayer_mate_layout.h"

// SendZipPToServer
void ASBasePawn::eventSendZipPToServer()
{
    ProcessEvent(FindFunctionChecked(NAME_SendZipPToServer, 0), 0, 0);
}
