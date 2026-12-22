// versus_level_tick.cpp -- ULevel::Tick (0x130cc0): advances a level by one frame.
#include "versus_level_tick_layout.h"
#include "versus_mem_mark.h"

extern FMemStack GMem;          // the game's memory stack, 0x10c78bb0
extern FMemStack GEngineMem;    // the engine's memory stack, 0x10c8bbe0; name invented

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

// Scaffolding for the link, not part of the unit.
void Driver_130cc0(ULevel *Level, ELevelTick TickType, FLOAT DeltaTime)
{
    Level->Tick(TickType, DeltaTime);
    Level->Tick(LEVELTICK_All, DeltaTime * 2.f);
}
