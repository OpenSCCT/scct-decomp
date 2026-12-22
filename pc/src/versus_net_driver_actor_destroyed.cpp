// versus_net_driver_actor_destroyed.cpp -- closing the channels of an actor that goes away
#include "versus_level_tick_layout.h"

// FAKEMATCH: the original is TArray<AActor *>, whose RemoveItem is at 0x10bd60.
class FActorArray : public TArray<AActor *> {
public:
    INT RemoveItem(AActor *const &Item);
};

__declspec(noinline) INT FActorArray::RemoveItem(AActor *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            FArray::Remove(Index--, 1, sizeof(AActor *));
    return OriginalNum - ArrayNum;
}

enum { NUM_ACTOR_CHANNELS = 4 };

// FAKEMATCH: the original is the virtual function 29 of UNetDriver.
class UNetDriverActors : public UNetDriver {
public:
    void NotifyActorDestroyed(AActor *Actor);
};

// UNetDriver::NotifyActorDestroyed (name inferred): closes the channel of the actor on every
// client's connection. The actor remembers the channels it has on up to four connections; those of
// a temporary actor are looked for among the open ones.
void UNetDriverActors::NotifyActorDestroyed(AActor *Actor)
{
    for (INT i = ClientConnections.Num() - 1; i >= 0; i--) {
        UNetConnection *Connection = ClientConnections(i);
        if (Actor->bNetTemporary)
            ((FActorArray &)Connection->SentTemporaries).RemoveItem(Actor);
        UActorChannel *Channel = 0;
        if (!Actor->bMustInitNetChannels) {
            for (INT j = 0; j < NUM_ACTOR_CHANNELS; j++) {
                if (Actor->ActorNetChannels[j].ActorConnection == Connection) {
                    Channel = Actor->ActorNetChannels[j].NetChannel;
                    break;
                }
            }
        }
        if (Channel)
            Channel->Close();
        else if (Actor->bNetTemporary) {
            for (INT j = Connection->OpenChannels.Num() - 1; j >= 0; j--) {
                UActorChannel *Open = (UActorChannel *)Connection->OpenChannels(j);
                if (Open->Actor == Actor)
                    Open->Close();
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ActorDestroyed(UNetDriverActors *Driver, AActor **Actors)
{
    void (UNetDriverActors::*Function)(AActor *) = &UNetDriverActors::NotifyActorDestroyed;
    (Driver->*Function)(Actors[0]);
    ((FActorArray &)Driver->ClientConnections(0)->SentTemporaries).RemoveItem(Actors[1]);
}
