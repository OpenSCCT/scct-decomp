// net_connection_pre_send_link.cpp -- UNetConnection::PreSend, linked in as context
//
// Never a unit of its own. The body is recorded in net/net_connection_empty_entries.cpp under
// another file's class; it stands apart because retail inlines it in some callers and calls it in
// others.
#include "net_connection_types.h"

// 0x10df70
void UNetConnection::PreSend(INT SizeBits)
{
    if (Out.GetNumBits() + SizeBits + 1 > MaxPacket)
        FlushNet();
    if (Out.GetNumBits() == 0)
        Out.WriteInt(OutPacketId, MAX_PACKETID);
}

// Scaffolding for the link.
void Driver_net_connection_pre_send(UNetConnection *C, UNetConnection *D, INT N)
{
    C->PreSend(N);
    D->PreSend(N * 2);
}
