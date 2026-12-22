// versus_tcpip_connection_base_link.cpp -- the constructor of UNetConnection, linked in as context
//
// Never a unit of its own. The body is given so that the link chooses the convention, `this` on
// the stack as in retail (0x10c860).
#include "versus_ipdrv_net_classes.h"

void NetPart(void *Part);

UNetConnection::UNetConnection()
{
    NetPart(this);
}
