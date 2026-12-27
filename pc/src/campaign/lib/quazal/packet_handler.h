// packet_handler.h -- what takes the packets of the transport layer
#ifndef CAMPAIGN_QUAZAL_PACKET_HANDLER_H
#define CAMPAIGN_QUAZAL_PACKET_HANDLER_H

#include "end_point.h"
#include "root_object.h"

namespace Quazal {

// The base of the object duplication protocol and of the broker of the protocols. The names are invented.
class PacketHandler : public RootObject {
public:
    PacketHandler();                                                                    // 0x4d6b60
    virtual ~PacketHandler();                                                           // slot 0: 0x4d6b70
    virtual void Receive(EndPoint *endPoint, Buffer *packet);                           // slot 1: 0x4d6b80
    virtual void OnFault(EndPoint *endPoint, int reason);                               // slot 2: 0x4d6b90
    virtual void OnConnected(EndPoint *endPoint);                                       // slot 3: 0x4d6ba0
    virtual void OnDisconnected(EndPoint *endPoint);                                    // slot 4: 0x4d6bb0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PACKET_HANDLER_H
