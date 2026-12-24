// clock.h -- the source of the time for the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_CLOCK_H
#define CAMPAIGN_QUAZAL_CLOCK_H

#include "net_time.h"
#include "root_object.h"
#include "tick_count.h"

namespace Quazal {

// A clock that a program may put in place of the processor's counter. The names are invented.
class Clock : public RootObject {
public:
    virtual ~Clock();               // slot 0
    virtual Time GetTime() = 0;     // slot 1

    static Time GetClockTime();     // 0x496260
    static Time GetLocalTime();     // 0x490d10: from LocalClock.cpp, invented name

    // The time of the clock, or of the counter while there is no clock.
    static Time GetNow()            // 0x47de60
    {
        if (s_pClock == 0) {
            return Time(TickCount::GetNow().GetMilliseconds());
        }
        return GetClockTime();
    }

private:
    static Clock *s_pClock;         // 0x1131a6b8
};

// The time that the stations of a session share. The names are invented.
class SharedTime {
public:
    typedef unsigned __int64 (*Source)();

    static unsigned __int64 GetNow() { return s_source != 0 ? s_source() : 0; }

private:
    static Source s_source;         // 0x1131a6b4
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CLOCK_H
