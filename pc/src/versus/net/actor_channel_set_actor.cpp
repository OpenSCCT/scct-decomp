// actor_channel_set_actor.cpp -- binding an actor to its network channel
#include "actor_channel.h"
#include "../object/property_types.h"
#include "../core/app_memzero.h"

// UActorChannel::SetChannelActor
void UActorChannel::SetChannelActor(AActor *InActor)
{
    Actor = InActor;
    UClass *ActorClass = Actor->GetClass();
    ActorClassCache = Connection->PackageMap->GetClassNetCache(ActorClass);
    Actor->SetPair(Connection, this);

    // The last known values start as the defaults without anything that owns memory.
    if (!InActor->bNetTemporary) {
        INT Size = ActorClass->Defaults.Num();
        Recent.Add(Size);
        UObject::InitProperties(&Recent(0), Size, ActorClass, 0, 0, 0, 0);
        for (UProperty *Property = ActorClass->ConfigLink; Property;
             Property = Property->ConfigLinkNext) {
            if (Property->PropertyFlags & CPF_NeedCtorLink)
                Property->DestroyValue(&Recent(Property->Offset));
            if (!(Property->GetClass()->ClassFlags & CASTCLASS_UBoolProperty))
                appMemzero(&Recent(Property->Offset), Property->GetSize());
            else
                *(DWORD *)&Recent(Property->Offset) &= ~((UBoolProperty *)Property)->BitMask;
        }
    }

    Retirement.Empty(ActorClass->ClassReps.Num());
    while (Retirement.Num() < ActorClass->ClassReps.Num())
        new (Retirement) FPropertyRetirement;
}

// Scaffolding for the link, not part of the unit.
void Driver_SetChannelActor(UActorChannel *Channel, UActorChannel *Other, AActor *Actor)
{
    Channel->SetChannelActor(Actor);
    Other->SetChannelActor(Actor);
}
