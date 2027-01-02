// udp_socket.h -- a socket of Windows for datagrams
#ifndef CAMPAIGN_QUAZAL_UDP_SOCKET_H
#define CAMPAIGN_QUAZAL_UDP_SOCKET_H

#include "io_completion.h"

namespace Quazal {

// A text of the library names an UDP socket. The names of the members are invented.
class UDPSocket : public RootObject {
public:
    enum State {
        STATE_CREATED = 0,
        STATE_BOUND = 1,
        STATE_CLOSING = 2,
        STATE_CLOSED = 3
    };

    UDPSocket(unsigned int arg);                                                            // 0x4e62b0
    ~UDPSocket();                                                                           // 0x4e6450

    void SetClosing();                                                                      // 0x4e6300
    void Close();                                                                           // 0x4e6310
    bool SetBlocking(bool bNonBlocking);                                                    // 0x4e6340
    bool IsSupported() const;                                                               // 0x4e6370
    bool SetReuseAddress(unsigned int enable);                                              // 0x4e6380
    bool SetDebug(unsigned int enable);                                                     // 0x4e63b0
    bool SetBroadcast(bool bEnable);                                                        // 0x4e63f0
    bool Create();                                                                          // 0x4e6480
    bool Bind(InetAddress *address);                                                        // 0x4e6510
    bool BindAddress(InetAddress *address);                                                 // 0x4e6570
    int SendTo(unsigned char *data, unsigned int size, InetAddress *address, IOCompletion *completion);      // 0x4e6580
    int ReceiveFrom(unsigned char *data, unsigned int size, InetAddress *address, IOCompletion *completion); // 0x4e6620
    int GetResult(IOCompletion *completion);                                                // 0x4e66f0

protected:
    enum { ADDRESS_SIZE = 16 };

    int m_state;                    // +0x00
    unsigned int unk_04;            // +0x04
    InetAddress m_address;          // +0x08
    int m_addressSize;              // +0x88
    SOCKET m_socket;                // +0x8c
    unsigned int unk_90;            // +0x90
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_UDP_SOCKET_H
