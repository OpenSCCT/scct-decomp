// level_tick_tick.cpp -- ULevel::Tick: advances a level by one frame.

#include "level_tick_layout.h"
#include "../object/property_types.h"
#include "../core/mem_mark.h"
#include "../engine/engine_globals.h"

void appSystemTime(INT &Year, INT &Month, INT &DayOfWeek, INT &Day, INT &Hour, INT &Min, INT &Sec,
                   INT &MSec);

// ULevel::Tick, 0x130cc0
void ULevel::Tick(ELevelTick TickType, FLOAT DeltaTime)
{
    ALevelInfo *Info = GetLevelInfo();
    FMemMark Mark(GMem);
    FMemMark EngineMark(GEngineMem);
    InTick = 1;

    if (NetDriver)
        NetDriver->TickDispatch(DeltaTime);

    DeltaTime *= Info->TimeDilation;
    if (!IsPaused())
        TimeSeconds += DeltaTime;
    Info->TimeSeconds = TimeSeconds;
    appSystemTime(Info->Year, Info->Month, Info->DayOfWeek, Info->Day, Info->Hour, Info->Minute,
                  Info->Second, Info->Millisecond);

    if (Info->bPlayersOnly)
        TickType = LEVELTICK_ViewportsOnly;
    DeltaTime = Clamp(DeltaTime, 0.0005f, 0.4f);
    Info->m_dT = DeltaTime;

    if (TickType != LEVELTICK_TimeOnly && (!IsPaused() || Info->stepOneFrame)
        && (!NetDriver || !NetDriver->ServerConnection
            || NetDriver->ServerConnection->State == USOCK_Open)) {
        // tick all actors, owners before the actors they own
        NewlySpawned = 0;
        INT Updated = 0;
        for (INT i = iFirstDynamicActor; i < Actors.Num(); i++)
            if (Actors(i) && !Actors(i)->bDeleteMe)
                Updated += Actors(i)->Tick(DeltaTime, TickType);
        while (NewlySpawned && Updated) {
            FActorLink *Link = NewlySpawned;
            NewlySpawned = 0;
            Updated = 0;
            for (; Link; Link = Link->Next)
                if (Link->Actor->bTicked != (DWORD)Ticked && !Link->Actor->bDeleteMe)
                    Updated += Link->Actor->Tick(DeltaTime, TickType);
        }
        Info->stepOneFrame = 0;
    } else {
        // paused: only the players' input and the actors that always tick
        NewlySpawned = 0;
        INT Updated = 1;
        for (INT i = iFirstDynamicActor; i < Actors.Num(); i++) {
            AActor *Actor = Actors(i);
            APlayerController *Controller = Cast<APlayerController>(Actors(i));
            if (Controller && Cast<UViewport>(Controller->Player)) {
                Controller->Player->ReadInput(DeltaTime);
                Controller->PlayerInput->eventPlayerInput(DeltaTime);
                for (TFieldIterator<UFloatProperty> It(Controller->Class); It; ++It)
                    if (It->PropertyFlags & CPF_Input)
                        *(FLOAT *)((BYTE *)Controller + It->Offset) = 0.f;
                if (Controller->bStepOneFrame)
                    Info->stepOneFrame = 1;
                Controller->bTicked = Ticked;
            } else if (Actor) {
                if (Actor->bAlwaysTick && !Actor->bDeleteMe)
                    Actor->Tick(DeltaTime, TickType);
                else
                    Actor->bTicked = Ticked;
            }
        }
        while (NewlySpawned && Updated) {
            FActorLink *Link = NewlySpawned;
            NewlySpawned = 0;
            Updated = 0;
            for (; Link; Link = Link->Next)
                if (Link->Actor->bTicked != (DWORD)Ticked && !Link->Actor->bDeleteMe) {
                    if (Link->Actor->bAlwaysTick)
                        Updated += Link->Actor->Tick(DeltaTime, TickType);
                    else
                        Link->Actor->bTicked = Ticked;
                }
        }
    }

    if (NetDriver) {
        if (!NetDriver->ServerConnection)
            ServerTickClients(DeltaTime);
        NetDriver->TickFlush();
    }

    InTick = 0;
    Ticked = !Ticked;
    Mark.Pop();
    EngineMark.Pop();
    CleanupDestroyed(0);
}

// Scaffolding for the link, not part of the units.
void Driver_130cc0(ULevel *Level, ELevelTick TickType, FLOAT DeltaTime)
{
    Level->Tick(TickType, DeltaTime);
    Level->Tick(LEVELTICK_All, DeltaTime * 2.f);
}

// The link reads the functions below as context. Other sources record them.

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

// CompactActorList: closes the gaps that null and deleted actors left in a list from Out on. Name
// invented.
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

void Driver_130cc0_callees(ULevel *Level, ULevel *Other)
{
    Level->CleanupDestroyed(Level->IsPaused());
    Other->CleanupDestroyed(1);
}
