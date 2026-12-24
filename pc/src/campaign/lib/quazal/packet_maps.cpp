// packet_maps.cpp -- the maps from the sequence number of a packet to the packet
#include <functional>
#include <map>
#include <stdlib.h>

#include "mem_allocator.h"

namespace Quazal {

class PacketIn;
class PacketOut;

// Orders sequence numbers that start again at 0 after 0xffff. The names are invented.
class SequenceNumber {
public:
    // Get -- the number. The name is invented.
    unsigned short Get() const { return m_value; }

    bool operator<(const SequenceNumber &other) const
    {
        int distance = m_value - other.m_value;
        if (abs(distance) >= 0x8000) {
            if (m_value < other.m_value) {
                distance += 0x10000;
            } else {
                distance -= 0x10000;
            }
        }
        return distance > 0;
    }

private:
    unsigned short m_value;         // +0x00
};

} // namespace Quazal

template class std::map<Quazal::SequenceNumber, Quazal::PacketIn *, std::less<Quazal::SequenceNumber>,
    Quazal::MemAllocator<std::pair<const Quazal::SequenceNumber, Quazal::PacketIn *> > >;

template class std::map<Quazal::SequenceNumber, Quazal::PacketOut *, std::less<Quazal::SequenceNumber>,
    Quazal::MemAllocator<std::pair<const Quazal::SequenceNumber, Quazal::PacketOut *> > >;
