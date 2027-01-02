// render_device_base.cpp -- the constructor and the destructor of URenderDevice
#include "../core/system_views.h"
#include "../core/containers.h"

// VIEW: part of URenderDevice, to be joined with render/render_device.h
class URenderDevice : public USubsystem {
public:
    URenderDevice();
    virtual ~URenderDevice();

    BYTE unk_2c[0x8];
    FString Description;        // 0x34
};

// URenderDevice::URenderDevice
URenderDevice::URenderDevice() {}

// URenderDevice::~URenderDevice
URenderDevice::~URenderDevice()
{
    ConditionalDestroy();
}
