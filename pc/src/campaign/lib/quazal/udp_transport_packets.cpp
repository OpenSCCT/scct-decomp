// udp_transport_packets.cpp -- takes packets from the streams to the sockets and back, from UDPTransport.cpp
#include "udp_transport.h"

namespace Quazal {

// UDPTransport::Deliver -- gives a packet to the stream of its virtual port. The name is invented.
void UDPTransport::Deliver(unsigned short port, VirtualPort destination, Packet *packet)
{
    TransportStream *stream = FindStream(destination);
    if (stream != 0) {
        unsigned short outerPort;
        bool isBlocked;
        if (GetTranslation() != 0) {
            unsigned short shownPort;
            {
                StationURL url;
                url.SetInetAddress(packet->GetAddress());
                isBlocked = GetTranslation()->BlocksReceiving(&url);
                shownPort = GetTranslation()->GetOuterPort(port);
            }
            outerPort = shownPort;
        } else {
            outerPort = port;
            isBlocked = false;
        }
        if (!isBlocked) {
            if (!stream->Deliver(outerPort, packet->GetSource().GetPort(), packet)) {
                HandleForeignData(packet->GetPayload(), packet->GetAddress());
                packet->ReleaseReference();
            }
        } else {
            packet->ReleaseReference();
        }
    } else {
        ScopedLock lock(Scheduler::GetDispatchLock());
        for (StreamMap::iterator i = m_streams.begin(); i != m_streams.end(); ++i) {
        }
        packet->ReleaseReference();
    }
}

// UDPTransport::Send -- queues a packet for the other station. The name is invented.
bool UDPTransport::Send(unsigned short port, VirtualPort::StreamType streamType, unsigned char sourcePort,
    unsigned char destinationPort, Packet *packet)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    unsigned short innerPort;
    if (GetTranslation() != 0) {
        bool isBlocked;
        {
            innerPort = GetTranslation()->GetInnerPort(port);
            StationURL url;
            url.SetInetAddress(packet->GetAddress());
            isBlocked = GetTranslation()->BlocksSending(&url);
        }
        if (isBlocked) {
            return true;
        }
    } else {
        innerPort = port;
    }
    packet->SetTime(Clock::GetNow());
    packet->SetSource(VirtualPort(streamType, sourcePort));
    packet->SetDestination(VirtualPort(streamType, destinationPort));
    EmulatedPacket *emulated = 0;
    if (GetOutputEmulation()->HasStarted()) {
        emulated = new (L"UDPTransport.cpp", 0x1de) EmulatedPacket(packet, innerPort, this);
        GetOutputEmulation()->Add(emulated);
    } else {
        packet->m_port = innerPort;
        if (Append(&m_outgoingLock, &m_pFirstOutgoing, &m_pLastOutgoing, packet)) {
            m_outgoingCount.Increase(1);
        }
    }
    if (m_bSendAtOnce) {
        SendWaitingPackets();
    }
    if (GetOutputEmulation()->HasStarted()) {
        emulated->ReleaseReference();
    }
    return true;
}

// UDPTransport::DeliverWaitingPackets -- gives every received packet to its stream. The name is invented.
void UDPTransport::DeliverWaitingPackets()
{
    if (GetInputEmulation()->HasStarted()) {
        EmulatedPacket *waiting;
        while (GetInputEmulation()->Look(&waiting)) {
            Packet *packet = waiting->GetPacket();
            packet->SetTime(Clock::GetNow());
            SendWaitingPackets();
            unsigned short port = waiting->GetPort();
            Deliver(port, packet->GetDestination(), packet);
            GetInputEmulation()->RemoveFirst();
        }
    } else {
        while (m_pFirstIncoming != 0) {
            Packet *packet = m_pFirstIncoming;
            packet->SetTime(Clock::GetNow());
            SendWaitingPackets();
            unsigned short port = packet->m_port;
            Deliver(port, packet->GetDestination(), packet);
            m_pFirstIncoming = m_pFirstIncoming->m_pNext;
            packet->m_pNext = 0;
            packet->ReleaseReference();
            m_incomingCount.Decrease(1);
        }
        if (m_pFirstIncoming == 0) {
            m_pLastIncoming = 0;
        }
    }
}

// UDPTransport::HandleCompletions -- takes what the sockets have received and lets them send more. The name is invented.
void UDPTransport::HandleCompletions()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    for (SocketMap::iterator i = m_sockets.begin(); i != m_sockets.end(); ++i) {
        QueuingSocket *socket = i->second;
        unsigned short port = i->first;
        if (socket->HasReceived()) {
            Packet *packet = socket->FinishReceiving();
            socket->Receive(m_maximumPacketSize);
            if (packet != 0) {
                if (GetInputEmulation()->HasStarted()) {
                    float number = GetRandomNumber(1.0f);
                    if (m_pInput->GetDropRate() <= number) {
                        EmulatedPacket *emulated = new (L"UDPTransport.cpp", 0x203) EmulatedPacket(packet, port, this);
                        GetInputEmulation()->Add(emulated);
                        emulated->ReleaseReference();
                    } else {
                        packet->ReleaseReference();
                    }
                } else {
                    packet->m_port = port;
                    if (Append(&m_incomingLock, &m_pFirstIncoming, &m_pLastIncoming, packet)) {
                        m_incomingCount.Increase(1);
                    }
                }
            }
            DeliverWaitingPackets();
        }
        if (socket->HasSent()) {
            socket->FinishSending();
            SendWaitingPackets();
        }
    }
}

} // namespace Quazal
