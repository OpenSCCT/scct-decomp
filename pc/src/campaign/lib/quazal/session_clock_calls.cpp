// session_clock_calls.cpp -- what the stations of a session tell each other about the time
#include "session_clock_class.h"

namespace Quazal {

// VIEW: a part of StationClass, to be joined with station_class.h
class StationClass {
public:
    static unsigned int s_id;       // 0x1131b140: guess
};

// VIEW: two members of Station, to be joined with station_class.h
class StationDelays {
public:
    unsigned int GetInputLatency() const;                                                   // 0x47d8c0: a guess
    unsigned int GetOutputLatency() const;                                                  // 0x47d8d0: a guess
};
typedef DORefOf<StationDelays, StationClass> StationDelaysRef;

// SessionClock::SyncRequest -- answers another station with the time. The definition names it.
void SessionClock::SyncRequest(Time sendTime)
{
    CallMethodOperation *operation = CallMethodOperation::Cast(GetCurrentOperation());
    DOHandle caller = operation->GetStation();
    if (IsADuplicationMaster()) {
        Time now = GetTime();
        int delay = (int)(Clock::GetLocalTime() - operation->GetParameters()->GetTime());
        RMCContext context(caller, true);
        context.SetFlag(DOCallContext::FLAG_ONE_WAY | DOCallContext::FLAG_UNRELIABLE | DOCallContext::FLAG_10);
        CallSyncResponse(&context, sendTime, now, delay);
    }
}

// SessionClock::AdjustTime -- the master has changed the time of the session. The definition names it.
void SessionClock::AdjustTime(__int64 adjustment)
{
    SetTime((unsigned __int64)GetTime() + adjustment);
}

} // namespace Quazal
