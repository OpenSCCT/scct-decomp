// transport_protocol.h -- turns messages into the packets that the transport layer sends
#ifndef CAMPAIGN_QUAZAL_TRANSPORT_PROTOCOL_H
#define CAMPAIGN_QUAZAL_TRANSPORT_PROTOCOL_H

#include "buffer.h"
#include "message.h"

namespace Quazal {

// ConnectionManager.cpp names the class. The members' names are invented.
class ConnectionManager {
public:
    bool Open(unsigned char port, unsigned char *openedPort);                           // 0x4d9d20
    bool Close();                                                                       // 0x4d9d60
    bool IsOpen() const { return m_port != 0; }                                         // 0x4a74a0

private:
    unsigned int unk_00[4];         // +0x00
    unsigned char m_port;           // +0x10
};

// TransportProtocol.cpp names the class. The members' names are invented.
class TransportProtocol {
public:
    Message *NewMessage();                                                              // 0x49cda0
    void DeleteMessage(Message *message);                                               // 0x49cdc0
    Buffer *MakePacket(Message *message);                                               // 0x49cde0
    void ReleasePacket(Buffer *packet);                                                 // 0x49ce50
    Message *OpenPacket(Buffer *packet);                                                // 0x49cf60

    ConnectionManager *GetConnectionManager() const { return m_pConnectionManager; }    // 0x4a74b0

private:
    unsigned int unk_00[7];         // +0x00
    ConnectionManager *m_pConnectionManager;    // +0x1c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TRANSPORT_PROTOCOL_H
