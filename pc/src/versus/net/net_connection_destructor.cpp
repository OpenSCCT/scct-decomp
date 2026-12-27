// net_connection_destructor.cpp -- the destructor of UNetConnection
#include "net_connection_types.h"
#include "../object/object_destroy.h"

// UNetConnection::~UNetConnection
UNetConnection::~UNetConnection()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_net_connection_destructor(void *Mem, UNetDriver *Driver, FURL &URL)
{
    UNetConnection *Connection = (UNetConnection *)Mem;
    Connection->UNetConnection::~UNetConnection();
    Escape(Connection);
}
