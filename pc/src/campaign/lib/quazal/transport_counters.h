// transport_counters.h -- counts what a connection of the transport layer sends and receives
#ifndef CAMPAIGN_QUAZAL_TRANSPORT_COUNTERS_H
#define CAMPAIGN_QUAZAL_TRANSPORT_COUNTERS_H

#include "clock.h"
#include "perf_counter.h"

namespace Quazal {

// A counter that has a name from the start. The name is invented.
class TransportCounter : public PerfCounter {
public:
    TransportCounter() : PerfCounter(L"<transport unknown>", Clock::GetNow()) {}        // 0x4c8320
    ~TransportCounter() {}                                                              // 0x4c8290
};

// The names of the counters come from their texts. The other names are invented.
class TransportCounters {
public:
    enum Index {
        BITS_SENT = 0,
        BITS_RECEIVED = 1,
        PACKETS_SENT = 2,
        PACKETS_RECEIVED = 3,
        PACKETS_LOST = 4,
        COUNTERS = 5
    };

    TransportCounters();                                                                // 0x4c8380
    ~TransportCounters() {}                                                             // 0x4c82a0

    TransportCounter *GetCounter(int index);                                            // 0x4c82c0
    unsigned int GetFigure(int index, PerfCounter::Figure figure);                      // 0x4c82e0
    void Increase(int index, int count);                                                // 0x4c8440
    void ClearValues();                                                                 // 0x4c84b0
    void Reset();                                                                       // 0x4c8520

private:
    TransportCounter m_counters[COUNTERS];      // +0x00
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TRANSPORT_COUNTERS_H
