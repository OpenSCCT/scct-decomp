// processor_clock.cpp -- how many times a second the processor's own counter advances
//
// The object is a single one with its table at 0x11149968. All names in this file are invented.
#include "../win32/kernel32.h"
#include "singleton_registry.h"

// Reads the processor's counter.
class hkProcessorClock : public hkSingleton<hkProcessorClock> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    virtual unsigned __int64 getTicks(); // 0x4feab0
    virtual unsigned __int64 getTicksPerSecond();

    static hkCountedObject* create();

    static unsigned __int64 s_ticksPerSecond; // 0x1131b430
};

// Compares the counter with that of the system ten times and takes the smallest ratio. The result is kept.
unsigned __int64 hkProcessorClock::getTicksPerSecond()
{
    if (s_ticksPerSecond == 0) {
        double smallestRatio = 1000000.0;
        for (int i = 0; i < 10; i++) {
            LARGE_INTEGER startCount;
            LARGE_INTEGER endCount;
            unsigned __int64 startTicks = getTicks();
            QueryPerformanceCounter(&startCount);
            volatile int work = 1;
            for (int j = 0; j < 5000; j++) {
                work = work * work + work;
            }
            unsigned __int64 endTicks = getTicks();
            QueryPerformanceCounter(&endCount);
            QueryPerformanceFrequency((LARGE_INTEGER*)&s_ticksPerSecond);
            double ratio = (double)(endTicks - startTicks)
                         / (double)(unsigned __int64)(endCount.QuadPart - startCount.QuadPart);
            if (ratio < smallestRatio) {
                smallestRatio = ratio;
            }
        }
        s_ticksPerSecond = (unsigned __int64)((double)s_ticksPerSecond * smallestRatio);
    }
    return s_ticksPerSecond;
}

// Makes the object.
hkCountedObject* hkProcessorClock::create()
{
    return new hkProcessorClock;
}
