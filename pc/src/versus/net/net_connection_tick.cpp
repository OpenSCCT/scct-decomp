// net_connection_tick.cpp -- UNetConnection::Tick: statistics, time-outs and channels
#include "net_connection_types.h"

// UNetConnection::Tick
void UNetConnection::Tick()
{
    DOUBLE CurrentRealtimeSeconds = appSeconds();
    FrameTime = CurrentRealtimeSeconds - LastTime;
    LastTime = CurrentRealtimeSeconds;
    CumulativeTime += FrameTime;
    CountedFrames++;
    if (CumulativeTime > 1.0) {
        AverageFrameTime = CumulativeTime / CountedFrames;
        CumulativeTime = 0;
        CountedFrames = 0;
    }

    if (InternalAck) {
        LastReceiveTime = Driver->Time;
        for (INT i = OpenChannels.Num() - 1; i >= 0; i--) {
            UChannel *It = OpenChannels(i);
            for (FOutBunch *OutBunch = It->OutRec; OutBunch; OutBunch = OutBunch->Next)
                OutBunch->ReceivedAck = 1;
            It->OpenAcked = 1;
            It->ReceivedAcks();
        }
    }

    if (Driver->Time - StatUpdateTime > StatPeriod) {
        FLOAT RealTime = Driver->Time - StatUpdateTime;
        FLOAT Scale = 1.f / RealTime;
        InRate = InByteAcc * Scale;
        OutRate = OutByteAcc * Scale;
        InVoiceRate = InVoiceAcc * Scale;
        OutVoiceRate = OutVoiceAcc * Scale;
        InPackets = InPktAcc * Scale;
        OutPackets = OutPktAcc * Scale;
        InBunches = InBunAcc * Scale;
        OutBunches = OutBunAcc * Scale;
        InOrder = InOrdAcc * Scale;
        OutOrder = OutOrdAcc * Scale;
        OutLoss = 100.f * OutLossAcc / Max<FLOAT>(OutPackets, 1.f);
        InLoss = 100.f * InLossAcc / Max<FLOAT>(InPackets + InLossAcc, 1.f);
        if (LagCount)
            AvgLag = LagAcc / LagCount;
        BestLag = AvgLag;
        UpdateNetSpeed();
        if (OutLoss > 20.f || InLoss > 20.f)
            BadTicks++;
        else
            BadTicks = 0;
        LagAcc = 0;
        BestLagAcc = 9999.f;
        InByteAcc = 0;
        OutByteAcc = 0;
        InVoiceAcc = 0;
        OutVoiceAcc = 0;
        InPktAcc = 0;
        OutPktAcc = 0;
        InBunAcc = 0;
        OutBunAcc = 0;
        InLossAcc = 0;
        OutLossAcc = 0;
        InOrdAcc = 0;
        OutOrdAcc = 0;
        LagCount = 0;
        StatUpdateTime = Driver->Time;
    }

    FLOAT DeltaTime = Driver->Time - LastTickTime;
    LastTickTime = Driver->Time;
    if (DeltaTime > 1.f)
        LastReceiveTime = Driver->Time;

    FLOAT Timeout = (State != USOCK_Pending && Actor) ? Driver->ConnectionTimeout
                                                      : Driver->InitialConnectTimeout;
    if (Driver->Time - LastReceiveTime > Timeout) {
        if (State == USOCK_Pending || !Actor) {
            State = USOCK_Closed;
        } else if (State != USOCK_Timeout) {
            if (this == Driver->ServerConnection)
                GTravelNotifyObject->eventUnknown1411(1);
            else
                GTravelNotifyObject->eventUnknown1411(2);
            State = USOCK_Timeout;
        }
    } else {
        for (INT i = OpenChannels.Num() - 1; i >= 0; i--)
            OpenChannels(i)->Tick();
        if (!Channels[0] && (OutReliable[0] || InReliable[0]))
            State = USOCK_Closed;
    }

    PurgeAcks();
    if (TimeSensitive || (FLOAT)(Driver->Time - LastSendTime) > Driver->KeepAliveTime)
        FlushNet();
    if (VoiceCount > 20)
        LowLevelSend(0, 0);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_net_connection_tick(UNetConnection *Connection, UNetDriver *Driver, FURL &URL)
{
    Connection->UNetConnection::UNetConnection(Driver, URL);
    Escape(Connection);
}
