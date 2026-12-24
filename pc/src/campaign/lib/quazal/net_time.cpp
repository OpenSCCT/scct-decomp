// net_time.cpp -- arithmetic on the points in time of the Quazal Net-Z library
#include "net_time.h"

namespace Quazal {

// Time::operator= -- copies a point in time. The name of the class is invented.
Time &Time::operator=(const Time &other)
{
    m_milliseconds = other.m_milliseconds;
    return *this;
}

// Time::operator= -- takes a count of milliseconds. The name of the class is invented.
Time &Time::operator=(unsigned __int64 milliseconds)
{
    m_milliseconds = milliseconds;
    return *this;
}

// Time::operator unsigned __int64 -- the count of milliseconds. The name of the class is invented.
Time::operator unsigned __int64() const
{
    return m_milliseconds;
}

// Time::GetValue -- the count of milliseconds. The name is invented.
unsigned __int64 Time::GetValue() const
{
    return m_milliseconds;
}

// Time::operator- -- the time that has passed since another point. The name of the class is invented.
__int64 Time::operator-(const Time &other) const
{
    return (__int64)m_milliseconds - (__int64)other.m_milliseconds;
}

// Time::operator-= -- moves the point back by a signed duration. The name of the class is invented.
Time &Time::operator-=(int milliseconds)
{
    m_milliseconds -= milliseconds;
    return *this;
}

// Time::operator+= -- moves the point on by a signed duration. The name of the class is invented.
Time &Time::operator+=(int milliseconds)
{
    m_milliseconds += milliseconds;
    return *this;
}

// Time::operator-= -- moves the point back. The name of the class is invented.
Time &Time::operator-=(unsigned __int64 milliseconds)
{
    m_milliseconds -= milliseconds;
    return *this;
}

// Time::operator+= -- moves the point on. The name of the class is invented.
Time &Time::operator+=(unsigned __int64 milliseconds)
{
    m_milliseconds += milliseconds;
    return *this;
}

// Time::operator- -- the point a signed duration earlier. The name of the class is invented.
Time Time::operator-(int milliseconds) const
{
    return Time(m_milliseconds - milliseconds);
}

// Time::operator+ -- the point a signed duration later. The name of the class is invented.
Time Time::operator+(int milliseconds) const
{
    return Time(m_milliseconds + milliseconds);
}

// Time::operator- -- the point a duration earlier. The name of the class is invented.
Time Time::operator-(unsigned __int64 milliseconds) const
{
    return Time(m_milliseconds - milliseconds);
}

// Time::operator+ -- the point a duration later. The name of the class is invented.
Time Time::operator+(unsigned __int64 milliseconds) const
{
    return Time(m_milliseconds + milliseconds);
}

// Time::ScaleUp -- multiplies by a factor of 1 or more, in halves when the count is long. The name is invented.
Time Time::ScaleUp(float factor) const
{
    if (m_milliseconds > 0xffffffff) {
        __int64 high = (__int64)(m_milliseconds >> 32);
        __int64 low = (__int64)(m_milliseconds & 0xffffffff);
        return Time((unsigned __int64)(high * factor) * 0x100000000 + (unsigned __int64)(low * factor));
    }
    return Time((unsigned __int64)factor * m_milliseconds);
}

// Time::ScaleDown -- divides by a divisor above 1. The name is invented.
Time Time::ScaleDown(float divisor) const
{
    Time quotient(m_milliseconds / (unsigned __int64)divisor);
    int remainder = (int)(m_milliseconds - quotient.ScaleUp(divisor).m_milliseconds);
    return Time(quotient.m_milliseconds + (int)(remainder / divisor));
}

// Time::operator* -- multiplies by any factor. The name of the class is invented.
Time Time::operator*(float factor) const
{
    if (factor == 0.0f) {
        return Time(0);
    }
    if (factor == 1.0f) {
        return *this;
    }
    if (factor > 1.0f) {
        return ScaleUp(factor);
    }
    return ScaleDown(1.0f / factor);
}

} // namespace Quazal
