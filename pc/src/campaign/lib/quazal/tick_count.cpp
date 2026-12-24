// tick_count.cpp -- converts values of the high-resolution counter for the Quazal Net-Z library
#include "tick_count.h"

namespace Quazal {

// TickCount::GetMilliseconds -- the ticks as milliseconds. The name is invented.
unsigned __int64 TickCount::GetMilliseconds() const
{
    return m_ticks * 1000 / GetFrequency();
}

// TickCount::GetMicroseconds -- the ticks as microseconds. The name is invented.
unsigned __int64 TickCount::GetMicroseconds() const
{
    return m_ticks * 1000000 / GetFrequency();
}

// TickCount::TickCount -- keeps a value of the counter. The name is invented.
TickCount::TickCount(__int64 ticks) : m_ticks(ticks)
{
}

} // namespace Quazal
