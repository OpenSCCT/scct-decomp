// timeout.cpp -- the limit of a loop that waits, for the Quazal Net-Z library
#include "last_error.h"
#include "log.h"
#include "platform.h"
#include "timeout.h"

namespace Quazal {

// Timeout::WarnWhenExceeded -- only writes a line to the log at the limit. The name is invented.
void Timeout::WarnWhenExceeded()
{
    m_reaction = REACTION_WARN;
}

// Timeout::FailWhenExceeded -- ends the loop with an error at the limit. The name is invented.
void Timeout::FailWhenExceeded()
{
    m_reaction = REACTION_FAIL;
}

// Timeout::GetElapsed -- the milliseconds at the last look. The name is invented.
unsigned int Timeout::GetElapsed() const
{
    return m_elapsed;
}

// Timeout::GetLimit -- the milliseconds that are allowed. The name is invented.
unsigned int Timeout::GetLimit() const
{
    return m_limit;
}

// Timeout::Timeout -- starts to measure. The name is invented.
Timeout::Timeout(unsigned int interval, unsigned int limit)
{
    m_interval = interval;
    m_limit = limit;
    m_start = Clock::GetNow();
    m_elapsed = 0;
    unk_1c = 1000;
    m_reaction = REACTION_WARN;
    unk_20 = 0x400000;
    m_bExceeded = false;
}

// Timeout::Wait -- sleeps and tells whether the loop may go on. The log line gives the parameters' meaning.
bool Timeout::Wait(const wchar_t *file, unsigned int line, const wchar_t *condition)
{
    SleepFor(m_interval);
    m_elapsed = (unsigned int)(Clock::GetNow() - m_start);
    if (m_elapsed > m_limit && m_limit != NEVER) {
        m_bExceeded = true;
        switch (m_reaction) {
        case REACTION_WARN:
            Log::Printf(LOG_CRITICAL, L"Timeout occured waiting to satisfy %s, at <%s,%d>", condition, file, line);
            break;
        case REACTION_FAIL:
            SignalError(0, 0, 0xe000000c, 0);
            return false;
        }
    }
    return true;
}

// Timeout::GetRemaining -- the milliseconds that are left. The name is invented.
unsigned int Timeout::GetRemaining()
{
    if (m_limit == NEVER) {
        return NEVER;
    }
    m_elapsed = (unsigned int)(Clock::GetNow() - m_start);
    if (m_limit > m_elapsed) {
        return m_limit - m_elapsed;
    }
    return 0;
}

} // namespace Quazal
