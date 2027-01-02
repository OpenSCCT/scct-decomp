// resend_timeout.cpp -- when a packet has to be sent again and when to give up
#include "resend_timeout.h"

namespace Quazal {

// ResendTimeout::ResendTimeout -- a timeout that is due at once and never expires.
ResendTimeout::ResendTimeout()
{
    m_next = (unsigned __int64)0;
    m_expiry = (unsigned __int64)0;
    m_interval = 0;
}

// ResendTimeout::operator< -- the one that is due first comes first.
bool ResendTimeout::operator<(const ResendTimeout &other) const
{
    __int64 next = other.m_next;
    return (__int64)m_next < next;
}

// ResendTimeout::SetExpiry -- gives up at this time. The name is invented.
void ResendTimeout::SetExpiry(Time expiry)
{
    m_expiry = expiry;
}

// ResendTimeout::GetInterval -- the name is invented.
unsigned int ResendTimeout::GetInterval() const
{
    return m_interval;
}

// ResendTimeout::GetNextTime -- the name is invented.
Time ResendTimeout::GetNextTime() const
{
    return m_next;
}

// ResendTimeout::SetExpiry -- gives up after so many milliseconds from now. The name is invented.
void ResendTimeout::SetExpiry(int milliseconds)
{
    SetExpiry(Clock::GetNow() + milliseconds);
}

// ResendTimeout::IsExpired -- whether it is time to give up. The name is invented.
bool ResendTimeout::IsExpired() const
{
    return m_expiry > Time(0) && (__int64)m_expiry < (__int64)Clock::GetNow();
}

// ResendTimeout::IsDue -- whether it is time to send again. The name is invented.
bool ResendTimeout::IsDue() const
{
    return (__int64)m_next < (__int64)Clock::GetNow();
}

// ResendTimeout::Restart -- waits for the whole interval once more. The name is invented.
void ResendTimeout::Restart()
{
    m_next = Clock::GetNow() + (int)m_interval;
}

} // namespace Quazal
