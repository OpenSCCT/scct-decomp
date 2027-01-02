// emulation_device.h -- delays and drops packets to imitate a slow network, from EmulationDevice.cpp
#ifndef CAMPAIGN_QUAZAL_EMULATION_DEVICE_H
#define CAMPAIGN_QUAZAL_EMULATION_DEVICE_H

#include "net_time.h"
#include "root_object.h"

namespace Quazal {

class EmulationDevice;
class EmulatedPacket;

// Packets in the order in which they leave. The names are invented.
class PacketQueue : public RootObject {
public:
    PacketQueue();                                                                      // 0x4e3b00
    virtual ~PacketQueue();                                                             // slot 0
    virtual void Add(EmulatedPacket *packet, Time time);                                        // slot 1
    virtual EmulatedPacket *GetFirst(int unread);                                               // slot 2
    virtual void RemoveFirst();                                                         // slot 3

    unsigned int GetSize() const;                                                       // 0x4e31b0

private:
    unsigned int unk_04[12];
};

// A queue that hands its packets to another one. The names are invented.
class ChainedPacketQueue : public PacketQueue {
public:
    void SetTarget(PacketQueue *target);                                                // 0x4e3e90

private:
    PacketQueue *m_pTarget;         // +0x34
};

// A queue that holds packets back. OutputEmulationDevice.cpp makes it. The names are invented.
class DelayedPacketQueue : public ChainedPacketQueue {
public:
    DelayedPacketQueue(EmulationDevice *device);                                        // 0x4e3f30
};

// A queue that limits how much is sent. The names are invented.
class LimitedPacketQueue : public ChainedPacketQueue {
public:
    LimitedPacketQueue(EmulationDevice *device);                                        // 0x4e2950
};

// How much has been sent lately. The names are invented.
class BandwidthMeter : public RootObject {
public:
    BandwidthMeter(EmulationDevice *device);                                            // 0x4e4080
    ~BandwidthMeter() {}

private:
    unsigned int unk_00[4];
};

// EmulationDevice.cpp names the class. The names of its members are invented.
class EmulationDevice : public RootObject {
public:
    EmulationDevice();                                                                  // 0x4c7f90
    virtual ~EmulationDevice();                                                         // slot 0: 0x4c8220
    virtual void Start();                                                               // slot 1: 0x4c8010
    virtual void Add(EmulatedPacket *packet);                                                   // slot 2: 0x4c8170
    virtual bool Take(EmulatedPacket **packet);                                                 // slot 3: 0x4c80e0
    virtual bool Look(EmulatedPacket **packet);                                                 // slot 4: 0x4c8110
    virtual void RemoveFirst();                                                         // slot 5: 0x4c8130
    virtual PacketQueue *GetEntry();                                                    // slot 6: 0x4c80d0
    virtual PacketQueue *GetExit();                                                     // slot 7: 0x4c80c0

    unsigned int GetWaitingCount() const;                                               // 0x4c8140
    bool HasStarted() const { return m_bStarted; }

protected:
    unsigned short m_latency;       // +0x04: guess
    unsigned short m_jitter;        // +0x06: guess
    unsigned short m_lossRate;      // +0x08: guess
    unsigned int m_bandwidth;       // +0x0c: guess
    BandwidthMeter *m_pMeter;       // +0x10
    PacketQueue *m_pLimited;        // +0x14
    PacketQueue *m_pDelayed;        // +0x18
    PacketQueue *m_pQueue;          // +0x1c
    bool m_bStarted;                // +0x20
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_EMULATION_DEVICE_H
