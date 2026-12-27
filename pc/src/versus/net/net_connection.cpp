// net_connection.cpp -- one end of a network game: construction, channels and sends
#include "net_connection_types.h"
#include "../engine/player_class.h"

// UNetConnection::UNetConnection
UNetConnection::UNetConnection(UNetDriver *InDriver, const FURL &InURL)
    : Driver(InDriver), State(USOCK_Invalid), URL(InURL), ProtocolVersion(1), MaxPacket(0),
      NegotiatedVer(2000), LastReceiveTime(Driver->Time),
      LastSendTime(Driver->Time), LastTickTime(Driver->Time), LastRepTime(0),
      StatUpdateTime(Driver->Time), StatPeriod(1.f), BestLag(9999.f), AvgLag(9999.f),
      LagAcc(9999.f), BestLagAcc(9999.f), Out(0), SendBunchHeader(64), InPacketId(-1),
      OutAckPacketId(-1), ClosedReason(0), unk_eec(0)
{
    CurrentNetSpeed = Driver->bLan ? GetDefault<UPlayer>()->ConfiguredLanSpeed
                                   : GetDefault<UPlayer>()->ConfiguredInternetSpeed;
    if (CurrentNetSpeed == 0)
        CurrentNetSpeed = 2600;
    else
        CurrentNetSpeed = Max<INT>(CurrentNetSpeed, 1500);
    PackageMap = new(this) UPackageMapLevel(this);
    VoiceCount = 0;
    for (INT i = 0; i < MAX_PLAYERS; i++)
        VoiceRecipients[i] = 0;
    appMemzero(Channels, sizeof(Channels));
    appMemzero(OutReliable, sizeof(OutReliable));
    appMemzero(InReliable, sizeof(InReliable));
    CurrentCipher = 0;
    CipherKeys[1] = GMovementCount;
    CipherKeys[0] = CipherKeys[1];
    CipherCountdown = 0;
    UpdateCipher();
}

// UNetConnection::Serialize
void UNetConnection::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << (UObject *&)PackageMap;
    for (INT i = 0; i < MAX_CHANNELS; i++)
        Ar << (UObject *&)Channels[i];
}

// UNetConnection::Serialize
void UNetConnection::Serialize(const TCHAR *Text, EName Event)
{
    if (Channels[0] && !Channels[0]->Closing)
    {
        FOutputDevice *Device = (UControlChannel *)Channels[0];
        Device->Serialize(Text, Event);
    }
}

// UNetConnection::SendAck
void UNetConnection::SendAck(INT AckPacketId, UBOOL FirstTime)
{
    if (!InternalAck) {
        if (FirstTime) {
            PurgeAcks();
            QueuedAcks.AddItem(AckPacketId);
        }
        PreSend(appCeilLogTwo(MAX_PACKETID) + 1);
        Out.WriteBit(1);
        Out.WriteInt(AckPacketId, MAX_PACKETID);
        AllowMerge = 0;
        if (Out.GetNumBits() == MaxPacket)
            FlushNet();
    }
}

// UNetConnection::SendRawBunch
INT UNetConnection::SendRawBunch(FOutBunch &Bunch, UBOOL InAllowMerge)
{
    OutBunAcc++;
    TimeSensitive = 1;

    FBitWriter &Header = SendBunchHeader;
    Header.Reset();
    Header.WriteBit(0);
    Header.WriteBit(Bunch.bOpen || Bunch.bClose);
    if (Bunch.bOpen || Bunch.bClose) {
        Header.WriteBit(Bunch.bOpen);
        Header.WriteBit(Bunch.bClose);
    }
    Header.WriteBit(Bunch.bReliable);
    Header.WriteInt(Bunch.ChIndex, MAX_CHANNELS);
    if (Bunch.bReliable)
        Header.WriteInt(Bunch.ChSequence, MAX_CHSEQUENCE);
    if (Bunch.bReliable || Bunch.bOpen)
        Header.WriteInt(Bunch.ChType, CHTYPE_MAX);
    Header.WriteInt(Bunch.GetNumBits(), MaxPacket);

    PreSend(Header.GetNumBits() + Bunch.GetNumBits());

    AllowMerge = InAllowMerge;
    Bunch.PacketId = OutPacketId;
    Bunch.Time = Driver->Time;
    LastStart = FBitWriterMark(Out);
    Out.SerializeBits(Header.GetData(), Header.GetNumBits());
    Out.SerializeBits(Bunch.GetData(), Bunch.GetNumBits());
    if (Out.GetNumBits() == MaxPacket)
        FlushNet();
    return Bunch.PacketId;
}

// UNetConnection::CreateChannel
UChannel *UNetConnection::CreateChannel(EChannelType ChType, UBOOL bOpenedLocally, INT ChIndex)
{
    switch (ChType) {
    case CHTYPE_Control:
        ChIndex = 0;
        break;
    default:
        if (ChIndex == INDEX_NONE) {
            for (ChIndex = 1; ChIndex < MAX_CHANNELS; ChIndex++)
                if (!Channels[ChIndex])
                    break;
            if (ChIndex == MAX_CHANNELS)
                return 0;
        }
    }
    UChannel *Channel = (UChannel *)UObject::StaticConstructObject(
        UChannel::ChannelClasses[ChType], UObject::GObjTransientPkg, NAME_None, 0, 0, GError, 0);
    Channel->Init(this, ChIndex, bOpenedLocally);
    Channels[ChIndex] = Channel;
    OpenChannels.AddItem(Channel);
    return Channel;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_net_connection(UNetConnection *First, UNetConnection *Second, UNetDriver *Driver,
                           FURL &URL, FOutBunch &Bunch, void *Mem, INT N)
{
    Escape(&GMalloc);
    Escape(&GMovementCount);
    First->UNetConnection::UNetConnection(Driver, URL);
    First->SendRawBunch(Bunch, N);
    Second->SendRawBunch(Bunch, 0);
    Escape(First->CreateChannel(CHTYPE_Control, 1));
    Escape(Second->CreateChannel((EChannelType)N, 1, N));
}
