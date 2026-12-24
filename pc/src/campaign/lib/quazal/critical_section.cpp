// critical_section.cpp -- the locks of the Quazal Net-Z library
#include "critical_section.h"

namespace Quazal {

// CriticalSection::Lock -- the same as Enter, which every known caller uses. The name is invented.
void CriticalSection::Lock()
{
    if (!g_bLockingDisabled) {
        m_mutex.Enter();
    }
}

// CriticalSection::Unlock -- the same as Leave, which every known caller uses. The name is invented.
void CriticalSection::Unlock()
{
    if (!g_bLockingDisabled) {
        m_mutex.Leave();
    }
}

// CriticalSection::Enter -- waits for the lock, unless locking is disabled. The name is invented.
void CriticalSection::Enter()
{
    if (!g_bLockingDisabled) {
        m_mutex.Enter();
    }
}

// CriticalSection::Leave -- frees the lock, unless locking is disabled. The name is invented.
void CriticalSection::Leave()
{
    if (!g_bLockingDisabled) {
        m_mutex.Leave();
    }
}

// CriticalSection::CriticalSection -- a copy gets a lock of its own. The name of the class is invented.
CriticalSection::CriticalSection(const CriticalSection &)
{
    *this = CriticalSection();
}

// CriticalSection::operator= -- a lock is never copied. The name of the class is invented.
CriticalSection &CriticalSection::operator=(const CriticalSection &)
{
    return *this;
}

} // namespace Quazal
