// net_time.h -- a point in time of the Quazal Net-Z library, in milliseconds
#ifndef CAMPAIGN_QUAZAL_NET_TIME_H
#define CAMPAIGN_QUAZAL_NET_TIME_H

namespace Quazal {

// The library packs its structures to four bytes: Job and Scheduler hold a Time at an odd multiple of four.
#pragma pack(push, 4)

// A 64-bit count of milliseconds. The names of the class and of its functions are invented.
class Time {
public:
    Time() : m_milliseconds(0) {}
    Time(unsigned __int64 milliseconds) : m_milliseconds(milliseconds) {}
    ~Time() {}

    Time &operator=(const Time &other);                     // 0x495f50
    Time &operator=(unsigned __int64 milliseconds);         // 0x495f70

    bool operator==(const Time &other) const { return m_milliseconds == other.m_milliseconds; }
    bool operator<(const Time &other) const { return m_milliseconds < other.m_milliseconds; }
    bool operator>(const Time &other) const { return m_milliseconds > other.m_milliseconds; }
    bool operator<=(const Time &other) const { return m_milliseconds <= other.m_milliseconds; }
    bool operator>=(const Time &other) const { return m_milliseconds >= other.m_milliseconds; }

    operator unsigned __int64() const;                      // 0x495f90
    unsigned __int64 GetValue() const;                      // 0x495fa0
    __int64 operator-(const Time &other) const;             // 0x495fb0
    Time &operator-=(int milliseconds);                     // 0x495fd0
    Time &operator+=(int milliseconds);                     // 0x495ff0
    Time &operator-=(unsigned __int64 milliseconds);        // 0x496010
    Time &operator+=(unsigned __int64 milliseconds);        // 0x496030
    Time operator-(int milliseconds) const;                 // 0x496050
    Time operator+(int milliseconds) const;                 // 0x496070
    Time operator-(unsigned __int64 milliseconds) const;    // 0x496090
    Time operator+(unsigned __int64 milliseconds) const;    // 0x4960b0

    static void GetSecond(Time *second);                    // 0x496280

    Time ScaleUp(float factor) const;                       // 0x4960d0
    Time ScaleDown(float divisor) const;                    // 0x496160
    Time operator*(float factor) const;                     // 0x4961d0

private:
    unsigned __int64 m_milliseconds;                        // +0x00
};

#pragma pack(pop)

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_NET_TIME_H
