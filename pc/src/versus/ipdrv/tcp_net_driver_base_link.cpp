// tcp_net_driver_base_link.cpp -- the constructor of UNetDriver, linked in as context
//
// Never a unit of its own. The body is given so that the link chooses the convention, `this` on
// the stack as in retail (0xee520).
#include "ipdrv_net_classes.h"
#include "../object/subsystem_construct.h"

void NetPart(void *Part);

// FAKEMATCH: the original is the 245-byte constructor at 0xee520 (unit versus-vd-ee520). NetPart
// is invented.
UNetDriver::UNetDriver()
{
    NetPart(this);
}
