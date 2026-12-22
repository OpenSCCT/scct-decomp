// versus_channel_members.cpp -- virtual members of a network channel and of an actor's channel
//
// The class layouts come from versus_net_connection_types.h. Member names of the actor channel
// follow versus_actor_channel.h or their role.
#include "versus_net_connection_types.h"

#pragma pack(push, 4)
class ULevel;

// AActor keeps the channels it replicates over, by connection. Declared here for one call.
class AActorChannelTable {
public:
    void ClearPair(UNetConnection *Connection);     // 0x92180
};

// The driver's side of the game: which level it serves, and how long new actors get priority.
class FNetworkLevelNotify {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual UBOOL NotifyAcceptingChannel(UChannel *Channel) = 0;
    virtual ULevel *NotifyGetLevel() = 0;           // name invented
};

class UActorChannel : public UChannel {
public:
    virtual void Init(UNetConnection *InConnection, INT InChIndex, UBOOL InOpenedLocally);
    virtual void SetClosingFlag();

    ULevel             *Level;                      // 0x58
    AActorChannelTable *Actor;
    void               *ActorClassCache;            // 0x60
    DOUBLE              RelevantTime;               // 0x64
    DOUBLE              LastUpdateTime;             // 0x6c
    DOUBLE              LastFullUpdateTime;         // 0x74, name invented
    BYTE                bSpawnAcked;                // 0x7c
    BYTE                bActorMustStayDirty;
    BYTE                bActorStillInitial;
    BYTE                bResendInitial;
};

// UNetDriver from 0x58 on.
class UNetDriverTimes : public UNetDriver {
public:
    DOUBLE GetSpawnPriority() const { return *(FLOAT *)&unk_58[4]; }
};
#pragma pack(pop)

// UChannel::Init
void UChannel::Init(UNetConnection *InConnection, INT InChIndex, UBOOL InOpenedLocally)
{
    Connection = InConnection;
    ChIndex = InChIndex;
    OpenedLocally = InOpenedLocally;
    OpenPacketId = INDEX_NONE;
    unk_3c = Connection->NegotiatedVer;
}

// UChannel::Tick sends the opening bunches again that have waited more than a second for an answer
void UChannel::Tick()
{
    if (ChIndex == 0 && !OpenAcked) {
        for (FOutBunch *Out = OutRec; Out; Out = Out->Next) {
            if (!Out->ReceivedAck) {
                FLOAT Wait = Connection->Driver->Time - Out->Time;
                if (Wait > 1.f)
                    Connection->SendRawBunch(*Out, 0);
            }
        }
    }
}

// UActorChannel::Init
void UActorChannel::Init(UNetConnection *InConnection, INT InChIndex, UBOOL InOpenedLocally)
{
    UChannel::Init(InConnection, InChIndex, InOpenedLocally);
    Level = ((FNetworkLevelNotify *)Connection->Driver->Notify)->NotifyGetLevel();
    Actor = 0;
    ActorClassCache = 0;
    RelevantTime = Connection->Driver->Time;
    LastUpdateTime = Connection->Driver->Time
                     - ((UNetDriverTimes *)Connection->Driver)->GetSpawnPriority();
    LastFullUpdateTime = -1.f;
    bActorMustStayDirty = 0;
    bActorStillInitial = 0;
    bResendInitial = 0;
}

// UActorChannel::SetClosingFlag
void UActorChannel::SetClosingFlag()
{
    if (Actor)
        Actor->ClearPair(Connection);
    Closing = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_ChannelMembers(void *Mem, void *OtherMem, UActorChannel *Channel, UChannel *Other,
                           UNetConnection *Connection)
{
    Escape(::new (Mem) UActorChannel);
    Escape(::new (OtherMem) UChannel);
    Channel->Actor->ClearPair(Other->Connection);
    Other->Connection->SendRawBunch(*Other->OutRec, 1);
}
