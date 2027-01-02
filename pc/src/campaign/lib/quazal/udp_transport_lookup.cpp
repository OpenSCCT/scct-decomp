// udp_transport_lookup.cpp -- the sockets, streams and addresses of the UDP transport
#include "udp_transport.h"

namespace Quazal {

// UDPTransport::Append -- puts a packet at the end of a queue unless it waits already. The name is invented.
bool UDPTransport::Append(CriticalSection *lock, Packet **first, Packet **last, Packet *packet)
{
    ScopedLock scopedLock(*lock);
    if (packet->m_pNext == 0 && packet != *last) {
        packet->AddReference();
        if (*first == 0) {
            *first = packet;
        } else {
            (*last)->m_pNext = packet;
        }
        *last = packet;
        return true;
    }
    return false;
}

// UDPTransport::GetAddressCount -- how many addresses other computers can reach. The name is invented.
unsigned int UDPTransport::GetAddressCount()
{
    if (m_interfaces.GetCount() == 0) {
        m_interfaces.Fill();
    }
    if (m_interfaces.GetCount() != 0) {
        if (m_interfaces.GetLoopbackCount() == m_interfaces.GetCount()) {
            return 1;
        }
        unsigned int loopbacks = m_interfaces.GetLoopbackCount();
        return m_interfaces.GetCount() - loopbacks;
    }
    return 0;
}

// UDPTransport::GetAddress -- one of these addresses, or 0. The name is invented.
unsigned int UDPTransport::GetAddress(unsigned int index)
{
    if (m_interfaces.GetCount() == 0) {
        m_interfaces.Fill();
    }
    if (index < GetAddressCount()) {
        if (m_interfaces.GetLoopbackCount() == m_interfaces.GetCount()) {
            return m_interfaces.Get(0)->GetAddress();
        }
        unsigned int found = 0;
        for (unsigned int i = 0; i < m_interfaces.GetCount(); ++i) {
            if ((m_interfaces.Get(i)->GetFlags() & InterfaceTable::FLAG_LOOPBACK) == 0) {
                if (found == index) {
                    return m_interfaces.Get(i)->GetAddress();
                }
                ++found;
            }
        }
    }
    return 0;
}

// UDPTransport::GetStreamCount -- how many virtual ports are in use. The name is invented.
unsigned int UDPTransport::GetStreamCount()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    return m_streams.size();
}

// UDPTransport::GetSocketCount -- how many ports are open. The name is invented.
unsigned int UDPTransport::GetSocketCount()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    return m_sockets.size();
}

// UDPTransport::FindSocket -- the socket of an open port, or 0. The name is invented.
QueuingSocket *UDPTransport::FindSocket(unsigned short port)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    SocketMap::iterator i;
    i = m_sockets.find(port);
    if (i == m_sockets.end()) {
        return 0;
    }
    return i->second;
}

// UDPTransport::FindStream -- the stream of a virtual port, or 0. The name is invented.
TransportStream *UDPTransport::FindStream(VirtualPort port)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    StreamMap::iterator i;
    i = m_streams.find(port);
    if (i == m_streams.end()) {
        return 0;
    }
    return i->second;
}

} // namespace Quazal
