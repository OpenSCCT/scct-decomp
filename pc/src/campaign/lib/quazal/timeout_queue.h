// timeout_queue.h -- the packets that wait for an acknowledgement, the next one to send again first
#ifndef CAMPAIGN_QUAZAL_TIMEOUT_QUEUE_H
#define CAMPAIGN_QUAZAL_TIMEOUT_QUEUE_H

#include "list.h"
#include "water_mark.h"

namespace Quazal {

class PacketOut;

// The water mark's text names the class. The names of its members are invented.
class TimeoutQueue : public RootObject {
public:
    TimeoutQueue();                                                                         // 0x4e71d0
    ~TimeoutQueue();                                                                        // 0x4e6f30

    void Remove(PacketOut *packet);                                                         // 0x4e6fb0
    void CheckTimeouts();                                                                   // 0x4e70e0
    void Add(PacketOut *packet);                                                            // 0x4e7310

private:
    List<PacketOut *> m_packets;    // +0x00
    WaterMark m_waterMark;          // +0x10
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TIMEOUT_QUEUE_H
