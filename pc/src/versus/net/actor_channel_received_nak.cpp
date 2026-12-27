// actor_channel_received_nak.cpp -- resending what a lost packet carried
//
// UActorChannel::ReceivedNak (0xe08a0), vtable slot 24, marks every property that was last sent
// in the lost packet as dirty again.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_add.h"
#include "channels.h"

// TArray<T>::AddUniqueItem, 0xc9bb0
template <class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    INT Index;
    for (Index = 0; Index < Num(); Index++)
        if ((*this)(Index) == Item)
            return Index;
    Index = FArray::Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}

class FClassNetCache;

// UActorChannel::ReceivedNak
void UActorChannel::ReceivedNak(INT NakPacketId)
{
    UChannel::ReceivedNak(NakPacketId);
    if (ActorClassCache) {
        for (INT i = Retirement.Num() - 1; i >= 0; i--)
            if (Retirement(i).OutPacketId == NakPacketId && !Retirement(i).Reliable)
                Dirty.AddUniqueItem(i);
        bActorDirty = 1;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ActorChannelNak(UActorChannel *Channel, UActorChannel *Other, INT PacketId)
{
    Escape(&GMalloc);
    Channel->UActorChannel::UActorChannel();
    Escape(Channel);
    Channel->UActorChannel::ReceivedNak(PacketId);
    Other->UActorChannel::ReceivedNak(PacketId + 1);
}
