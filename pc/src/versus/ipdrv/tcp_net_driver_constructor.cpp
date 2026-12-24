// tcp_net_driver_constructor.cpp -- how the object system builds IpDrv.TcpNetDriver

#include "ipdrv_net_classes.h"
#include "../object/subsystem_construct.h"

// UTcpNetDriver::InternalConstructor
void UTcpNetDriver::InternalConstructor(void *X)
{
    new ((EInternal *)X) UTcpNetDriver;
}

// Scaffolding for the link, not part of the unit: the class registration holds the address.
typedef void (*FInternalConstructor)(void *X);
FInternalConstructor GInternalConstructor;

void Driver_tcp_net_driver_constructor()
{
    GInternalConstructor = UTcpNetDriver::InternalConstructor;
}

// Never a unit of its own. The body is given so that the link chooses the convention, `this` on
// the stack as in retail (0xee520).

// The link reads the functions below as context. Other sources record them.

void NetPart(void *Part);

// FAKEMATCH: the original is the 245-byte constructor at 0xee520 (unit versus-vd-ee520). NetPart
// is invented.
UNetDriver::UNetDriver()
{
    NetPart(this);
}
