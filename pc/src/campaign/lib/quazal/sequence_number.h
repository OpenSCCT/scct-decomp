// sequence_number.h -- the number of a packet of the reliable transport
#ifndef CAMPAIGN_QUAZAL_SEQUENCE_NUMBER_H
#define CAMPAIGN_QUAZAL_SEQUENCE_NUMBER_H

#include <stdlib.h>

namespace Quazal {

// A count that starts again at 0 after 65535. The names of the class and of its functions are invented.
class SequenceNumber {
public:
    SequenceNumber() : m_value(0) {}                                                        // 0x4e06c0
    SequenceNumber(const SequenceNumber &other) : m_value(other.m_value) {}                 // 0x4e06d0
    SequenceNumber(unsigned short value) : m_value(value) {}                                // 0x4e06e0
    SequenceNumber &operator=(const SequenceNumber &other)                                  // 0x4e06f0
    {
        m_value = other.m_value;
        return *this;
    }

    unsigned short GetValue() const { return m_value; }
    void operator++(int) { m_value++; }                                                     // 0x4e79c0
    bool operator==(const SequenceNumber &other) const { return m_value == other.m_value; } // 0x4e79d0
    bool operator!=(const SequenceNumber &other) const { return other.m_value != m_value; } // 0x4ed650
    SequenceNumber operator+(int count) const                                               // 0x4e7e40
    {
        return SequenceNumber((unsigned short)(m_value + count));
    }
    static int GetRange() { return 0x10000; }                                               // 0x4e7a00

    // GetDistance -- how far this number is ahead of the other one, over the restart. The name is invented.
    int GetDistance(const SequenceNumber &other) const                                      // 0x4e7e60
    {
        int mine = m_value;
        int theirs = other.m_value;
        int distance = mine - theirs;
        if (abs(distance) < 0x8000) {
            return distance;
        }
        return mine < theirs ? distance + 0x10000 : distance - 0x10000;
    }
    bool operator>(const SequenceNumber &other) const { return GetDistance(other) > 0; }    // 0x4ec4d0
    bool operator<(const SequenceNumber &other) const { return other.GetDistance(*this) > 0; }      // 0x4ec560
    bool operator>=(const SequenceNumber &other) const { return *this == other || *this > other; }  // 0x4ec6e0

private:
    unsigned short m_value;         // +0x00
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SEQUENCE_NUMBER_H
