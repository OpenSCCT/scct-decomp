// gameservice_constructor.cpp -- UGameServiceSubsystem::UGameServiceSubsystem

#include "gameservice_match.h"
#include "../ubi/ubi_globals.h"
#include "../object/subsystem_construct.h"
#include "../build.h"
#include "../core/owning_arrays.h"
#include "../core/containers.h"

#include "../ubi/ubi_account.h"
#include "gameservice_result.h"
#include "game_service_room.h"

#define GAME_VERSION 1.2f
#define MAX_RESULTS 4

extern "C" __declspec(dllimport) int __cdecl sprintf(ANSICHAR *Dest, const ANSICHAR *Fmt, ...);

BYTE __stdcall StartSockets(const ANSICHAR *Host);

// UGameServiceSubsystem::UGameServiceSubsystem
UGameServiceSubsystem::UGameServiceSubsystem()
:   Client(0)
,   CurrentAccount(-1)
,   ConnectResult(CONNECT_NoNews)
,   Matches(0)
,   GameInfo(0)
,   PlayerCount(0)
,   ResultsTimeout(GNever)
,   SessionQuery(0)
,   TickPhase(TICKPHASE_Outside)
,   bStopAfterTick(0)
,   bConnectionLost(0)
{
    StartSockets(0);
    Results.Empty(MAX_RESULTS);
    sprintf(GServiceVersion, "SC3PCA%.1f", GAME_VERSION);
}

void *operator new(unsigned int Size, UGameServiceSubsystem *Place);

// Scaffolding for the link, not part of the unit.
void Driver_Construct(UGameServiceSubsystem *Place)
{
    new(Place) UGameServiceSubsystem;
}

// Link context only, never a unit of its own. UGameServiceSubsystem's exception clean-up calls
// these destructors, and the link picks how they take the array from their bodies. They are
// recorded at 0x170550, 0x170640 and 0x1706e0.

// The link reads the functions below as context. Other sources record them.

template class TArray<FUbiAccount>;
template class TArray<FRoomInfo>;
template class TArray<FGameServiceResult>;
