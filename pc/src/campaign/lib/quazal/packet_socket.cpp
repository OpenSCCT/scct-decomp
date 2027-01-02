// packet_socket.cpp -- a socket that sends one packet and receives one packet in the background
#include "packet_socket.h"
#include "log.h"
#include "transport_counters.h"
#include "transport_statistics.h"

namespace Quazal {

// QueuingSocket::GetTransport -- the name is invented.
UDPTransport *QueuingSocket::GetTransport() const
{
    return m_pTransport;
}

// QueuingSocket::CreateCompletion -- the name is invented.
void QueuingSocket::CreateCompletion(IOCompletion **completion)
{
    *completion = m_pNotifier->CreateCompletion();
}

// QueuingSocket::DestroyCompletion -- deletes the buffer too. The name is invented.
void QueuingSocket::DestroyCompletion(IOCompletion *completion)
{
    if (completion != 0) {
        delete completion->GetBuffer();
        m_pNotifier->DestroyCompletion(completion);
    }
}

// QueuingSocket::Open -- gives the port that the socket has got. The name is invented.
bool QueuingSocket::Open(InetAddress *address, unsigned short *port)
{
    if (!IsSupported()) {
        return false;
    }
    SetBlocking(true);
    if (!BindAddress(address)) {
        return false;
    }
    *port = address->GetPort();
    return true;
}

// QueuingSocket::Send -- starts to send a packet, unless another one is on its way. The name is invented.
bool QueuingSocket::Send(PacketOut *packet)
{
    if (!m_bSending) {
        m_bSending = true;
        Buffer *data = new (L"QueuingSocket.cpp", 0x60) Buffer(0x400);
        packet->Write(data);
        m_pSending->SetBuffer(data);
        return SendTo(data->GetData(), data->GetSize(), (InetAddress *)&packet->GetAddress(), m_pSending) != 0;
    }
    return false;
}

// QueuingSocket::HasReceived -- the name is invented.
bool QueuingSocket::HasReceived() const
{
    return m_pReceiving->IsComplete();
}

// QueuingSocket::HasSent -- the name is invented.
bool QueuingSocket::HasSent() const
{
    return m_pSending->IsComplete();
}

// QueuingSocket::Receive -- starts to wait for a packet. The name is invented.
int QueuingSocket::Receive(unsigned int maximumSize)
{
    Buffer *data = new (L"QueuingSocket.cpp", 0x9c) Buffer(maximumSize);
    m_bReceiving = true;
    m_pReceiving->SetTransferred(0);
    m_pReceiving->SetBuffer(data);
    return ReceiveFrom(data->GetData(), data->GetCapacity(), &m_sender, m_pReceiving);
}

// QueuingSocket::FinishSending -- how many bytes have been sent. The name is invented.
unsigned int QueuingSocket::FinishSending()
{
    unsigned int size = 0;
    Buffer *data = m_pSending->GetBuffer();
    m_pSending->SetData(0, 0);
    m_pSending->SetBuffer(0);
    if (data != 0) {
        if (m_state != STATE_CLOSED) {
            GetResult(m_pSending);
            size = m_pSending->GetTransferred();
            TransportStatistics::GetCounters()->Increase(TransportCounters::BITS_SENT, size * 8 + HEADER_BITS);
            TransportStatistics::GetCounters()->Increase(TransportCounters::PACKETS_SENT, 1);
        }
        data->ReleaseReference();
    }
    m_pSending->SetIdle();
    m_bSending = false;
    return size;
}

// QueuingSocket::FinishReceiving -- the packet that has come, or 0. The name is invented.
PacketIn *QueuingSocket::FinishReceiving()
{
    PacketIn *packet = 0;
    Buffer *data = m_pReceiving->GetBuffer();
    m_pReceiving->SetData(0, 0);
    m_pReceiving->SetBuffer(0);
    if (data != 0) {
        if (m_state != STATE_CLOSED) {
            int error = GetResult(m_pReceiving);
            unsigned int size = m_pReceiving->GetTransferred();
            TransportStatistics::GetCounters()->Increase(TransportCounters::BITS_RECEIVED, size * 8 + HEADER_BITS);
            TransportStatistics::GetCounters()->Increase(TransportCounters::PACKETS_RECEIVED, 1);
            if (error == 0) {
                data->SetSize(size);
            }
            if ((m_state == STATE_CREATED || m_state == STATE_BOUND) && error == 0 && size > 0) {
                packet = new (L"QueuingSocket.cpp", 0xbe) PacketIn;
                packet->SetAddress(m_sender);
                if (!packet->Read(data)) {
                    if (m_pTransport->HandleForeignData(data, &m_sender)) {
                        wchar_t address[128];
                        m_pReceiving->GetAddress()->GetText(address, 128);
                        Log::Printf(3, L"Received Invalid Packet of size %d from %s:%d,  Rejecting !", packet->GetSize(),
                            address, m_pReceiving->GetAddress()->GetPort());
                    }
                    packet->ReleaseReference();
                    packet = 0;
                }
            }
        }
        data->ReleaseReference();
    }
    m_pReceiving->SetIdle();
    m_bReceiving = false;
    return packet;
}

} // namespace Quazal
