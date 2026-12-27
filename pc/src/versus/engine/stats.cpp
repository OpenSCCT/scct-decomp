// stats.cpp -- FStats: counters and their moving averages

#include "../build.h"
#include "stats_arrays.h"
#include "../core/name.h"
#include "../game/pawn/pawn_action_events.h"
#include "engine_stats.h"
#include "../core/name_table.h"
#include "../core/array_add_zeroed.h"
#include "../core/array_add.h"

// SmoothCounter is a descriptive name. The three mesh displays in FStats::Render
// all apply this moving average to the Current integer counters.
void FStats::SmoothCounter(INT Index, INT Window)
{
    enum { WarmupFrames = 3 };
    DWORD &Value = GStats.Integers.Current(Index);
    INT Needed = Index + 1 - History.Num();
    if (Needed > 0)
        History.AddZeroed(Needed);
    if (History(Index).Window != Window) {
        History(Index).Window = Window;
        History(Index).Samples.Empty();
        History(Index).Samples.AddZeroed(Window);
        History(Index).Count = 0;
    }
    INT Count = History(Index).Count + 1;
    INT Limit = History(Index).Window + WarmupFrames;
    History(Index).Count = Limit > Count ? Count : Limit;
    INT Current = History(Index).Count;
    if (Current > WarmupFrames) {
        History(Index).Samples(History(Index).WriteIndex) = Value;
        INT Used = Current - WarmupFrames;
        __int64 Total = 0;
        for (INT i = 0; i < Used; ++i)
            Total += History(Index).Samples(i);
        History(Index).WriteIndex = (History(Index).WriteIndex + 1) % History(Index).Window;
        Value = (DWORD)(Total / Used);
    }
}

// Recovered excerpt of FStats::Render, grouped under a local name. The fourth
// render page smooths these seven counters in sequence before drawing their values.
void SmoothMeshCounters(FStats &Stats)
{
    enum { MeshWindow = 40 };
    Stats.SmoothCounter(GEngineStats.MeshSkin, MeshWindow);
    Stats.SmoothCounter(GEngineStats.MeshResult, MeshWindow);
    Stats.SmoothCounter(GEngineStats.MeshLOD, MeshWindow);
    Stats.SmoothCounter(GEngineStats.MeshPose, MeshWindow);
    Stats.SmoothCounter(GEngineStats.MeshSkel, MeshWindow);
    Stats.SmoothCounter(GEngineStats.MeshRigid, MeshWindow);
    Stats.SmoothCounter(GEngineStats.MeshDraw, MeshWindow);
}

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
TArray<INT> FName::Available;
DOUBLE GSecondsPerCycle = 1.0;
FLOAT GActorStatMinimum = 0.5f;
