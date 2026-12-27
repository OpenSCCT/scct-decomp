// net_connection_default.cpp -- UNetConnection as the class table builds it, without a driver
//
// Offsets are those of net/net_connection_types.h, which has the other constructor.

#include "../engine/viewport_classes.h"
#include "../core/archive.h"
#include "../engine/url.h"
#include "bunch_destroy.h"
#include "net_connection.h"

#pragma pack(push, 4)

#pragma pack(pop)

// UNetConnection::UNetConnection
UNetConnection::UNetConnection() : Out(0), SendBunchHeader(64) {}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NetConnection(void *Storage)
{
    UNetConnection *Connection = (UNetConnection *)Storage;
    Connection->UNetConnection::UNetConnection();
    Escape(Connection);
}

// Not a recorded source. The unit is versus-vd-a7d70, whose file names the class otherwise. The
// unwind code of the UNetConnection constructor calls this destructor.

// The link reads the functions below as context. Other sources record them.

// FURL::~FURL
FURL::~FURL() {}
