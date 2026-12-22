// versus_d3d_device_constructor.cpp -- UD3DRenderDevice::UD3DRenderDevice
//
// The constructor marks the device's cached states as unknown. Classes and members follow
// versus_d3d_device_destructor.cpp; an unk_ member is known by its offset only.
#include "versus_member_array_types.h"

extern "C" void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memset)

// The interface at 0x28 of every subsystem.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
};

class USubsystem : public UObject, public FExec {
public:
    virtual ~USubsystem();
};

class URenderDevice : public USubsystem {
public:
    virtual ~URenderDevice();                   // 0x605d0

    DWORD unk_2c;
    DWORD unk_30;
    FString Description;
};

struct D3DDISPLAYMODE {
    DWORD Width, Height;
    DWORD RefreshRate;
    INT Format;
};

struct D3DADAPTER_IDENTIFIER8 {
    char Driver[512];
    char Description[512];
    BYTE unk_400[0x42c - 0x400];
};

class UD3DRenderDevice;

class FD3DRenderInterface {
public:
    FD3DRenderInterface(UD3DRenderDevice *InDevice);
    ~FD3DRenderInterface();

    BYTE unk_00000[0x2b470];
};

class UD3DRenderDevice : public URenderDevice {
public:
    UD3DRenderDevice();
    virtual ~UD3DRenderDevice();
    static void InternalConstructor(void *X);

    BYTE unk_00040[0x4644 - 0x40];
    TArray<D3DDISPLAYMODE> DisplayModes;
    BYTE unk_04650[0x466c - 0x4650];
    TArray<D3DADAPTER_IDENTIFIER8> Adapters;
    BYTE unk_04678[0x46dc - 0x4678];
    FD3DRenderInterface RenderInterface;
    TArray<BYTE> OverflowBuffer;
    BYTE unk_2fb58[0x30d40 - 0x2fb58];
    INT unk_30d40[54];
    BYTE unk_30e18[0x30e44 - 0x30e18];
    INT unk_30e44[6];
    BYTE unk_30e5c[0x30e8c - 0x30e5c];
    INT unk_30e8c;
    INT unk_30e90;
    BYTE unk_30e94[0x30ea8 - 0x30e94];
    INT unk_30ea8;
    BYTE unk_30eac[0x30f2c - 0x30eac];
    INT unk_30f2c[10];
    INT unk_30f54[3];
    INT unk_30f60[2];
    INT unk_30f68[22];
};

// UD3DRenderDevice::UD3DRenderDevice
UD3DRenderDevice::UD3DRenderDevice() : RenderInterface(this)
{
    memset(unk_30d40, 0xff, sizeof(unk_30d40));
    unk_30ea8 = 0;
    unk_30f2c[0] = -1;
    unk_30f2c[1] = -1;
    unk_30f2c[2] = -1;
    unk_30f2c[3] = -1;
    unk_30f2c[4] = -1;
    unk_30f2c[5] = -1;
    unk_30f2c[6] = -1;
    unk_30f2c[7] = -1;
    unk_30f2c[8] = -1;
    unk_30f2c[9] = -1;
    unk_30f60[0] = -1;
    unk_30f60[1] = -1;
    unk_30f54[0] = -1;
    unk_30f54[1] = -1;
    unk_30f54[2] = -1;
    unk_30f68[0] = -1;
    unk_30f68[1] = -1;
    unk_30f68[2] = -1;
    unk_30f68[3] = -1;
    unk_30f68[4] = -1;
    unk_30f68[5] = -1;
    unk_30f68[6] = -1;
    unk_30f68[7] = -1;
    unk_30f68[8] = -1;
    unk_30f68[9] = -1;
    unk_30f68[10] = -1;
    unk_30f68[11] = -1;
    unk_30f68[12] = -1;
    unk_30f68[13] = -1;
    unk_30f68[14] = -1;
    unk_30f68[15] = -1;
    unk_30f68[16] = -1;
    unk_30f68[17] = -1;
    unk_30f68[18] = -1;
    unk_30f68[19] = -1;
    unk_30f68[20] = -1;
    unk_30f68[21] = -1;
    unk_30e44[0] = -1;
    unk_30e44[1] = -1;
    unk_30e44[2] = -1;
    unk_30e44[3] = -1;
    unk_30e44[4] = -1;
    unk_30e8c = 0;
    unk_30e90 = 0;
    unk_30e44[5] = -1;
}

enum EInternal { EC_Internal };
inline void *operator new(unsigned int Size, EInternal *Mem) { return Mem; }
inline void operator delete(void *Object, EInternal *Mem) {}

// UD3DRenderDevice::InternalConstructor
void UD3DRenderDevice::InternalConstructor(void *X)
{
    new((EInternal *)X) UD3DRenderDevice;
}

void KeepInterface(FD3DRenderInterface *Interface, INT *First, INT *Second, INT *Third);

// FAKEMATCH: the original is FD3DRenderInterface::FD3DRenderInterface (0x608c0). This body only
// makes the link pass the object in esi and the device on the stack, as retail does.
__declspec(noinline) FD3DRenderInterface::FD3DRenderInterface(UD3DRenderDevice *InDevice)
{
    INT *Words = (INT *)unk_00000;
    for (INT i = 0; i < 0x80; i++)
        KeepInterface(this, Words + i, Words + i * 3, Words + i * 5);
    KeepInterface(this, Words + 1, Words + 2, Words + 3);
    *(UD3DRenderDevice **)unk_00000 = InDevice;
}

// Scaffolding for the link, not part of the unit: the class registry takes the address of
// InternalConstructor.
void Escape(void *);
void Driver_DeviceConstructor()
{
    Escape((void *)&UD3DRenderDevice::InternalConstructor);
}
