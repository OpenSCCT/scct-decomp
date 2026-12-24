// performance_profile.cpp -- measures how long a part of the Quazal Net-Z library takes
#include "log.h"
#include "performance_profile.h"

namespace Quazal {

// PerformanceProfile::GetCount -- how often the part has run. The name is invented.
unsigned int PerformanceProfile::GetCount() const
{
    return m_count;
}

// PerformanceProfile::GetAverage -- the mean time of a run. The name is invented.
TickCount PerformanceProfile::GetAverage() const
{
    if (m_count > 0) {
        return TickCount(m_total.GetTicks() / m_count);
    }
    return TickCount();
}

// PerformanceProfile::Print -- writes the figures to the log. The name is invented.
void PerformanceProfile::Print()
{
    if (m_bPrinted && m_count != 0) {
        int duration = (int)(Clock::GetNow() - m_start);
        if (duration > 0) {
            int total = (int)m_total.GetMilliseconds();
            Log::Printf(LOG_WARNING, L"Profiling Unit %s: ", m_name.m_szContent);
            Log::Printf(LOG_WARNING, L"\tTotal Time : %10d usec (%3.2f percent)", (unsigned int)m_total.GetMicroseconds(),
                        (float)total / duration * 100.0f);
            Log::Printf(LOG_WARNING, L"\tOccurence  : %10d      (%5.1f/sec)", m_count, (float)m_count / duration * 1000.0f);
            Log::Printf(LOG_WARNING, L"\tMin Time   : %10d usec", (unsigned int)m_least.GetMicroseconds());
            Log::Printf(LOG_WARNING, L"\tMax Time   : %10d usec", (unsigned int)m_most.GetMicroseconds());
            Log::Printf(LOG_WARNING, L"\tAvg Time   : %10d usec", (unsigned int)m_total.GetMicroseconds() / GetCount());
            Log::Printf(LOG_WARNING, L"\tLast Time  : %10d usec", (unsigned int)m_last.GetMicroseconds());
        }
    }
}

// PerformanceProfile::Add -- counts a run. The name is invented.
void PerformanceProfile::Add(TickCount ticks)
{
    m_total += ticks;
    m_most = ticks > m_most ? ticks : m_most;
    m_least = ticks < m_least ? ticks : m_least;
    m_last = ticks;
    m_count++;
    if (m_period > 0) {
        if ((unsigned short)((unsigned __int64)Clock::GetNow() / m_period) != m_report) {
            m_report = (unsigned short)((unsigned __int64)Clock::GetNow() / m_period);
            Print();
        }
    }
}

// ProfileRegistry::Remove -- takes a profile off the list. The name is invented.
void ProfileRegistry::Remove(PerformanceProfile *const &profile)
{
    ScopedLock lock(m_lock);
    m_profiles.remove(profile);
}

// ProfileRegistry::~ProfileRegistry -- forgets the profiles. The name is invented.
ProfileRegistry::~ProfileRegistry()
{
}

// ProfileRegistry::ProfileRegistry -- starts with an empty list. The name is invented.
ProfileRegistry::ProfileRegistry()
{
}

// PerformanceProfile::~PerformanceProfile -- writes the last report. The name is invented.
PerformanceProfile::~PerformanceProfile()
{
    ScopedLock lock(s_registry.m_lock);
    s_registry.Remove(this);
    Print();
}

// ProfileRegistry::Add -- puts a profile on the list. The name is invented.
void ProfileRegistry::Add(PerformanceProfile *const &profile)
{
    ScopedLock lock(m_lock);
    m_profiles.push_back(profile);
}

// PerformanceProfile::PerformanceProfile -- starts to measure. The name is invented.
PerformanceProfile::PerformanceProfile(const wchar_t *name, unsigned int period) : m_name(name)
{
    Reset(period);
    m_bPrinted = false;
    m_start = Clock::GetNow();
    m_report = 0;
    ScopedLock lock(s_registry.m_lock);
    s_registry.Add(this);
}

} // namespace Quazal
