// transport_counters.cpp -- counts what a connection of the transport layer sends and receives
#include "transport_counters.h"

namespace Quazal {

// TransportCounters::GetCounter -- the name is invented.
TransportCounter *TransportCounters::GetCounter(int index)
{
    if (index > PACKETS_LOST) {
        return 0;
    }
    return &m_counters[index];
}

// TransportCounters::GetFigure -- one figure of one counter. The name is invented.
unsigned int TransportCounters::GetFigure(int index, PerfCounter::Figure figure)
{
    if (!PerfCounter::IsFigure(figure)) {
        return 0;
    }
    if (index > PACKETS_LOST) {
        return 0;
    } else {
        return m_counters[index].GetFigure(figure);
    }
}

// TransportCounters::TransportCounters -- names the counters.
TransportCounters::TransportCounters()
{
    m_counters[BITS_SENT].SetName(L"bits sent");
    m_counters[BITS_RECEIVED].SetName(L"bits received");
    m_counters[PACKETS_SENT].SetName(L"packets sent");
    m_counters[PACKETS_RECEIVED].SetName(L"packets received");
    m_counters[PACKETS_LOST].SetName(L"packets lost");
}

// TransportCounters::Increase -- the name is invented.
void TransportCounters::Increase(int index, int count)
{
    if (index <= PACKETS_LOST) {
        m_counters[index].Increase(count, Clock::GetNow());
    }
}

// TransportCounters::ClearValues -- does nothing in this build. The name is a guess.
void TransportCounters::ClearValues()
{
    for (int i = 0; i < COUNTERS; ++i) {
        m_counters[i].SetValue(-1, Clock::GetNow());
    }
}

// TransportCounters::Reset -- the name is invented.
void TransportCounters::Reset()
{
    for (int i = 0; i < COUNTERS; ++i) {
        m_counters[i].Reset(Clock::GetNow());
    }
}

} // namespace Quazal
