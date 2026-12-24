// timings.cpp -- how a linked area follows the one that shows it
#include "areas.h"

namespace magma {

// IndependentTiming::Start
void IndependentTiming::Start(Area *area, int milliseconds, int elapsed)
{
    area->Tick(elapsed);
}

// IndependentTiming::Advance
void IndependentTiming::Advance(int *time, bool *playing, Area *area, int milliseconds, int elapsed)
{
    area->SetPlaying(*playing);
    area->SetTime(*time, false);
    area->Tick(elapsed);
    *time = area->GetTime();
    *playing = area->IsPlaying();
}

// SynchronizedTiming::SetPlaying
void SynchronizedTiming::SetPlaying(Area *area, bool value)
{
    area->SetPlaying(value);
}

// SynchronizedTiming::SetTime
void SynchronizedTiming::SetTime(Area *area, int milliseconds)
{
    area->SetTime(milliseconds, true);
}

// SynchronizedTiming::Start
void SynchronizedTiming::Start(Area *area, int milliseconds, int elapsed)
{
    area->SetTime(milliseconds, true);
}

// SynchronizedTiming::Advance
void SynchronizedTiming::Advance(int *time, bool *playing, Area *area, int milliseconds, int elapsed)
{
    area->SetPlaying(*playing);
    area->SetTime(milliseconds, true);
    *time = milliseconds;
}

} // namespace magma
