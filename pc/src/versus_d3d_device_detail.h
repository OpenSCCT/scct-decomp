// versus_d3d_device_detail.h -- the parts of the Direct3D render device that report the video
// card, drop cached resources and set the gamma ramp
#ifndef VERSUS_D3D_DEVICE_DETAIL_H
#define VERSUS_D3D_DEVICE_DETAIL_H

#include "versus_build.h"
#include "versus_d3d8_interfaces.h"
#include "versus_malloc.h"
#include "versus_arrays.h"

struct _D3DGAMMARAMP {
    WORD red[256];
    WORD green[256];
    WORD blue[256];
};

const DWORD D3DSGR_CALIBRATE = 1;
const DWORD D3DCAPS2_FULLSCREENGAMMA = 0x20000;

// The colour controls of the client that owns the viewport.
class UClient {
public:
    BYTE unk_00[0x70];
    FLOAT Brightness;
    FLOAT Contrast;
    FLOAT Gamma;
};

// An array that can drop its items and keep its memory.
template<class T> class TReusedArray : public TArray<T> {
public:
    void Reset()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        ArrayNum = 0;
    }
};

struct FViewportResources {
    BYTE unk_00[0x8];
    INT unk_08;
    INT unk_0c;
    BYTE unk_10[0x94 - 0x10];
    TReusedArray<DWORD> unk_94;
};

struct FViewportOwner {
    BYTE unk_00[0x7c];
    FViewportResources *unk_7c;
};

class UViewport {
public:
    UClient *GetOuterUClient() const
    {
        return Outer;
    }

    BYTE unk_00[0x18];
    UClient *Outer;
    BYTE unk_1c[0x68 - 0x1c];
    FViewportOwner *unk_68;
};

class FD3DResource {
public:
    virtual ~FD3DResource();
};

// A vertex shader of the device. The names are those of the recorded destructor.
struct UnnamedRecord_6a790 {
    ~UnnamedRecord_6a790();
};

// A pixel shader of the device; its destructor only takes it off the device's list.
class UnnamedNode_6ab90 {
public:
    ~UnnamedNode_6ab90()
    {
        Unlink();
    }

    void Unlink();
};

class FD3DDynamicStream;

class UD3DRenderDevice {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void SetShadowDetail(UViewport *Viewport, INT Detail);
    virtual void Slot25();
    virtual INT GetDefaultDetail(UViewport *Viewport);
    virtual INT GetDefaultTextureDetail(UViewport *Viewport);
    virtual void Slot28();
    virtual void Exit(UViewport *Viewport);
    virtual void Flush(UViewport *Viewport);
    virtual void FlushResource(unsigned __int64 CacheId);
    virtual void Slot32();
    virtual void UpdateGamma(UViewport *Viewport);

    DWORD __stdcall GetVideoMemory();

    BYTE unk_04[0x50 - 0x4];
    UBOOL PrecacheOnFlip;
    BYTE unk_54[0xb0 - 0x54];
    FD3DResource *ResourceList;
    FD3DResource *ResourceHash[4096];
    UnnamedRecord_6a790 *VertexShaders;
    UnnamedNode_6ab90 *PixelShaders;
    FD3DDynamicStream *DynamicStreams[3];
    UBOOL UsePrecaching;
    BYTE unk_40cc[0x4148 - 0x40cc];
    DWORD Caps2;
    BYTE unk_414c[0x4618 - 0x414c];
    DWORD VendorId;
    DWORD DeviceId;
    BYTE unk_4620[0x46a4 - 0x4620];
    IDirect3DDevice8 *Direct3DDevice8;
    BYTE unk_46a8[0x30eac - 0x46a8];
    DWORD unk_30eac[32];
};

#endif
