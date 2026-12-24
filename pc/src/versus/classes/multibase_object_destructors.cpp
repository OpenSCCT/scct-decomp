// multibase_object_destructors.cpp -- destructors of the object classes with a second or third base
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. The classes list only what their destructors reach.
#include "../build.h"
#include "../object/subsystem_includes.h"
#include "../core/containers.h"
#include "../core/exec.h"
#include "../core/output_device.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// Only its one table pointer matters here.
class FNetworkNotify {
public:
    virtual void VirtualSlot0() = 0;
};

class UTextBuffer : public UObject, public FOutputDevice {
public:
    virtual ~UTextBuffer();

    INT Pos;
    INT Top;
    FString Text;
};

class URenderDevice : public USubsystem, public FExec {
public:
    virtual ~URenderDevice();

    DWORD unk_2c;
    DWORD unk_30;
    FString unk_34;
};

class UEngine : public USubsystem, public FExec {
public:
    virtual ~UEngine();
};

class UAudioSubsystem : public USubsystem, public FExec {
public:
    virtual ~UAudioSubsystem();
};

class UMatchmakingSubsystem : public USubsystem, public FExec {
public:
    virtual ~UMatchmakingSubsystem();
};

class UPendingLevel : public UObject {
public:
    virtual ~UPendingLevel();
};

class UNetPendingLevel : public UPendingLevel, public FNetworkNotify {
public:
    virtual ~UNetPendingLevel();
};

class UNetDriver : public USubsystem {
public:
    virtual ~UNetDriver();
};

class UTcpNetDriver : public UNetDriver, public FExec {
public:
    virtual ~UTcpNetDriver();
};

class UNetConnection : public UObject {
public:
    virtual ~UNetConnection();
};

class UTcpipConnection : public UNetConnection, public FOutputDevice, public FExec {
public:
    virtual ~UTcpipConnection();
};

class UViewport : public UObject {
public:
    virtual ~UViewport();
};

class UWindowsViewport : public UViewport, public FOutputDevice, public FExec {
public:
    virtual ~UWindowsViewport();
};

// UTextBuffer::~UTextBuffer
UTextBuffer::~UTextBuffer()
{
    ConditionalDestroy();
}

// URenderDevice::~URenderDevice
URenderDevice::~URenderDevice()
{
    ConditionalDestroy();
}

// UEngine::~UEngine
UEngine::~UEngine()
{
    ConditionalDestroy();
}

// UNetPendingLevel::~UNetPendingLevel
UNetPendingLevel::~UNetPendingLevel()
{
    ConditionalDestroy();
}

// UMatchmakingSubsystem::~UMatchmakingSubsystem
UMatchmakingSubsystem::~UMatchmakingSubsystem()
{
    ConditionalDestroy();
}

// UTcpipConnection::~UTcpipConnection
UTcpipConnection::~UTcpipConnection()
{
    ConditionalDestroy();
}

// UTcpNetDriver::~UTcpNetDriver
UTcpNetDriver::~UTcpNetDriver()
{
    ConditionalDestroy();
}

// UAudioSubsystem::~UAudioSubsystem
UAudioSubsystem::~UAudioSubsystem()
{
    ConditionalDestroy();
}

// UWindowsViewport::~UWindowsViewport
UWindowsViewport::~UWindowsViewport()
{
    ConditionalDestroy();
}
