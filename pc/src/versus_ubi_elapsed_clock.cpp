// versus_ubi_elapsed_clock.cpp -- the ubi.com library's stopwatch
//
// The names of the functions and of the globals are invented after what they do.

union LARGE_INTEGER {
    struct {
        unsigned long LowPart;
        long HighPart;
    };
    __int64 QuadPart;
};

extern "C" __declspec( dllimport ) int __stdcall QueryPerformanceCounter( LARGE_INTEGER* Count );
extern "C" __declspec( dllimport ) int __stdcall QueryPerformanceFrequency(
    LARGE_INTEGER* Frequency );

extern bool GClockStopped;                  // true until the clock is first started
extern LARGE_INTEGER GClockStart;
extern LARGE_INTEGER GClockFrequency;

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
