// tick_count.h -- the high-resolution counter of the processor for the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_TICK_COUNT_H
#define CAMPAIGN_QUAZAL_TICK_COUNT_H

namespace Quazal {

#pragma pack(push, 4)

// A value of the high-resolution counter. The names of the class and of its functions are invented.
class TickCount {
public:
    TickCount() : m_ticks(0) {}
    TickCount(unsigned __int64 ticks) : m_ticks(ticks) {}
    TickCount(const TickCount &other) : m_ticks(other.m_ticks) {}
    TickCount(__int64 ticks);                           // 0x4ab200

    static TickCount GetNow();                          // 0x4ab240
    TickCount &operator+=(const TickCount &other)
    {
        m_ticks += other.m_ticks;
        return *this;
    }
    TickCount operator-(const TickCount &other) const { return TickCount(m_ticks - other.m_ticks); }
    bool operator>(const TickCount &other) const { return m_ticks > other.m_ticks; }
    bool operator<(const TickCount &other) const { return m_ticks < other.m_ticks; }

    unsigned __int64 GetTicks() const { return m_ticks; }
    unsigned __int64 GetMilliseconds() const;           // 0x4ab1a0
    unsigned __int64 GetMicroseconds() const;           // 0x4ab1d0

private:
    static unsigned __int64 GetFrequency();             // 0x4ab270

    unsigned __int64 m_ticks;                                    // +0x00
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TICK_COUNT_H
