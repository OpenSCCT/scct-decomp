// versus_net_connection_link.cpp -- the constructor of UNetConnection, linked in as context
//
// Never a unit of its own.
#include "versus_tcpip_connection.h"
#include "versus_app_memzero.h"

// FAKEMATCH: stands for retail's constructor at 0x10c960, which also builds the packet buffers and
// the channel lists. The assembly of appMemzero keeps every argument on the stack, as there.
__declspec(noinline) UNetConnection::UNetConnection(UNetDriver *InDriver, const FURL &InURL)
    : State(USOCK_Invalid), URL(InURL)
{
    *(UNetDriver **)&unk_30[0x38] = InDriver;
    MaxPacket = 0;
    appMemzero(&unk_c8[0xef0 - 0xc8], 0x7fc);
}
