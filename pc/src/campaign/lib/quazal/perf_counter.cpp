// perf_counter.cpp -- counts events and knows how many have happened in the last second
#include "perf_counter.h"

#include <string.h>

#include "clock.h"
#include "log.h"

namespace Quazal {

// PerfCounter::Reset -- nothing has happened yet. The name is invented.
void PerfCounter::Reset(Time now)
{
    m_least = 0xffffffff;
    m_total = 0;
    m_most = 0;
    m_last = 0;
    memset(m_counts, 0, sizeof(m_counts));
    m_lastTime = 0;
    m_start = now;
}

// PerfCounter::Count -- adds some events and brings the figures up to date. The name is invented.
void PerfCounter::Count(Time now, int count)
{
    Time second;
    Time::GetSecond(&second);
    if (Time(now - m_lastTime) >= second) {
        memset(m_counts, 0, sizeof(m_counts));
    } else {
        unsigned int last = (unsigned int)((m_lastTime / (second / INTERVALS)) % INTERVALS);
        unsigned int current = (unsigned int)((now / (second / INTERVALS)) % INTERVALS);
        if (current > last) {
            for (unsigned int i = last + 1; i <= current; ++i) {
                m_counts[i] = 0;
            }
        } else if (current < last) {
            unsigned int i;
            for (i = 0; i <= current; ++i) {
                m_counts[i] = 0;
            }
            for (i = last + 1; i < INTERVALS; ++i) {
                m_counts[i] = 0;
            }
        }
    }
    m_total += count;
    m_counts[(now / INTERVAL_LENGTH) % INTERVALS] += count;
    m_lastTime = now;
    m_last = 0;
    for (int i = 0; i < INTERVALS; ++i) {
        m_last += m_counts[i];
    }
    if (Time(now - m_start) > second) {
        if (m_last < m_least) {
            m_least = m_last;
        }
        if (m_last > m_most) {
            m_most = m_last;
        }
    }
}

// PerfCounter::SetValue -- does nothing in this build. The name is a guess.
void PerfCounter::SetValue(int, Time)
{
}

// PerfCounter::GetAverage -- the events of a second since the start. The name is invented.
unsigned int PerfCounter::GetAverage(Time now)
{
    Count(now, 0);
    Time second;
    Time::GetSecond(&second);
    if (Time(now - m_start) > second) {
        return (unsigned int)((float)m_total / (float)(unsigned int)((now - m_start) / second) + 0.5f);
    }
    return 0;
}

// PerfCounter::GetTotal -- all events. The name is invented.
unsigned int PerfCounter::GetTotal(Time now)
{
    Count(now, 0);
    return m_total;
}

// PerfCounter::GetLeast -- the fewest events of a second. The name is invented.
unsigned int PerfCounter::GetLeast(Time now)
{
    Count(now, 0);
    return m_least;
}

// PerfCounter::GetMost -- the most events of a second. The name is invented.
unsigned int PerfCounter::GetMost(Time now)
{
    Count(now, 0);
    return m_most;
}

// PerfCounter::GetLast -- the events of the last second. The name is invented.
unsigned int PerfCounter::GetLast(Time now)
{
    Count(now, 0);
    return m_last;
}

// PerfCounter::IsFigure -- whether a figure has this number. The name is invented.
bool PerfCounter::IsFigure(int figure)
{
    return figure >= FIGURE_NONE && figure <= FIGURE_TOTAL;
}

// PerfCounter::Increase -- counts some events. The name is invented.
void PerfCounter::Increase(int count, Time now)
{
    Count(now, count);
}

// PerfCounter::Decrease -- takes some events back. The name is invented.
void PerfCounter::Decrease(int count, Time now)
{
    Count(now, -count);
}

// PerfCounter::Print -- writes the figures to the log. The name is invented.
void PerfCounter::Print()
{
    Time now = Clock::GetNow();
    Log::Printf(LOG_WARNING, L"PerfCounter %s: L=%d, T=%d, Mn= %d, Mx=%d, A=%d", m_name.GetText(), GetLast(now),
        GetTotal(now), GetLeast(now), GetMost(now), GetAverage(now));
}

// PerfCounter::GetFigure -- the name is invented.
unsigned int PerfCounter::GetFigure(Figure figure)
{
    switch (figure) {
    case FIGURE_LAST:
        return GetLast(Clock::GetNow());
    case FIGURE_AVERAGE:
        return GetAverage(Clock::GetNow());
    case FIGURE_LEAST:
        return GetLeast(Clock::GetNow());
    case FIGURE_MOST:
        return GetMost(Clock::GetNow());
    case FIGURE_TOTAL:
        return GetTotal(Clock::GetNow());
    default:
        return 0;
    }
}

// PerfCounter::PrintAll -- writes the figures of all counters to the log. The name is invented.
void PerfCounter::PrintAll(bool onlyUsed)
{
    ScopedLock lock(s_registry.m_lock);
    std::list<PerfCounter *, MemAllocator<PerfCounter *> >::iterator i = s_registry.m_counters.begin();
    while (i != s_registry.m_counters.end()) {
        if (!onlyUsed || (*i)->GetMost(Clock::GetNow()) != 0) {
            (*i)->Print();
        }
        ++i;
    }
}

// PerfCounterRegistry::Remove -- takes a counter off the list. The name is invented.
void PerfCounterRegistry::Remove(PerfCounter *const &counter)
{
    ScopedLock lock(m_lock);
    m_counters.remove(counter);
}

// PerfCounterRegistry::~PerfCounterRegistry -- forgets the counters.
PerfCounterRegistry::~PerfCounterRegistry()
{
}

// PerfCounterRegistry::PerfCounterRegistry -- starts with an empty list.
PerfCounterRegistry::PerfCounterRegistry()
{
}

// PerfCounter::~PerfCounter -- takes the counter off the list.
PerfCounter::~PerfCounter()
{
    ScopedLock lock(s_registry.m_lock);
    s_registry.Remove(this);
}

// PerfCounterRegistry::Add -- puts a counter on the list. The name is invented.
void PerfCounterRegistry::Add(PerfCounter *const &counter)
{
    ScopedLock lock(m_lock);
    m_counters.push_back(counter);
}

// PerfCounter::PerfCounter -- starts to count.
PerfCounter::PerfCounter(const wchar_t *name, Time now)
    : m_name(name)
{
    Reset(now);
    ScopedLock lock(s_registry.m_lock);
    s_registry.Add(this);
}

} // namespace Quazal
