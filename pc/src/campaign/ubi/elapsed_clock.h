// elapsed_clock.h -- the ubi.com library's stopwatch
//
// The names of the functions are invented after what they do.

#ifndef CAMPAIGN_UBI_ELAPSED_CLOCK_H
#define CAMPAIGN_UBI_ELAPSED_CLOCK_H

// StartClock: marks the time the next measurement counts from; false when the machine has no
// counter.
bool __stdcall StartClock();

// GetElapsedMilliseconds: the time since the last call.
unsigned int __stdcall GetElapsedMilliseconds();

#endif
