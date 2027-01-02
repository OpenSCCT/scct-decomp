// locked_value.h -- a number that several threads change
#ifndef CAMPAIGN_QUAZAL_LOCKED_VALUE_H
#define CAMPAIGN_QUAZAL_LOCKED_VALUE_H

#include "critical_section.h"

namespace Quazal {

// The names are invented.
class LockedValue {
public:
    LockedValue() { m_value = 0; }                                                      // 0x47d4c0
    ~LockedValue() {}                                                                   // 0x47d4e0

    int Get() const { return m_value; }                                                 // 0x47d4f0

    // Exchange -- stores a number and gives the old one back. The name is invented.
    int Exchange(int value)                                                             // 0x47d500
    {
        m_lock.Enter();
        int old = m_value;
        m_value = value;
        m_lock.Leave();
        return old;
    }

    // Raise -- stores 1 and gives the old number back. The name is invented.
    int Raise()                                                                         // 0x47d540
    {
        m_lock.Enter();
        int old = m_value;
        m_value = 1;
        m_lock.Leave();
        return old;
    }

private:
    int m_value;                    // +0x00
    CriticalSection m_lock;         // +0x04
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_LOCKED_VALUE_H
