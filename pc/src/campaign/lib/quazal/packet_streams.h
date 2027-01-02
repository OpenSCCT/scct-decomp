// packet_streams.h -- what the transport layer does to the packets of each kind of stream
#ifndef CAMPAIGN_QUAZAL_PACKET_STREAMS_H
#define CAMPAIGN_QUAZAL_PACKET_STREAMS_H

#include "buffer.h"

namespace Quazal {

// Changes the payload of every packet of a stream: compresses or encrypts it. The names are invented.
class PacketFilter : public RootObject {
public:
    void Apply(const Buffer *payload, Buffer *changed);                                     // 0x4cda10
    bool Undo(Buffer *payload);                                                             // 0x4cdc10
};

// VIEW: part of RootTransport, to be joined with root_transport.h
// RootTransport.cpp names the class. The names of its members are invented.
class RootTransport : public RootObject {
public:
    unsigned char GetChecksumSeed(unsigned int streamType) const;                           // 0x49b2d0
    PacketFilter *GetFilter(unsigned int streamType) const;                                 // 0x49b2f0
};

// GetRootTransport -- the transport layer of the current context. The name is invented.
RootTransport *GetRootTransport();                                                          // 0x61a00

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PACKET_STREAMS_H
