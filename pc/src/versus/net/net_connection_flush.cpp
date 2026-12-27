// net_connection_flush.cpp -- UNetConnection::FlushNet: sends the packet being filled

#include "net_connection_types.h"

// UNetConnection::FlushNet
void UNetConnection::FlushNet()
{
    LastEnd = FBitWriterMark();
    TimeSensitive = 0;
    if (Out.GetNumBits()
        || (Driver->ServerConnection
            && Driver->Time - LastSendTime > Driver->KeepAliveTime)) {
        if (Out.GetNumBits() == 0)
            PreSend(0);
        Out.WriteBit(1);
        while (Out.GetNumBits() & 7)
            Out.WriteBit(0);
        LowLevelSend(Out.GetData(), Out.GetNumBytes());
        INT Index = OutPacketId & (LAG_PACKETS - 1);
        OutLagPacketId[Index] = OutPacketId;
        OutLagTime[Index] = Driver->Time;
        OutPacketId++;
        if (OutPacketId < 0)
            OutPacketId = 0;
        OutPktAcc++;
        LastSendTime = Driver->Time;
        Driver->QueuedBytes += Out.GetNumBytes() + PacketOverhead;
        OutByteAcc += Out.GetNumBytes() + PacketOverhead;
        InitOut();
    }
    for (INT i = 0; i < QueuedAcks.Num(); i++)
        ResendAcks.AddItem(QueuedAcks(i));
    QueuedAcks.Empty(32);
}

// Never a unit of its own. The bodies are retail's; retail inlines the array routines in FlushNet
// (0x44e0 and 0x4550) and calls PreSend (0x10df70), and noinline stands for the calls this link
// does not have.

// The link reads the functions below as context. Other sources record them.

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
