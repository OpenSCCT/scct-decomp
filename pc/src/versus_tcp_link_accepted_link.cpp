// versus_tcp_link_accepted_link.cpp -- link context for callers of ATcpLink::eventAccepted
// that need the engine's own declarations. Not a unit.
#include "versus_tcp_link.h"

void Driver_tcp_accepted(ATcpLink *Link)
{
    Link->eventAccepted();
    (Link + 1)->eventAccepted();
}
