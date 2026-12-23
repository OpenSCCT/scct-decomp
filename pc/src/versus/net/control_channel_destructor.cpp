// control_channel_destructor.cpp -- UControlChannel::~UControlChannel (0xe1d60)
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_operators.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../object/object_destroy.h"


enum { INDEX_NONE = -1 };

#define SLOT(n) virtual void VirtualSlot##n();

#undef SLOT

class UChannel : public UObject {
public:
    virtual ~UChannel();
    BYTE unk_28[0x30];
};

class UControlChannel : public UChannel, public FOutputDevice {
public:
    virtual ~UControlChannel();
    virtual void Destroy();
};

// UControlChannel::~UControlChannel
UControlChannel::~UControlChannel()
{
    ConditionalDestroy();
}
