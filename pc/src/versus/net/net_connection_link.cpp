// net_connection_link.cpp -- the constructor of UNetConnection, linked in as context
//
// Never a unit of its own.
#include "../ipdrv/tcpip_connection.h"
#include "../core/app_memzero.h"

// FAKEMATCH: stands for retail's constructor at 0x10c960, which also builds the packet buffers and
// the channel lists. The assembly of appMemzero keeps every argument on the stack, as there.
__declspec(noinline) UNetConnection::UNetConnection(UNetDriver *InDriver, const FURL &InURL)
    : State(USOCK_Invalid), URL(InURL), Out(0), SendBunchHeader(64)
{
    Driver = InDriver;
    MaxPacket = 0;
    appMemzero(Channels, sizeof(Channels));
}
