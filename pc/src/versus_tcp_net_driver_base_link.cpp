// versus_tcp_net_driver_base_link.cpp -- the constructor of UNetDriver, linked in as context
//
// Never a unit of its own. The body is given so that the link chooses the convention, `this` on
// the stack as in retail (0xee520).
#include "versus_ipdrv_net_classes.h"

void NetPart(void *Part);

UNetDriver::UNetDriver()
{
    NetPart(this);
}
