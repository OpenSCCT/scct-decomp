// channel_close.cpp -- closing the channel of an actor
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../object/object.h"
#include "channels.h"


class AActor;

// UActorChannel::Close
void UActorChannel::Close()
{
    UChannel::Close();
    Actor = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_ChannelClose(UChannel *Channel, UActorChannel *ActorChannel)
{
    Channel->UChannel::Close();
    ActorChannel->UActorChannel::Close();
    Channel->Close();
    ActorChannel->Close();
}
