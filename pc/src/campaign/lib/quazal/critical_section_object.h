// critical_section_object.h -- the lock of critical_section.h for objects that own one by a pointer
#ifndef CAMPAIGN_QUAZAL_CRITICAL_SECTION_OBJECT_H
#define CAMPAIGN_QUAZAL_CRITICAL_SECTION_OBJECT_H

// The other headers of the library include critical_section.h: this one stands in for it.
#define CAMPAIGN_QUAZAL_CRITICAL_SECTION_H

#include "platform_api.h"
#include "root_object.h"

namespace Quazal {

extern bool g_bLockingDisabled;     // 0x1131a67c: no lock is taken while it is set. The name is invented.

// VIEW: all of CriticalSection, to be joined with critical_section.h: it is allocated like every other object
class CriticalSection : public RootObject {
public:
    CriticalSection();              // 0x48b2d0
    ~CriticalSection();             // 0x48b2e0
    void Enter();                   // 0x48b2f0
    void Leave();                   // 0x48b300

private:
    void *m_pSection;               // +0x00
};

// VIEW: all of ScopedLock, to be joined with critical_section.h
class ScopedLock {
public:
    ScopedLock(CriticalSection &section) : m_section(section)
    {
        if (!g_bLockingDisabled) {
            m_section.Enter();
        }
    }
    ~ScopedLock()
    {
        if (!g_bLockingDisabled) {
            m_section.Leave();
        }
    }

private:
    CriticalSection &m_section;
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CRITICAL_SECTION_OBJECT_H
