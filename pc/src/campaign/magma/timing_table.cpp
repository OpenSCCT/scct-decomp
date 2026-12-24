// timing_table.cpp -- the three ways in which a linked area advances
#include "areas.h"

namespace magma {

// TimingTable::TimingTable
TimingTable::TimingTable()
{
    timings[TIMING_None] = new NoTiming;
    timings[TIMING_Independent] = new IndependentTiming;
    timings[TIMING_Synchronized] = new SynchronizedTiming;
}

// TimingTable::~TimingTable
TimingTable::~TimingTable()
{
    for (int i = 0; i < TIMING_Count; ++i)
        delete timings[i];
}

// TimingTable::GetTiming
Timing *TimingTable::GetTiming(int type)
{
    return timings[type];
}

} // namespace magma
