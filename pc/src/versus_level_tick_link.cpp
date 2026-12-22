// versus_level_tick_link.cpp -- callees of ULevel::Tick, as link context
#include "versus_level_tick_layout.h"

// ULevel::IsPaused, 0x130c80
UBOOL ULevel::IsPaused()
{
    return Engine->bPaused
        || (GetLevelInfo()->Pauser && TimeSeconds >= GetLevelInfo()->PauseDelay);
}

// UPlayerInput::eventPlayerInput
void UPlayerInput::eventPlayerInput(FLOAT DeltaTime)
{
    struct UPlayerInput_eventPlayerInput_Parms {
        FLOAT DeltaTime;
    } Parms;
    Parms.DeltaTime = DeltaTime;
    ProcessEvent(FindFunctionChecked(NAME_PlayerInput, 0), &Parms, 0);
}

// ULevel::ServerTickClients, 0x130ba0
void ULevel::ServerTickClients(FLOAT DeltaTime)
{
    INT NumClients = NetDriver->ClientConnections.Num();
    UNetConnection **Connections = &NetDriver->ClientConnections(0);
    INT NumActors = NetActors.Num();
    AActor **ActorPtr = &NetActors(0);
    for (INT i = 0; i < NumActors; i++, ActorPtr++) {
        AActor *Actor = *ActorPtr;
        if (Actor && Actor->bNetDirty) {
            UNetConnection **ConnectionPtr = Connections;
            for (INT j = 0; j < NumClients; j++, ConnectionPtr++) {
                UNetConnection *Connection = *ConnectionPtr;
                if (Connection->Actor && Connection->State == USOCK_Open) {
                    UActorChannel *Channel = Actor->FindChannel(Connection);
                    if (Channel)
                        Channel->bActorDirty = 1;
                }
            }
            Actor->bNetDirty = 0;
        }
    }

    UNetConnection **ConnectionPtr = Connections;
    for (INT j = 0; j < NumClients; j++, ConnectionPtr++)
        ServerTickClient(*ConnectionPtr, DeltaTime);
}

// Closes the gaps that null and deleted actors left in a list from Out on, 0x11aa20. Name invented.
UBOOL CompactActorList(TArray<AActor *> &List, INT Out)
{
    for (INT i = Out; i < List.Num(); i++) {
        AActor *Actor = List(i);
        if (Actor && !Actor->bDeleteMe) {
            if (Out != i)
                List(Out) = Actor;
            Out++;
        }
    }
    if (Out != List.Num()) {
        List.Remove(Out, List.Num() - Out);
        return 1;
    }
    return 0;
}

// ULevel::CompactLists, 0x11aa80 (name invented)
void ULevel::CompactLists()
{
    if (DirtyLists) {
        CompactActorList(Actors, iFirstDynamicActor);
        if (DirtyLists & 0x8)
            CompactActorList(ActorLists[0].Actors, 0);
        if (DirtyLists & 0x10)
            CompactActorList(ActorLists[1].Actors, 0);
        if (DirtyLists & 0x20)
            CompactActorList(ActorLists[2].Actors, 0);
        if (DirtyLists & 0x40)
            CompactActorList(ActorLists[3].Actors, 0);
        if (DirtyLists & 0x80)
            CompactActorList(ActorLists[4].Actors, 0);
        if (DirtyLists & 0x100)
            CompactActorList(ActorLists[5].Actors, 0);
        if (DirtyLists & 0x200)
            CompactActorList(ActorLists[6].Actors, 0);
        if (DirtyLists & 0x400)
            CompactActorList(ActorLists[7].Actors, 0);
        if (DirtyLists & 0x800)
            CompactActorList(NetActors, 0);
        DirtyLists = 0;
    }
}

#define MIN_DELETED_ACTORS 16

// ULevel::CleanupDestroyed, 0x11ab70
void ULevel::CleanupDestroyed(UBOOL bForce)
{
    if (!bForce)
        CompactLists();
    if (!FirstDeleted)
        return;
    if (!bForce) {
        INT Count = 0;
        for (AActor *Actor = FirstDeleted; Actor; Actor = Actor->Deleted)
            Count++;
        if (Count < MIN_DELETED_ACTORS)
            return;
    }

    for (INT i = 0; i < Actors.Num(); i++)
        if (Actors(i))
            Actors(i)->Class->CleanupDestroyed((BYTE *)Actors(i));

    while (FirstDeleted) {
        AActor *ActorToKill = FirstDeleted;
        FirstDeleted = FirstDeleted->Deleted;
        if (ActorToKill->MeshInstance) {
            delete ActorToKill->MeshInstance;
            ActorToKill->MeshInstance = 0;
        }
        delete ActorToKill;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_130cc0_callees(ULevel *Level, ULevel *Other)
{
    Level->CleanupDestroyed(Level->IsPaused());
    Other->CleanupDestroyed(1);
}
