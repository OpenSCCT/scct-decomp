// versus_gameservice_constructor.cpp -- UGameServiceSubsystem::UGameServiceSubsystem
#include "versus_gameservice_match.h"

#define GAME_VERSION 1.2f
#define MAX_RESULTS 4

extern "C" __declspec(dllimport) int __cdecl sprintf(ANSICHAR *Dest, const ANSICHAR *Fmt, ...);

BYTE __stdcall UnkFunc_10b6ea00(const ANSICHAR *Host);

extern ANSICHAR GServiceVersion[];      // 0x10c91240

// UGameServiceSubsystem::UGameServiceSubsystem
UGameServiceSubsystem::UGameServiceSubsystem()
:   Client(0)
,   CurrentAccount(-1)
,   unk_44(-1)
,   Matches(0)
,   GameInfo(0)
,   PlayerCount(0)
,   ResultsTimeout(GNever)
,   unk_94(0)
,   unk_98(2)
,   unk_9c(0)
,   unk_9d(0)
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
