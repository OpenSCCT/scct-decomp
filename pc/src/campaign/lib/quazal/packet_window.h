// packet_window.h -- the packets of a connection whose order or arrival matters
#ifndef CAMPAIGN_QUAZAL_PACKET_WINDOW_H
#define CAMPAIGN_QUAZAL_PACKET_WINDOW_H

#include <functional>
#include <map>

#include "mem_allocator.h"
#include "packet.h"
#include "water_mark.h"

namespace Quazal {

// The packets that have come too early. The names of the class and of its members are invented.
class IncomingWindow : public RootObject {
public:
    typedef std::map<SequenceNumber, PacketIn *, std::less<SequenceNumber>,
        MemAllocator<std::pair<const SequenceNumber, PacketIn *> > > PacketMap;

    IncomingWindow();                                                                       // 0x4ed610
    ~IncomingWindow();                                                                      // 0x4ed550

    void Trace() const;                                                                     // 0x4ec8e0
    PacketIn *GetNext();                                                                    // 0x4eca10
    void Clear();                                                                           // 0x4ed0d0
    void Remove(PacketIn *packet);                                                          // 0x4ed3e0
    void Add(PacketIn *packet);                                                             // 0x4ed590

private:
    PacketMap m_packets;            // +0x00
    SequenceNumber m_nextId;        // +0x0c: of the packet that the connection waits for

    static WaterMark s_waterMark;                                                           // 0x1131b320
};

// The packets that have been sent or will be sent. The names of the class and of its members are invented.
class OutgoingWindow : public RootObject {
public:
    typedef std::map<SequenceNumber, PacketOut *, std::less<SequenceNumber>,
        MemAllocator<std::pair<const SequenceNumber, PacketOut *> > > PacketMap;
    typedef PacketMap::iterator Iterator;

    OutgoingWindow(unsigned int size);                                                      // 0x4eef80
    ~OutgoingWindow();                                                                      // 0x4eeef0

    PacketOut *GetPacket(Iterator position);                                                // 0x4edcd0
    bool CanSend();                                                                         // 0x4edda0
    bool IsEmpty();                                                                         // 0x4ede40
    Iterator LockFirst();                                                                   // 0x4edea0
    void Unlock();                                                                          // 0x4edef0
    bool HasData();                                                                         // 0x4edf30
    unsigned int GetDataCount();                                                            // 0x4edf90
    void Trace() const;                                                                     // 0x4edff0
    PacketOut *GetNextToSend();                                                             // 0x4ee0d0
    PacketOut *Find(SequenceNumber id);                                                     // 0x4ee190
    void Clear();                                                                           // 0x4ee8c0
    void Acknowledge(SequenceNumber id);                                                    // 0x4ee9b0
    void Add(PacketOut *packet);                                                            // 0x4eedb0

private:
    PacketMap m_packets;            // +0x00
    unsigned short m_size;          // +0x0c: packets that may be on their way at once
    SequenceNumber m_nextId;        // +0x0e: for a new packet
    SequenceNumber m_sendId;        // +0x10: of the packet that is sent next
    SequenceNumber m_firstId;       // +0x12: of the oldest packet without an acknowledgement
    unsigned int m_dataCount;       // +0x14: packets with data

    static WaterMark s_waterMark;                                                           // 0x1131b344
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PACKET_WINDOW_H
