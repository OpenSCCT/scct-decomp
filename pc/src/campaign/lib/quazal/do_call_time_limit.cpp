// do_call_time_limit.cpp -- the time limit of a call about a duplicated object
#include "do_call_context.h"

#include "clock.h"

namespace Quazal {

// DOCallContext::IsLate -- whether the time is over. The name is invented.
bool DOCallContext::IsLate()
{
    if (m_timeLimit == Time(0)) {
        return false;
    }
    return Clock::GetLocalTime() > m_timeLimit;
}

} // namespace Quazal
