// emulation_device.cpp -- delays and drops packets to imitate a slow network, from EmulationDevice.cpp
#include "emulation_device.h"

#include "clock.h"

namespace Quazal {

// FAKEMATCH: L"EmulationDevice.cpp" once more; the original was built without the merging of equal texts
extern const wchar_t g_szEmulationDevice2[];

// EmulationDevice::EmulationDevice -- delays nothing yet. The name follows from the class.
EmulationDevice::EmulationDevice()
{
    m_latency = 0;
    m_jitter = 0;
    m_lossRate = 0;
    m_bandwidth = 0xffffffff;
    m_bStarted = false;
    m_pLimited = 0;
    m_pDelayed = 0;
    m_pMeter = new (L"EmulationDevice.cpp", 0x20) BandwidthMeter(this);
    m_pQueue = new (g_szEmulationDevice2, 0x21) PacketQueue;
}

// EmulationDevice::Take -- the first packet, which leaves the device. The name is invented.
bool EmulationDevice::Take(EmulatedPacket **packet)
{
    PacketQueue *queue = GetExit();
    *packet = queue->GetFirst(0);
    if (*packet != 0) {
        queue->RemoveFirst();
        return true;
    }
    return false;
}

// EmulationDevice::Look -- the first packet, which stays. The name is invented.
bool EmulationDevice::Look(EmulatedPacket **packet)
{
    *packet = GetExit()->GetFirst(0);
    return *packet != 0 ? true : false;
}

// EmulationDevice::RemoveFirst -- drops the first packet. The name is invented.
void EmulationDevice::RemoveFirst()
{
    GetExit()->RemoveFirst();
}

// EmulationDevice::GetWaitingCount -- how many packets wait in the last queue. The name is invented.
unsigned int EmulationDevice::GetWaitingCount() const
{
    return m_pQueue->GetSize();
}

// EmulationDevice::Add -- takes a packet with the current time. The name is invented.
void EmulationDevice::Add(EmulatedPacket *packet)
{
    PacketQueue *queue = GetEntry();
    queue->Add(packet, Clock::GetNow());
}

// EmulationDevice::~EmulationDevice -- deletes the queues. The name follows from the class.
EmulationDevice::~EmulationDevice()
{
    if (m_bStarted) {
        delete m_pLimited;
        delete m_pDelayed;
    }
    delete m_pMeter;
    delete m_pQueue;
}

} // namespace Quazal
