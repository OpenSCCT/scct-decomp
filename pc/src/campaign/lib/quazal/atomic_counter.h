// atomic_counter.h -- a counter that several threads of the Quazal Net-Z library may change
#ifndef CAMPAIGN_QUAZAL_ATOMIC_COUNTER_H
#define CAMPAIGN_QUAZAL_ATOMIC_COUNTER_H

#include "critical_section.h"

namespace Quazal {

// The names are invented.
class AtomicCounter {
public:
    int operator++(int)
    {
        if (!g_bLockingDisabled) {
            m_lock.Enter();
        }
        int value = m_value++;
        if (!g_bLockingDisabled) {
            m_lock.Leave();
        }
        return value;
    }

    int operator--(int)             // 0x4bf970
    {
        if (!g_bLockingDisabled) {
            m_lock.Enter();
        }
        int value = m_value--;
        if (!g_bLockingDisabled) {
            m_lock.Leave();
        }
        return value;
    }

private:
    int m_value;                    // +0x00
    CriticalSection m_lock;         // +0x04
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ATOMIC_COUNTER_H
