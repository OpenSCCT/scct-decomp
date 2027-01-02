// udp_transport_queues.cpp -- empties the two queues of the UDP transport
#include "udp_transport.h"

namespace Quazal {

// UDPTransport::HandleForeignData -- offers data that is no packet to everyone who may know it, and tells whether nobody
// did. The name is from packet_socket.h.
bool UDPTransport::HandleForeignData(Buffer *data, InetAddress *sender)
{
    InstanceTable::GetInstance(InstanceControl::INDEX_ROOT_TRANSPORT);
    ScopedLock lock(Scheduler::GetDispatchLock());
    List<ForeignDataHandler *>::iterator i = m_handlers.begin();
    while (i != m_handlers.end()) {
        StationURL url;
        url.SetInetAddress(sender);
        if ((*i)->Handle(data, &url)) {
            return false;
        }
        ++i;
    }
    return true;
}

// UDPTransport::GetSocket -- the socket of Windows for the port of this station, or 0. The name is invented.
SOCKET UDPTransport::GetSocket()
{
    QueuingSocket *socket = FindSocket(m_port);
    if (socket != 0) {
        return socket->GetSocket();
    }
    return 0;
}

// UDPTransport::SendWaitingPackets -- sends packets until a socket is busy. The name is invented.
void UDPTransport::SendWaitingPackets()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    if (GetOutputEmulation()->HasStarted()) {
        EmulatedPacket *waiting;
        while (GetOutputEmulation()->Look(&waiting)) {
            QueuingSocket *socket = FindSocket(waiting->GetPort());
            if (socket != 0) {
                if (socket->IsSending()) {
                    return;
                }
                socket->Send(waiting->GetPacket());
            }
            GetOutputEmulation()->RemoveFirst();
        }
    } else {
        ScopedLock queueLock(Scheduler::GetDispatchLock());
        while (m_pFirstOutgoing != 0) {
            Packet *packet = m_pFirstOutgoing;
            unsigned short port = packet->m_port;
            QueuingSocket *socket = FindSocket(port);
            if (socket != 0) {
                if (socket->IsSending()) {
                    break;
                }
                socket->Send(packet);
                m_pFirstOutgoing = m_pFirstOutgoing->m_pNext;
                m_outgoingCount.Decrease(1);
                packet->m_pNext = 0;
                packet->ReleaseReference();
            } else {
                m_pFirstOutgoing = m_pFirstOutgoing->m_pNext;
                packet->m_pNext = 0;
                m_outgoingCount.Decrease(1);
                packet->ReleaseReference();
            }
        }
        if (m_pFirstOutgoing == 0) {
            m_pLastOutgoing = 0;
        }
    }
}

} // namespace Quazal
