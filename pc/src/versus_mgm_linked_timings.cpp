// versus_mgm_linked_timings.cpp -- how two of the linked-area timings drive their area
//
// The class names give the addresses of the vtables, 0x10bf14d4 and 0x10bf14f0. The method names
// are invented for what the slots do.

#include "versus_mgm_contents.h"

// MgmIndependentTiming::Start
void MgmIndependentTiming::Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds)
{
    Area->Tick(DeltaSeconds);
}

// MgmIndependentTiming::Advance
void MgmIndependentTiming::Advance(FLOAT *Seconds, bool *bPlaying, MgmArea *Area, FLOAT DeltaSeconds)
{
    Area->SetPlaying(*bPlaying);
    Area->SetTime(*Seconds, false);
    Area->Tick(DeltaSeconds);
    *Seconds = Area->Time;
    *bPlaying = Area->Playing;
}

// MgmSynchronizedTiming::SetPlaying
void MgmSynchronizedTiming::SetPlaying(MgmArea *Area, bool bValue)
{
    Area->SetPlaying(bValue);
}

// MgmSynchronizedTiming::SetTime
void MgmSynchronizedTiming::SetTime(MgmArea *Area, FLOAT Seconds)
{
    Area->SetTime(Seconds, true);
}

// MgmSynchronizedTiming::Start
void MgmSynchronizedTiming::Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds)
{
    Area->SetTime(Seconds, true);
}
