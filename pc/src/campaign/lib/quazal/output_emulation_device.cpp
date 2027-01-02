// output_emulation_device.cpp -- imitates a slow network for what is sent, from OutputEmulationDevice.cpp
#include "emulation_device.h"

namespace Quazal {

// FAKEMATCH: L"OutputEmulationDevice.cpp" once more; the original was built without the merging of equal texts
extern const wchar_t g_szOutputEmulationDevice2[];

// OutputEmulationDevice.cpp names the class. The names of its members are invented.
class OutputEmulationDevice : public EmulationDevice {
public:
    virtual ~OutputEmulationDevice();                                                   // slot 0: 0x49a500
    virtual void Start();                                                               // slot 1: 0x4c7ef0
    virtual PacketQueue *GetEntry();                                                    // slot 6
    virtual PacketQueue *GetExit();                                                     // slot 7: 0x4c7f70
};

// OutputEmulationDevice::Start -- puts the two other queues behind the first. The name is invented.
void OutputEmulationDevice::Start()
{
    if (!m_bStarted) {
        m_pDelayed = new (L"OutputEmulationDevice.cpp", 0x18) DelayedPacketQueue(this);
        ((ChainedPacketQueue *)m_pDelayed)->SetTarget(m_pQueue);
        m_pLimited = new (g_szOutputEmulationDevice2, 0x1a) LimitedPacketQueue(this);
        ((ChainedPacketQueue *)m_pLimited)->SetTarget(m_pDelayed);
        m_bStarted = true;
    }
}

// OutputEmulationDevice::GetExit -- the last of the queues. The name is invented.
PacketQueue *OutputEmulationDevice::GetExit()
{
    if (m_bStarted) {
        return m_pLimited;
    }
    return m_pQueue;
}

} // namespace Quazal
