// round_trip_times.h -- how long an answer takes, smoothed as TCP does it
#ifndef CAMPAIGN_QUAZAL_ROUND_TRIP_TIMES_H
#define CAMPAIGN_QUAZAL_ROUND_TRIP_TIMES_H

namespace Quazal {

// The names of the class and of its members are invented.
class RoundTripTimes {
public:
    RoundTripTimes();                                                                       // 0x4eefe0
    ~RoundTripTimes();                                                                      // 0x4ef000

    void Add(int milliseconds);                                                             // 0x4ef010
    unsigned int GetAverage() const;                                                        // 0x4ef060
    unsigned int GetDeviation() const;                                                      // 0x4ef070
    int GetLast() const;                                                                    // 0x4ef080
    unsigned int GetTimeout() const;                                                        // 0x4ef0a0

private:
    unsigned int m_average;         // +0x00: eight times the average
    unsigned int m_deviation;       // +0x04: four times the average deviation
    int m_last;                     // +0x08: -1 until the first answer
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ROUND_TRIP_TIMES_H
