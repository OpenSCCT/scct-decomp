// versus_net_connection_destructor.cpp -- the destructor of UNetConnection
#include "versus_net_connection_types.h"

// UNetConnection::~UNetConnection
UNetConnection::~UNetConnection()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_net_connection_destructor(void *Mem, UNetDriver *Driver, FURL &URL)
{
    Escape(new (Mem) UNetConnection(Driver, URL));
}
