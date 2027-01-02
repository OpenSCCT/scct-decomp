// cycle_clock.cpp -- the processor clock in seconds as a function of its own
#include "cycle_seconds.h"

DOUBLE appCycleSecondsCall();

// appCycleSecondsCall: the copy of appCycleSeconds that stands on its own. The names are invented.
DOUBLE appCycleSecondsCall()
{
    return appCycleSeconds();
}
