// water_mark.cpp -- a counter that remembers its extremes and its average, from WaterMark.cpp
#include "clock.h"
#include "log.h"
#include "water_mark.h"

namespace Quazal {

// WaterMark::Reset -- forgets the past. The name is invented.
void WaterMark::Reset(unsigned int value, unsigned int now)
{
    m_current = m_high = m_low = value;
    m_average = (float)value;
    m_totalWeight = 1.0f;
    m_lastUpdate = now;
}

// WaterMark::UpdateAverage -- lets the present value count for the time since the last update. Invented name.
void WaterMark::UpdateAverage(unsigned int now)
{
    float weight;
    if (m_period > 0) {
        weight = (float)(now - m_lastUpdate) / (float)m_period;
        if (weight > 1.0f) {
            weight = 1.0f;
        }
    } else {
        weight = 1.0f;
    }
    m_average = (1.0f - weight) * m_average + weight * (float)m_current;
    m_lastUpdate = now;
    m_totalWeight += weight;
}

// WaterMark::Increase -- adds to the value at a given time. The name is invented.
void WaterMark::Increase(unsigned int amount, unsigned int now)
{
    m_current += amount;
    UpdateAverage(now);
    if (m_current > m_high) {
        m_high = m_current;
    }
}

// WaterMark::Decrease -- subtracts from the value at a given time. The name is invented.
void WaterMark::Decrease(unsigned int amount, unsigned int now)
{
    m_current -= amount;
    UpdateAverage(now);
    if (m_current < m_low) {
        m_low = m_current;
    }
}

// WaterMark::GetCurrent -- the present value. The log line names it "Current".
unsigned int WaterMark::GetCurrent() const
{
    return m_current;
}

// WaterMark::GetHigh -- the greatest value so far. The log line names it "High".
unsigned int WaterMark::GetHigh() const
{
    return m_high;
}

// WaterMark::SetPeriod -- sets how far the average looks back. The name is invented.
void WaterMark::SetPeriod(unsigned int period)
{
    m_period = period;
}

// WaterMark::GetPeriod -- how far the average looks back. The name is invented.
unsigned int WaterMark::GetPeriod() const
{
    return m_period;
}

// WaterMark::GetLow -- the smallest value so far. The log line names it "Low".
unsigned int WaterMark::GetLow() const
{
    return m_low;
}

// WaterMark::GetAverage -- the rounded average. The log line names it "Average".
unsigned int WaterMark::GetAverage() const
{
    return (unsigned int)(m_average + 0.5f);
}

// WaterMark::Trace -- does nothing in this build. The name is invented.
void WaterMark::Trace(unsigned int) const
{
}

// WaterMark::Log -- writes a line about the counter. The name is invented.
void WaterMark::Log() const
{
    Log::Printf(LOG_WARNING, L"WaterMark %s: Current = %d, High = %d, Low = %d, Average = %7.2f", m_name, m_current,
                m_high, m_low, m_average);
}

// WaterMark::GetList -- all counters. The name is invented.
List<WaterMark *> *WaterMark::GetList()
{
    return s_pList;
}

// WaterMark::Reset -- forgets the past from now on. The name is invented.
void WaterMark::Reset(unsigned int value)
{
    Reset(value, (unsigned int)(unsigned __int64)Clock::GetNow());
}

// WaterMark::Set -- replaces the value. The name is invented.
void WaterMark::Set(unsigned int value)
{
    m_current = value;
    UpdateAverage((unsigned int)(unsigned __int64)Clock::GetNow());
    if (m_current > m_high) {
        m_high = m_current;
    }
    if (m_current < m_low) {
        m_low = m_current;
    }
}

// WaterMark::Increase -- adds to the value. The name is invented.
void WaterMark::Increase(unsigned int amount)
{
    Increase(amount, (unsigned int)(unsigned __int64)Clock::GetNow());
}

// WaterMark::Decrease -- subtracts from the value. The name is invented.
void WaterMark::Decrease(unsigned int amount)
{
    Decrease(amount, (unsigned int)(unsigned __int64)Clock::GetNow());
}

// WaterMark::ResetAll -- sets every counter to 0. The name is invented.
void WaterMark::ResetAll()
{
    for (List<WaterMark *>::iterator i = s_pList->begin(); i != s_pList->end(); ++i) {
        (*i)->Reset(0);
    }
}

// WaterMark::TraceAll -- walks through the counters without using them in this build. The name is invented.
void WaterMark::TraceAll()
{
    for (List<WaterMark *>::iterator i = s_pList->begin(); i != s_pList->end(); ++i) {
    }
}

// WaterMark::LogAll -- writes a line about every counter, or only about those that were used. Invented name.
void WaterMark::LogAll(bool usedOnly)
{
    for (List<WaterMark *>::iterator i = s_pList->begin(); i != s_pList->end(); ++i) {
        if (!usedOnly || (*i)->GetHigh() != 0) {
            (*i)->Log();
        }
    }
}

// WaterMark::Remove -- takes a counter off the list and deletes the list with the last one. Invented name.
void WaterMark::Remove(WaterMark *mark)
{
    s_pList->remove(mark);
    if (s_pList->empty()) {
        delete s_pList;
        s_pList = 0;
    }
}

// WaterMark::~WaterMark -- takes the counter off the list. WaterMark.cpp names the class.
WaterMark::~WaterMark()
{
    Remove(this);
}

// WaterMark::Add -- puts a counter on the list. The name is invented.
void WaterMark::Add(WaterMark *mark)
{
    if (s_pList == 0) {
        s_pList = new (L"WaterMark.cpp", 0x9d) List<WaterMark *>;
    }
    s_pList->push_back(mark);
}

// WaterMark::WaterMark -- makes a counter with the value 0. WaterMark.cpp names the class.
WaterMark::WaterMark(const wchar_t *name, unsigned int period) : m_name(name), m_period(period)
{
    Reset(0);
    Add(this);
}

// WaterMark::GetName -- the name in the log. The name is invented.
const wchar_t *WaterMark::GetName() const
{
    return m_name;
}

} // namespace Quazal
