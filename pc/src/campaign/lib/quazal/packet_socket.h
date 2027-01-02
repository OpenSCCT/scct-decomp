// packet_socket.h -- a socket that sends one packet and receives one packet in the background
#ifndef CAMPAIGN_QUAZAL_PACKET_SOCKET_H
#define CAMPAIGN_QUAZAL_PACKET_SOCKET_H

#include "io_completion_notifier.h"
#include "packet.h"
#include "udp_socket.h"

namespace Quazal {

// VIEW: part of UDPTransport, to be joined with its header
// UDPTransport.cpp names the class. The name of its member is invented.
class UDPTransport : public RootObject {
public:
    bool HandleForeignData(Buffer *data, InetAddress *sender);                              // 0x4ca1e0
};

// QueuingSocket.cpp names the class. The names of its members are invented.
class QueuingSocket : public UDPSocket {
public:
    UDPTransport *GetTransport() const;                                                     // 0x4e5270
    void CreateCompletion(IOCompletion **completion);                                       // 0x4e5280
    void DestroyCompletion(IOCompletion *completion);                                       // 0x4e52a0
    bool Open(InetAddress *address, unsigned short *port);                                  // 0x4e52d0
    bool Send(PacketOut *packet);                                                           // 0x4e5320
    bool HasReceived() const;                                                               // 0x4e53b0
    bool HasSent() const;                                                                   // 0x4e53d0
    int Receive(unsigned int maximumSize);                                                  // 0x4e53f0
    unsigned int FinishSending();                                                           // 0x4e5570
    PacketIn *FinishReceiving();                                                            // 0x4e5640

private:
    IOCompletion *m_pReceiving;     // +0x94
    IOCompletion *m_pSending;       // +0x98
    IOCompletionNotifier *m_pNotifier;      // +0x9c
    bool m_bSending;                // +0xa0
    bool m_bReceiving;              // +0xa1
    InetAddress m_sender;           // +0xa4
    unsigned int unk_124;           // +0x124
    UDPTransport *m_pTransport;     // +0x128
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PACKET_SOCKET_H
