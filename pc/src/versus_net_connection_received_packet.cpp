// versus_net_connection_received_packet.cpp -- UNetConnection::ReceivedPacket: acknowledgements and
// bunches out of one packet
#include "versus_net_connection_types.h"

#define SILENCE_SECONDS 1.0             // name invented

// UNetConnection::ReceivedPacket
void UNetConnection::ReceivedPacket(FBitReader &Reader)
{
    if (Reader.IsError())
        return;

    if (Driver->ServerConnection == this) {
        DOUBLE Silence = Driver->Time - LastReceiveTime;
        if (Silence >= SILENCE_SECONDS && Actor)
            Actor->eventUnknown83f93(Silence);
    }
    LastReceiveTime = Driver->Time;

    INT PacketId = MakeRelative(Reader.ReadInt(MAX_PACKETID), InPacketId, MAX_PACKETID);
    if (PacketId > InPacketId) {
        InLossAcc += PacketId - InPacketId - 1;
        InPacketId = PacketId;
    } else {
        InOrdAcc++;
    }
    SendAck(PacketId, 1);

    while (!Reader.AtEnd() && State != USOCK_Closed && State != USOCK_Timeout) {
        UBOOL IsAck = Reader.ReadBit();
        if (Reader.IsError())
            return;
        if (IsAck) {
            INT AckPacketId = MakeRelative(Reader.ReadInt(MAX_PACKETID), OutAckPacketId,
                                           MAX_PACKETID);
            if (Reader.IsError())
                return;
            if (AckPacketId > OutAckPacketId) {
                for (INT NakPacketId = OutAckPacketId + 1; NakPacketId < AckPacketId;
                     NakPacketId++, OutLossAcc++)
                    ReceivedNak(NakPacketId);
                OutAckPacketId = AckPacketId;
            }
            INT Index = AckPacketId & (LAG_PACKETS - 1);
            if (OutLagPacketId[Index] == AckPacketId) {
                FLOAT NewLag = Driver->Time - OutLagTime[Index] - FrameTime * 0.5;
                LagAcc += NewLag;
                LagCount++;
            }
            for (INT i = OpenChannels.Num() - 1; i >= 0; i--) {
                UChannel *Channel = OpenChannels(i);
                for (FOutBunch *OutBunch = Channel->OutRec; OutBunch; OutBunch = OutBunch->Next) {
                    if (OutBunch->PacketId == AckPacketId) {
                        OutBunch->ReceivedAck = 1;
                        if (OutBunch->bOpen)
                            Channel->OpenAcked = 1;
                    }
                }
                if (Channel->OpenPacketId == AckPacketId)
                    Channel->OpenAcked = 1;
                Channel->ReceivedAcks();
            }
        } else {
            FInBunch Bunch(this);
            BYTE bControl = Reader.ReadBit();
            Bunch.PacketId = PacketId;
            Bunch.bOpen = bControl ? Reader.ReadBit() : 0;
            Bunch.bClose = bControl ? Reader.ReadBit() : 0;
            Bunch.bReliable = Reader.ReadBit();
            Bunch.ChIndex = Reader.ReadInt(MAX_CHANNELS);
            Bunch.ChSequence = Bunch.bReliable
                ? MakeRelative(Reader.ReadInt(MAX_CHSEQUENCE), InReliable[Bunch.ChIndex],
                               MAX_CHSEQUENCE)
                : 0;
            Bunch.ChType = (Bunch.bReliable || Bunch.bOpen) ? Reader.ReadInt(CHTYPE_MAX)
                                                            : CHTYPE_None;
            INT BunchDataBits = Reader.ReadInt(MaxPacket);
            if (Reader.IsError())
                return;
            Bunch.SetData(Reader, BunchDataBits);
            if (Reader.IsError())
                return;

            UChannel *Channel = Channels[Bunch.ChIndex];
            if (!Channel && !Channels[0]
                && (Bunch.ChIndex != 0 || Bunch.ChType != CHTYPE_Control))
                return;
            if (Bunch.bReliable
                && BestSignedDifference(Bunch.ChSequence, InReliable[Bunch.ChIndex],
                                        MAX_CHSEQUENCE) <= 0)
                continue;
            if (!Bunch.bReliable && (!Bunch.bOpen || !Bunch.bClose)
                && (!Channel || Channel->OpenPacketId == INDEX_NONE))
                continue;

            if (!Channel) {
                if (!UChannel::IsKnownChannelType(Bunch.ChType))
                    return;
                Channel = CreateChannel((EChannelType)Bunch.ChType, 0, Bunch.ChIndex);
                if (!Driver->Notify->NotifyAcceptingChannel(Channel)) {
                    FOutBunch CloseBunch(Channel, 1);
                    CloseBunch.bReliable = 1;
                    Channel->SendBunch(&CloseBunch, 0);
                    FlushNet();
                    delete Channel;
                    if (Bunch.ChIndex == 0)
                        State = USOCK_Closed;
                    continue;
                }
            }
            if (Bunch.bOpen) {
                Channel->OpenPacketId = PacketId;
                Channel->OpenAcked = 1;
            }
            Channel->ReceivedRawBunch(Bunch);
            InBunAcc++;
            if (!Driver->ServerConnection && Bunch.ArIsCriticalError)
                State = USOCK_Closed;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_net_connection_received_packet(UNetConnection *First, UNetConnection *Second,
                                           FBitReader &Reader)
{
    First->ReceivedPacket(Reader);
    Second->ReceivedPacket(Reader);
}
