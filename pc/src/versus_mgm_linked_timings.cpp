// versus_mgm_linked_timings.cpp -- how two of the linked-area timings drive their area
//
// The class names give the addresses of the vtables, 0x10bf14d4 and 0x10bf14f0. The method names
// are invented for what the slots do.

#include "versus_mgm_elements.h"

// Advances its area by the time that has passed.
class MgmTiming_2f14d4 : public MgmTiming {
public:
    virtual void Advance(FLOAT *Seconds, bool *Playing, MgmArea *Area, FLOAT DeltaSeconds);
    virtual void Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds);
};

// Sets its area to the given time and playing state, whatever time has passed.
class MgmTiming_2f14f0 : public MgmTiming {
public:
    virtual void SetPlaying(MgmArea *Area, BYTE Value);
    virtual void Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(MgmArea *Area, FLOAT Seconds);
};

// MgmTiming_2f14d4::Start
void MgmTiming_2f14d4::Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds)
{
    Area->Tick(DeltaSeconds);
}

// MgmTiming_2f14d4::Advance
void MgmTiming_2f14d4::Advance(FLOAT *Seconds, bool *Playing, MgmArea *Area, FLOAT DeltaSeconds)
{
    Area->SetPlaying(*Playing);
    Area->SetTime(*Seconds, 0);
    Area->Tick(DeltaSeconds);
    *Seconds = Area->Time;
    *Playing = Area->Playing;
}

// MgmTiming_2f14f0::SetPlaying
void MgmTiming_2f14f0::SetPlaying(MgmArea *Area, BYTE Value)
{
    Area->SetPlaying(Value);
}

// MgmTiming_2f14f0::SetTime
void MgmTiming_2f14f0::SetTime(MgmArea *Area, FLOAT Seconds)
{
    Area->SetTime(Seconds, 1);
}

// MgmTiming_2f14f0::Start
void MgmTiming_2f14f0::Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds)
{
    Area->SetTime(Seconds, 1);
}
