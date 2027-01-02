// session_clock_time.cpp -- the time of a session, made from the time of this machine
#include "session_clock_class.h"

#include "log.h"

namespace Quazal {

// VIEW: what the clock uses of LocalClock. LocalClock.cpp names the class.
class LocalClock {
public:
    static LocalClock *GetInstance();                                                       // 0x490c50
    Time GetTime();                                                                         // 0x490cb0
};

// SessionClock::SetTime -- the session has this time now. The name is invented.
bool SessionClock::SetTime(Time time)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    Time local = LocalClock::GetInstance()->GetTime();
    int offset = (int)((unsigned __int64)time - (unsigned __int64)(local * m_speed));
    m_offsets.Add(offset, 1.0f);
    m_offset = m_offsets.GetAverage();
    m_bSynchronized = true;
    return true;
}

// SessionClock::AddSample -- the master has told the time. The name is invented.
void SessionClock::AddSample(Time time)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (!m_bSynchronized) {
        SetTime(time);
    } else {
        GetTime();
        Time now = Clock::GetLocalTime();
        int offset = (int)((float)(__int64)(unsigned __int64)time - (float)(__int64)(unsigned __int64)now * m_speed);
        m_offsets.SetWeight(1.0f / (float)s_averageCount);
        m_offsets.Add(offset);
        m_offset = m_offsets.GetAverage();
    }
}

// SessionClock::SetSpeed -- how fast the time of the session goes. The name is invented.
bool SessionClock::SetSpeed(float speed)
{
    if (speed < 0.0f) {
        SignalError(0, 0, 0xe0000012, 0);
        return false;
    }
    if (m_bSynchronized) {
        Time time = GetTime();
        m_speed = speed;
        SetTime(time);
    } else {
        m_speed = speed;
    }
    return true;
}

// SessionClock::Pause -- stops the time of the session. The name is invented.
bool SessionClock::Pause()
{
    if (m_bPaused) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    m_savedSpeed = m_speed;
    SetSpeed(0);
    m_bPaused = true;
    return true;
}

// SessionClock::Resume -- lets the time of the session go on. The name is invented.
bool SessionClock::Resume()
{
    if (!m_bPaused) {
        SignalError(0, 0, 0xe000000e, 0);
        return false;
    }
    SetSpeed(m_savedSpeed);
    m_bPaused = false;
    return true;
}

} // namespace Quazal
