// precise_seconds.cpp -- the time of the performance counter, checked against the clock of the multimedia timer
#include "../lib/win32/kernel32.h"
#include "../lib/win32/winmm.h"
#include "../math/core_math.h"

// The class and its members have invented names. Its constructor is recorded with system_timer.cpp.
class FPreciseTimer {
public:
    FPreciseTimer();                    // 0x3d2520
    ~FPreciseTimer();
    DOUBLE Tick();

    DWORD         Period;
    DWORD         LastTime;
    __int64       Frequency;
    __int64       LastCount;
};

// FPreciseTimer::Tick (0x3d2580): the seconds since the last call. The counter jumps on some machines. When it is more
// than a hundredth of a second away from the timer, the timer counts.
DOUBLE FPreciseTimer::Tick()
{
    __int64 Count;
    QueryPerformanceCounter((LARGE_INTEGER *)&Count);
    DOUBLE CountSeconds = (DOUBLE)(Count - LastCount) / (DOUBLE)Frequency;
    LastCount = Count;
    DWORD Time = timeGetTime();
    DOUBLE TimeSeconds = (DWORD)(Time - LastTime) * 0.001;
    LastTime = Time;
    if (CountSeconds < 0 || Abs(TimeSeconds - CountSeconds) > 0.01f)
        return TimeSeconds;
    return CountSeconds;
}

// appPreciseSeconds (0x3d2630): the seconds since the first call. The name is invented.
DOUBLE appPreciseSeconds()
{
    static FPreciseTimer Timer;
    static DOUBLE Seconds;
    Seconds += Timer.Tick();
    return Seconds;
}
