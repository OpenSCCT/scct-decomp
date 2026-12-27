// channel_members.cpp -- the start and the end of an actor's channel
//
// The class layouts come from net/net_connection_types.h. Member names of the actor channel
// follow net/actor_channel.h or their role.
#include "net_connection_types.h"
#include "channels.h"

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

#pragma pack(pop)

// UActorChannel::Init
void UActorChannel::Init(UNetConnection *InConnection, INT InChIndex, UBOOL InOpenedLocally)
{
    UChannel::Init(InConnection, InChIndex, InOpenedLocally);
    Level = ((FNetworkLevelNotify *)Connection->Driver->Notify)->NotifyGetLevel();
    Actor = 0;
    ActorClassCache = 0;
    RelevantTime = Connection->Driver->Time;
    LastUpdateTime = Connection->Driver->Time
                     - Connection->Driver->SpawnPrioritySeconds;
    LastFullUpdateTime = -1.f;
    bActorDirty = 0;
    bActorMustStayDirty = 0;
    bResendInitial = 0;
}

// UActorChannel::SetClosingFlag
void UActorChannel::SetClosingFlag()
{
    if (Actor)
        ((AActorChannelTable *)Actor)->ClearPair(Connection);
    Closing = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_ChannelMembers(void *Mem, void *OtherMem, UActorChannel *Channel, UChannel *Other,
                           UNetConnection *Connection)
{
    Escape(::new (Mem) UActorChannel);
    Escape(::new (OtherMem) UControlChannel);
    ((AActorChannelTable *)Channel->Actor)->ClearPair(Other->Connection);
    Other->Connection->SendRawBunch(*Other->OutRec, 1);
}
