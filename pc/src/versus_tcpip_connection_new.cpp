// versus_tcpip_connection_new.cpp -- the memory of a TcpipConnection
#include "versus_tcpip_connection.h"

// UTcpipConnection::operator new
void *UTcpipConnection::operator new(unsigned int, UObject *Outer, FName Name, DWORD SetFlags)
{
    return StaticAllocateObject(&PrivateStaticClass, Outer, Name, SetFlags, 0, GError, 0, 0);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);
extern UObject *GObjTransientPkg;

void Driver_TcpipConnectionNew()
{
    Escape(UTcpipConnection::operator new(0, GObjTransientPkg));
    Escape(UTcpipConnection::operator new(0, GObjTransientPkg));
}
