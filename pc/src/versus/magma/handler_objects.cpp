// handler_objects.cpp -- the three timings of the Magma library, made together

#include "heap.h"
#include "contents.h"

// MgmTimingTable::MgmTimingTable
MgmTimingTable::MgmTimingTable()
{
    Timings[MGMTIMING_None] = new MgmNoTiming;
    Timings[MGMTIMING_Independent] = new MgmIndependentTiming;
    Timings[MGMTIMING_Synchronized] = new MgmSynchronizedTiming;
}

// MgmTimingTable::GetTiming
MgmTiming *MgmTimingTable::GetTiming(INT Index)
{
    return Timings[Index];
}
