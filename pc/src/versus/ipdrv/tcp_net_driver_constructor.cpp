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
