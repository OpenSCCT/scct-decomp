// virtual_port_map.cpp -- the map from a port of this station to the stream that uses it, from UDPTransport.cpp
#include <functional>
#include <map>

#include "mem_allocator.h"

namespace Quazal {

class QueuingSocket;
class TransportStream;

// VIEW: to be joined with packet.h
// One of the ports that share a socket, with the kind of stream in the upper half. The names are invented.
class VirtualPort {
public:
    VirtualPort(unsigned char streamType, unsigned char port);                          // 0x4c87f0
    VirtualPort(const VirtualPort &other) : m_value(other.m_value) {}

    int operator>(const VirtualPort &other) const;                                      // 0x4c8840

private:
    unsigned char m_value;          // +0x00
};

// VirtualPort::VirtualPort -- puts the kind of stream into the upper half. The name follows from the class.
VirtualPort::VirtualPort(unsigned char streamType, unsigned char port)
{
    m_value = (streamType << 4) | port;
}

// VirtualPort::operator> -- orders the ports for the map. The name is invented.
int VirtualPort::operator>(const VirtualPort &other) const
{
    return other.m_value < m_value;
}

} // namespace Quazal

// The map of UDPTransport. It looks a port up, adds it and removes it.
template class std::map<Quazal::VirtualPort, Quazal::TransportStream *, std::greater<Quazal::VirtualPort>,
    Quazal::MemAllocator<std::pair<const Quazal::VirtualPort, Quazal::TransportStream *> > >;

// The tree behind that map.
template class std::_Tree<std::_Tmap_traits<Quazal::VirtualPort, Quazal::TransportStream *,
    std::greater<Quazal::VirtualPort>,
    Quazal::MemAllocator<std::pair<const Quazal::VirtualPort, Quazal::TransportStream *> >, false> >;

// The tree behind the map from a port of the computer to its socket.
template class std::_Tree<std::_Tmap_traits<unsigned short, Quazal::QueuingSocket *, std::less<unsigned short>,
    Quazal::MemAllocator<std::pair<const unsigned short, Quazal::QueuingSocket *> >, false> >;
