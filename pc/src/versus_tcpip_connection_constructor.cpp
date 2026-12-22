// versus_tcpip_connection_constructor.cpp -- how the object system builds IpDrv.TcpipConnection
#include "versus_ipdrv_net_classes.h"

// UTcpipConnection::InternalConstructor
void UTcpipConnection::InternalConstructor(void *X)
{
    new ((EInternal *)X) UTcpipConnection;
}

// Scaffolding for the link, not part of the unit: the class registration holds the address.
typedef void (*FInternalConstructor)(void *X);
FInternalConstructor GInternalConstructor;

void Driver_tcpip_connection_constructor()
{
    GInternalConstructor = UTcpipConnection::InternalConstructor;
}
