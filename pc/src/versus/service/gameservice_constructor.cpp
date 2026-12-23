// gameservice_constructor.cpp -- UGameServiceSubsystem::UGameServiceSubsystem
#include "gameservice_match.h"
#include "../ubi/ubi_globals.h"
#include "../object/subsystem_construct.h"

#define GAME_VERSION 1.2f
#define MAX_RESULTS 4

extern "C" __declspec(dllimport) int __cdecl sprintf(ANSICHAR *Dest, const ANSICHAR *Fmt, ...);

BYTE __stdcall UnkFunc_10b6ea00(const ANSICHAR *Host);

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
    UnkFunc_10b6ea00(0);
    Results.Empty(MAX_RESULTS);
    sprintf(GServiceVersion, "SC3PCA%.1f", GAME_VERSION);
}

void *operator new(unsigned int Size, UGameServiceSubsystem *Place);

// Scaffolding for the link, not part of the unit.
void Driver_Construct(UGameServiceSubsystem *Place)
{
    new(Place) UGameServiceSubsystem;
}
