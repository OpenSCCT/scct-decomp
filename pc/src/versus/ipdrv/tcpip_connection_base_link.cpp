// tcpip_connection_base_link.cpp -- the constructor of UNetConnection, linked in as context
//
// Never a unit of its own. The stand-in body lets the link choose the convention, `this`
// on the stack as in retail (0x10c860).
#include "ipdrv_net_classes.h"

void NetPart(void *Part);

// FAKEMATCH: the original is the constructor at 0x10c860, which builds the URL and three bit
// writers and clears the members from +0x26e4. NetPart is invented.
UNetConnection::UNetConnection()
    : Out(0), SendBunchHeader(64)
{
    NetPart(this);
}
