#include "versus_build.h"
#include "versus_stats_arrays.h"
#include "versus_core_names.h"
#include "versus_pawn_action_events.h"
#include "versus_engine_stats.h"
#include "versus_core_name_table.h"

// TArray<FStats::FMovingAverage>::Remove
template<>
__declspec(noinline) void TArray<FStats::FMovingAverage>::Remove(INT Index, INT Count)
{
    DestructItems(Index, Count);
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
