// versus_net_connection_flush.cpp -- UNetConnection::FlushNet: sends the packet being filled
#include "versus_net_connection_types.h"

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
