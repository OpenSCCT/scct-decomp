// input_emulation_start.cpp -- puts the queues for received packets together, from InputEmulationDevice.cpp
#include "emulation_device.h"

namespace Quazal {

// FAKEMATCH: L"InputEmulationDevice.cpp" twice more; the original was built without the merging of equal texts
extern const wchar_t g_szInputEmulationDevice2[];
extern const wchar_t g_szInputEmulationDevice3[];

// VIEW: what the device asks of its queues, to be joined with emulation_device.h. The names are invented.
class ReceivingPacketQueue : public PacketQueue {
public:
    void SetTarget(PacketQueue *target);                                                // 0x4e3df0

private:
    unsigned int unk_34;            // +0x34
};

// VIEW: to be joined with DelayedPacketQueue in emulation_device.h
class DelayedReceivingQueue : public ReceivingPacketQueue {
public:
    DelayedReceivingQueue(EmulationDevice *device);                                     // 0x4e3f30
};

// A queue that drops packets when too many wait. The name is invented.
class DroppingReceivingQueue : public ReceivingPacketQueue {
public:
    DroppingReceivingQueue(EmulationDevice *device);                                    // 0x4e5100
};

// VIEW: to be joined with LimitedPacketQueue in emulation_device.h
class LimitedReceivingQueue : public ReceivingPacketQueue {
public:
    LimitedReceivingQueue(EmulationDevice *device);                                     // 0x4e2950
};

// VIEW: the class of input_emulation_queue.cpp. The names are invented.
class InputEmulationDevice : public EmulationDevice {
public:
    virtual ~InputEmulationDevice();
    virtual void Start();                                                               // slot 1: 0x4c8680

private:
    unsigned int m_limit;           // +0x24
    float m_dropRate;               // +0x28
    ReceivingPacketQueue *m_pDropping;      // +0x2c
    unsigned int m_used;            // +0x30
};

// InputEmulationDevice::Start -- puts three more queues in front of the last one. The name is invented.
void InputEmulationDevice::Start()
{
    if (!m_bStarted) {
        m_pDelayed = new (L"InputEmulationDevice.cpp", 0x54) DelayedReceivingQueue(this);
        ((ReceivingPacketQueue *)m_pDelayed)->SetTarget(m_pQueue);
        m_pDropping = new (g_szInputEmulationDevice2, 0x56) DroppingReceivingQueue(this);
        m_pDropping->SetTarget(m_pDelayed);
        m_pLimited = new (g_szInputEmulationDevice3, 0x58) LimitedReceivingQueue(this);
        ((ReceivingPacketQueue *)m_pLimited)->SetTarget(m_pDropping);
        m_bStarted = true;
    }
}

} // namespace Quazal
