// stats.cpp -- FStats: counters and their moving averages

#include "../build.h"
#include "stats_arrays.h"
#include "../core/name.h"
#include "../game/pawn/pawn_action_events.h"
#include "engine_stats.h"
#include "../core/name_table.h"

// TArray<FStats::FMovingAverage>::Remove
template<>
__declspec(noinline) void TArray<FStats::FMovingAverage>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~FMovingAverage();
    FArray::Remove(Index, Count, sizeof(FStats::FMovingAverage));
}

// FStats::FMovingAverage::~FMovingAverage
__declspec(noinline) FStats::FMovingAverage::~FMovingAverage()
{
}

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);

// FEngineStats::FEngineStats
FEngineStats::FEngineStats()
{
    memset(&FirstStat, -1, sizeof(*this) - ((BYTE *)&FirstStat - (BYTE *)this));
}

FStats GStats;
FEngineStats GEngineStats;
TArray<FNameEntry *> FName::Names;
DOUBLE GSecondsPerCycle = 1.0;
FLOAT GActorStatMinimum = 0.5f;
