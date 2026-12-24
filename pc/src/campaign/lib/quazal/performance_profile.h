// performance_profile.h -- measures how long a part of the Quazal Net-Z library takes
#ifndef CAMPAIGN_QUAZAL_PERFORMANCE_PROFILE_H
#define CAMPAIGN_QUAZAL_PERFORMANCE_PROFILE_H

#include "clock.h"
#include "critical_section.h"
#include "list.h"
#include "quazal_string.h"

namespace Quazal {

class PerformanceProfile;

// Every profile of the program. The names are invented.
class ProfileRegistry {
public:
    ProfileRegistry();                                  // 0x4dd5d0
    ~ProfileRegistry();                                 // 0x4dd570

    void Remove(PerformanceProfile *const &profile);          // 0x4dd460
    void Add(PerformanceProfile *const &profile);             // 0x4dd710

    CriticalSection m_lock;                             // +0x00
    std::list<PerformanceProfile *, MemAllocator<PerformanceProfile *> > m_profiles;     // +0x04
};

#pragma pack(push, 4)

// The log lines call it a profiling unit. The names of the class and of its members are invented.
class PerformanceProfile {
public:
    PerformanceProfile(const wchar_t *name, unsigned int period);       // 0x4dd770
    ~PerformanceProfile();                                              // 0x4dd4f0

    void SetName(const wchar_t *name) { m_name = name; }                 // 0x4c13a0
    unsigned int GetCount() const;                                      // 0x4dcd00
    TickCount GetAverage() const;                                       // 0x4dcd10
    void Print();                                                       // 0x4dced0
    void Add(TickCount ticks);                                          // 0x4dd200

private:
    void Reset(unsigned int period)
    {
        m_count = 0;
        m_total = TickCount();
        m_least = TickCount((unsigned __int64)-1);
        m_most = TickCount();
        m_period = period;
    }

    TickCount m_total;              // +0x00
    TickCount m_least;              // +0x08
    TickCount m_most;               // +0x10
    TickCount m_last;               // +0x18
    Time m_start;                   // +0x20
    unsigned int m_count;           // +0x28
    unsigned int m_period;          // +0x2c: milliseconds between two reports, or 0
    String m_name;                  // +0x30
    bool m_bPrinted;                // +0x34
    unsigned short m_report;        // +0x36: number of the last report

    static ProfileRegistry s_registry;      // 0x1131b2cc
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PERFORMANCE_PROFILE_H
