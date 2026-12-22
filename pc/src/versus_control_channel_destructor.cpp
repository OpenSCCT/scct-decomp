// versus_control_channel_destructor.cpp -- UControlChannel::~UControlChannel (0xe1d60)
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

enum { INDEX_NONE = -1 };
enum EObjectFlags { RF_Destroyed = 0x00800000, RF_DebugDestroy = 0x80000000 };

#define SLOT(n) virtual void VirtualSlot##n();

class UObject {
public:
    virtual ~UObject();
    SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8)
    virtual void Destroy();
    UBOOL ConditionalDestroy()
    {
        if (Index != INDEX_NONE && !(ObjectFlags & RF_Destroyed)) {
            ObjectFlags = (ObjectFlags & ~(RF_DebugDestroy | RF_Destroyed)) | RF_Destroyed;
            Destroy();
            return 1;
        }
        return 0;
    }

    INT   Index;
    BYTE  unk_08[0x14];
    DWORD ObjectFlags;
    BYTE  unk_20[0x8];
};
#undef SLOT

class UChannel : public UObject {
public:
    virtual ~UChannel();
    BYTE unk_28[0x30];
};

class FOutputDevice {
public:
    virtual void Serialize(const void *Data, INT MsgType);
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
