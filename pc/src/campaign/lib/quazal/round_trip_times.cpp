// round_trip_times.cpp -- how long an answer takes, smoothed as TCP does it
#include "round_trip_times.h"

namespace Quazal {

// RoundTripTimes::RoundTripTimes -- a quarter of a second until the first answer.
RoundTripTimes::RoundTripTimes()
    : m_average(2000), m_deviation(0), m_last(-1)
{
}

// RoundTripTimes::GetAverage -- milliseconds. The name is invented.
unsigned int RoundTripTimes::GetAverage() const
{
    return m_average >> 3;
}

// RoundTripTimes::GetDeviation -- milliseconds. The name is invented.
unsigned int RoundTripTimes::GetDeviation() const
{
    return m_deviation >> 2;
}

// RoundTripTimes::GetLast -- two seconds until an answer has come. The name is invented.
int RoundTripTimes::GetLast() const
{
    if (m_last == -1) {
        return 2000;
    }
    return m_last;
}

// RoundTripTimes::GetTimeout -- how long it makes sense to wait for an answer. The name is invented.
unsigned int RoundTripTimes::GetTimeout() const
{
    if (m_last == -1) {
        return 250;
    }
    return (m_deviation & ~3) + (m_average >> 3);
}

} // namespace Quazal
