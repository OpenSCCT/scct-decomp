// input_emulation_queue.cpp -- imitates a slow network for what is received, with a limit for all waiting packets
#include "emulation_device.h"

namespace Quazal {

// VIEW: the class whose destructor is in input_emulation_device.cpp. The names are invented.
class InputEmulationDevice : public EmulationDevice {
public:
    enum { DEFAULT_LIMIT = 10000000 };

    InputEmulationDevice();                                                             // 0x4c8590
    virtual ~InputEmulationDevice();                                                    // slot 0: 0x4c85c0

    bool Reserve(unsigned int size);                                                    // 0x4c85f0
    void Free(unsigned int size);                                                       // 0x4c8620
    bool SetDropRate(float rate);                                                       // 0x4c8630

private:
    unsigned int m_limit;           // +0x24: bytes
    float m_dropRate;               // +0x28
    PacketQueue *m_pDropping;       // +0x2c
    unsigned int m_used;            // +0x30: bytes
};

// InputEmulationDevice::InputEmulationDevice -- drops nothing. The name follows from the class.
InputEmulationDevice::InputEmulationDevice()
{
    m_dropRate = 0;
    m_used = 0;
    m_pDropping = 0;
    m_limit = DEFAULT_LIMIT;
}

// InputEmulationDevice::Reserve -- whether a packet of this size still has room. The name is invented.
bool InputEmulationDevice::Reserve(unsigned int size)
{
    m_used += size;
    if (m_used > m_limit) {
        m_used -= size;
        return false;
    }
    return true;
}

// InputEmulationDevice::Free -- a packet of this size has left. The name is invented.
void InputEmulationDevice::Free(unsigned int size)
{
    m_used -= size;
}

// InputEmulationDevice::SetDropRate -- how many packets get lost. It tests the old value. The name is invented.
bool InputEmulationDevice::SetDropRate(float rate)
{
    if (m_dropRate < 0.0f || m_dropRate > 1.0f) {
        return false;
    }
    m_dropRate = rate;
    return true;
}

} // namespace Quazal
