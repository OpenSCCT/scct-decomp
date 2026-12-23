// device_destructor.cpp -- the destructor of the Direct3D render device
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/owning_arrays.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

// Compiled on its own in retail, 0xf250: an array of bytes does not take part in the link's code
// generation.
extern template TArray<BYTE>::~TArray();

class FString : public TArray<TCHAR> {
public:
    ~FString();
};

// The second base of the render device: one vtable pointer and no destructor. Not identified.
class FObjectBase_c0d18c {
public:
    virtual void VirtualSlot0() = 0;
};

// The parent of the render device; its destructor is at 0x605d0. The name is that of the recorded
// unit.
class UObject_c0d198 : public UObject, public FObjectBase_c0d18c {
public:
    virtual ~UObject_c0d198();

    DWORD unk_2c;
    DWORD unk_30;
    FString Description;                // 0x34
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

class FD3DMaterialState;

// The states that the interface made. They go with the array.
class FD3DMaterialStateArray : public TArray<FD3DMaterialState *> {
public:
    ~FD3DMaterialStateArray()
    {
        FreeStates();
    }
    void FreeStates() throw()
    {
        for (INT i = 0; i < ArrayNum; i++) {
            GMalloc->Free(((FD3DMaterialState **)Data)[i]);
        }
    }
};

class FD3DRenderInterface {
public:
    BYTE unk_00000[0x2b348];
    FD3DMaterialStateArray MaterialStates;      // 0x2b348
    BYTE unk_2b354[4];
    TArray<BYTE> HitStack;                      // 0x2b358
    BYTE unk_2b364[0x2b470 - 0x2b364];
};

class UD3DRenderDevice : public UObject_c0d198 {
public:
    virtual ~UD3DRenderDevice();
    virtual void VirtualSlot0();

    BYTE unk_00040[0x4644 - 0x40];
    TArray<D3DDISPLAYMODE> DisplayModes;        // 0x04644
    BYTE unk_04650[0x466c - 0x4650];
    TArray<D3DADAPTER_IDENTIFIER8> Adapters;    // 0x0466c
    BYTE unk_04678[0x46dc - 0x4678];
    FD3DRenderInterface RenderInterface;        // 0x046dc
    TArray<BYTE> OverflowBuffer;                // 0x2fb4c
};

// UD3DRenderDevice::~UD3DRenderDevice
UD3DRenderDevice::~UD3DRenderDevice()
{
    ConditionalDestroy();
}

typedef char RenderDevice_size[sizeof(UD3DRenderDevice) == 0x2fb58 ? 1 : -1];
