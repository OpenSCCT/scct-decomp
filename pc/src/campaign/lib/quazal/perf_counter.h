// perf_counter.h -- counts events and knows how many have happened in the last second
#ifndef CAMPAIGN_QUAZAL_PERF_COUNTER_H
#define CAMPAIGN_QUAZAL_PERF_COUNTER_H

#include "critical_section.h"
#include "mem_allocator.h"
#include "net_time.h"
#include "quazal_string.h"

#include <list>

namespace Quazal {

class PerfCounter;

// Every counter of the program. The names are invented.
class PerfCounterRegistry {
public:
    PerfCounterRegistry();                                                              // 0x4e4ef0
    ~PerfCounterRegistry();                                                             // 0x4e4e90

    void Remove(PerfCounter *const &counter);                                           // 0x4e4d90
    void Add(PerfCounter *const &counter);                                              // 0x4e5030

    CriticalSection m_lock;                                                             // +0x00
    std::list<PerfCounter *, MemAllocator<PerfCounter *> > m_counters;                  // +0x04
};

#pragma pack(push, 4)

// Its log line, "PerfCounter %s: L=%d, T=%d, Mn= %d, Mx=%d, A=%d", names the class. The other names are invented.
class PerfCounter {
public:
    enum { INTERVALS = 10, INTERVAL_LENGTH = 100 };

    // The figures.
    enum Figure {
        FIGURE_NONE = 0,
        FIGURE_LAST = 1,
        FIGURE_AVERAGE = 2,
        FIGURE_LEAST = 3,
        FIGURE_MOST = 4,
        FIGURE_TOTAL = 5
    };

    PerfCounter(const wchar_t *name, Time now);                                         // 0x4e5090
    ~PerfCounter();                                                                     // 0x4e4e20

    void Reset(Time now);                                                               // 0x4e41d0
    void Count(Time now, int count);                                                    // 0x4e4230
    void SetValue(int value, Time now);                                                 // 0x4e4410
    unsigned int GetAverage(Time now);                                                  // 0x4e4420
    unsigned int GetTotal(Time now);                                                    // 0x4e44e0
    unsigned int GetLeast(Time now);                                                    // 0x4e4500
    unsigned int GetMost(Time now);                                                     // 0x4e4520
    unsigned int GetLast(Time now);                                                     // 0x4e4540
    static bool IsFigure(int figure);                                                   // 0x4e4560
    void Increase(int count, Time now);                                                 // 0x4e4710
    void Decrease(int count, Time now);                                                 // 0x4e4730
    void Print();                                                                       // 0x4e4750
    unsigned int GetFigure(Figure figure);                                              // 0x4e4830
    static void PrintAll(bool onlyUsed);                                                // 0x4e4cc0

    void SetName(const wchar_t *name) { m_name = name; }

private:
    String m_name;                      // +0x00
    unsigned int m_counts[INTERVALS];   // +0x04: of the tenths of a second
    unsigned int m_least;               // +0x2c
    unsigned int m_most;                // +0x30
    unsigned int m_last;                // +0x34: in the last second
    unsigned int m_total;               // +0x38
    Time m_lastTime;                    // +0x3c
    Time m_start;                       // +0x44

    static PerfCounterRegistry s_registry;      // 0x1131b2ec
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PERF_COUNTER_H
