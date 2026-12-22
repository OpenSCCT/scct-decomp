// versus_net_connection_flush_link.cpp -- context for UNetConnection::FlushNet
//
// Never a unit of its own. The bodies are retail's; retail inlines the array routines in FlushNet
// (0x44e0 and 0x4550) and calls PreSend (0x10df70), and noinline stands for the calls this link
// does not have.
#include "versus_net_connection_types.h"

// 0x4550
void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// 0x10df70
__declspec(noinline) void UNetConnection::PreSend(INT SizeBits)
{
    if (Out.GetNumBits() + SizeBits + 1 > MaxPacket)
        FlushNet();
    if (Out.GetNumBits() == 0)
        Out.WriteInt(OutPacketId, MAX_PACKETID);
}
