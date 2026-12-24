// critical_section.h -- the locks of the Quazal Net-Z library, around Win32 critical sections
#ifndef CAMPAIGN_QUAZAL_CRITICAL_SECTION_H
#define CAMPAIGN_QUAZAL_CRITICAL_SECTION_H

#include "platform_api.h"
#include "root_object.h"

namespace Quazal {

extern bool g_bLockingDisabled;     // 0x1131a67c: no lock is taken while it is set. The name is invented.

// The lock of the platform. The name is invented.
class PlatformMutex {
public:
    PlatformMutex();                // 0x48b250
    ~PlatformMutex();               // 0x48b280

    void Enter();                   // 0x48b1f0
    void Leave();                   // 0x48b200

    static void *AllocateSection(const wchar_t *file, unsigned int line);   // 0x48b210
    static void ReleaseSection(void *section);                              // 0x48b230

private:
    CRITICAL_SECTION *m_pSection;   // +0x00
};

// A lock that does nothing while locking is disabled. The name is invented.
class CriticalSection {
public:
    CriticalSection();                                          // 0x48b2d0
    CriticalSection(const CriticalSection &other);              // 0x48b310
    ~CriticalSection();                                         // 0x48b2e0

    CriticalSection &operator=(const CriticalSection &other);   // 0x48b340

    void Lock();                                                // 0x48b2b0
    void Unlock();                                              // 0x48b2c0
    void Enter();                                               // 0x48b2f0
    void Leave();                                               // 0x48b300

private:
    PlatformMutex m_mutex;          // +0x00
};

// Holds a lock for the length of a block. The name is invented.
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

#endif // CAMPAIGN_QUAZAL_CRITICAL_SECTION_H
