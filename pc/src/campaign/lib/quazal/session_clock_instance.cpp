// session_clock_instance.cpp -- the clock of the current context and its settings
#include "session_clock_class.h"

#include "log.h"

namespace Quazal {

template class PseudoGlobalVariable<SessionClock *>;

// SessionClock::SetReadyCount -- how many answers the clock needs until it is ready. The name is invented.
bool SessionClock::SetReadyCount(unsigned int count)
{
    SetDefaults();
    if (!(count > 0)) {
        SignalError(0, 0, 0xe0000012, 0);
        return false;
    }
    s_readyCount = count;
    return true;
}

// SessionClock::SetInterval -- the time between two requests, or -1 for no more requests. The name is invented.
bool SessionClock::SetInterval(int milliseconds)
{
    SetDefaults();
    if (!(milliseconds == -1 || milliseconds > 0)) {
        SignalError(0, 0, 0xe0000012, 0);
        return false;
    }
    s_interval = milliseconds;
    return true;
}

// SessionClock::SetSampleCount -- how many answers the average is made of. The name is invented.
bool SessionClock::SetSampleCount(unsigned int count)
{
    SetDefaults();
    if (!(count > 0)) {
        SignalError(0, 0, 0xe0000012, 0);
        return false;
    }
    s_averageCount = count;
    return true;
}

// SessionClock::SetDefaults -- gives the settings their first values, once. The name is invented.
void SessionClock::SetDefaults()
{
    static bool bDone = false;
    if (!bDone) {
        bDone = true;
        SetReadyCount(10);
        SetInterval(2000);
        SetSampleCount(10);
    }
}

// SessionClock::GetResolution -- a second. The name is a guess.
void SessionClock::GetResolution(Time *resolution)
{
    Time::GetSecond(resolution);
}

// SessionClock::~SessionClock -- the context has no clock any more.
SessionClock::~SessionClock()
{
    if (s_instance.Get() == this) {
        s_instance = 0;
    }
}

// SessionClock::IsReady -- whether the clock has had enough answers. The name is invented.
bool SessionClock::IsReady()
{
    SessionClock *clock = s_instance.Get();
    if (clock == 0) {
        return false;
    }
    return clock->m_bReady;
}

// SessionClock::RequestTime -- asks the master for the time now. The name is invented.
void SessionClock::RequestTime()
{
    SessionClock *clock = s_instance.Get();
    if (clock != 0) {
        clock->SendRequest();
    }
}

// SessionClock::ResetSpeed -- lets the clock run as fast as the clock of this machine. The name is invented.
void SessionClock::ResetSpeed()
{
    SessionClock *clock = s_instance.Get();
    if (clock != 0) {
        clock->SetSpeed(1.0f);
        return;
    }
    Log::Printf(LOG_CRITICAL, L"SessionClock reference invalid!!");
}

// SessionClock::SessionClock -- the first clock of a context is the one that everybody uses.
SessionClock::SessionClock() : m_offsets(0.1f)
{
    m_bRequesting = false;
    m_bSynchronized = false;
    m_bPaused = false;
    m_bReady = false;
    m_pPulse = 0;
    SetSpeed(1.0f);
    m_sampleCount = 0;
    SetDefaults();
    if (s_instance.Get() == 0) {
        s_instance = this;
    }
}

// SessionClock::Start -- the session begins now. The name is invented.
void SessionClock::Start()
{
    Time start;
    start = 0;
    SetTime(start);
    m_bReady = true;
}

// SessionClock::GetSessionTime -- the time of the session, or 0 without a clock. The name is invented.
Time SessionClock::GetSessionTime()
{
    SessionClock *clock = s_instance.Get();
    if (clock == 0) {
        return Time(0);
    }
    return clock->GetTime();
}

// SessionClock::GetMilliseconds -- the time of the session as a number. The name is invented.
unsigned __int64 SessionClock::GetMilliseconds()
{
    return GetSessionTime();
}

// SessionClock::SetSessionTime -- changes the time of the session on all stations. The name is invented.
bool SessionClock::SetSessionTime(Time time)
{
    SessionClock *clock = s_instance.Get();
    if (clock == 0) {
        return false;
    }
    Time before = clock->m_bSynchronized ? GetSessionTime() : Time(1);
    clock->SetTime(time);
    if (clock->IsADuplicationMaster()) {
        RMCContext context(DOHandle(0), true);
        context.SetFlag(DOCallContext::FLAG_ONE_WAY | DOCallContext::FLAG_10 | DOCallContext::FLAG_TO_DUPLICAS);
        clock->CallAdjustTime(&context, time - before);
    }
    return true;
}

} // namespace Quazal
