// versus_ubi_elapsed_clock.cpp -- the ubi.com library's stopwatch
//
// The names of the functions and of the globals are invented after what they do.

#include "versus_windows_system_types.h"
#include "versus_ubi_statics.h"

extern "C" __declspec( dllimport ) int __stdcall QueryPerformanceCounter( LARGE_INTEGER* Count );
extern "C" __declspec( dllimport ) int __stdcall QueryPerformanceFrequency(
    LARGE_INTEGER* Frequency );

// StartClock: marks the time the next measurement counts from; false when the machine has no
// counter.
bool __stdcall StartClock()
{
    if ( !QueryPerformanceCounter( &GClockStart ) ) {
        return false;
    }
    if ( !QueryPerformanceFrequency( &GClockFrequency ) ) {
        return false;
    }
    GClockStopped = false;
    return true;
}

// GetElapsedMilliseconds: the time since the last call.
unsigned int __stdcall GetElapsedMilliseconds()
{
    LARGE_INTEGER Now;
    LARGE_INTEGER Elapsed;

    if ( GClockStopped ) {
        StartClock();
    }
    QueryPerformanceCounter( &Now );
    Elapsed.QuadPart =
        ( Now.QuadPart - GClockStart.QuadPart ) * 1000 / GClockFrequency.QuadPart;
    StartClock();
    return Elapsed.LowPart;
}
