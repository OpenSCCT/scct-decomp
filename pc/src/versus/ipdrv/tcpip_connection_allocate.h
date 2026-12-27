// tcpip_connection_allocate.h -- the memory of a TCP/IP connection, for a function that has it in line
#ifndef VERSUS_IPDRV_TCPIP_CONNECTION_ALLOCATE_H
#define VERSUS_IPDRV_TCPIP_CONNECTION_ALLOCATE_H

#include "tcp_net_classes.h"

inline void *UTcpipConnection::operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags)
{
    return StaticAllocateObject(StaticClass(), InOuter, InName, Flags);
}

#endif // VERSUS_IPDRV_TCPIP_CONNECTION_ALLOCATE_H
