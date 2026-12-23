// versus_d3d_device_detail.cpp -- detail settings the Direct3D device picks for the video card
#include "versus_d3d_device_detail.h"
#include "versus_d3d_shadow_globals.h"

extern "C" void *__cdecl memset(void *, int, unsigned int);
#pragma intrinsic(memset)

struct DDSCAPS2 {
    DWORD dwCaps;
    DWORD dwCaps2;
    DWORD dwCaps3;
    DWORD dwCaps4;
};

const DWORD DDSCAPS_TEXTURE = 0x00001000;
const DWORD DDSCAPS_VIDEOMEMORY = 0x00004000;
const DWORD DDSCAPS_LOCALVIDMEM = 0x10000000;

struct IDirectDraw7 : public IUnknown {
    virtual HRESULT __stdcall Slot03() = 0;
    virtual HRESULT __stdcall Slot04() = 0;
    virtual HRESULT __stdcall Slot05() = 0;
    virtual HRESULT __stdcall Slot06() = 0;
    virtual HRESULT __stdcall Slot07() = 0;
    virtual HRESULT __stdcall Slot08() = 0;
    virtual HRESULT __stdcall Slot09() = 0;
    virtual HRESULT __stdcall Slot10() = 0;
    virtual HRESULT __stdcall Slot11() = 0;
    virtual HRESULT __stdcall Slot12() = 0;
    virtual HRESULT __stdcall Slot13() = 0;
    virtual HRESULT __stdcall Slot14() = 0;
    virtual HRESULT __stdcall Slot15() = 0;
    virtual HRESULT __stdcall Slot16() = 0;
    virtual HRESULT __stdcall Slot17() = 0;
    virtual HRESULT __stdcall Slot18() = 0;
    virtual HRESULT __stdcall Slot19() = 0;
    virtual HRESULT __stdcall Slot20() = 0;
    virtual HRESULT __stdcall Slot21() = 0;
    virtual HRESULT __stdcall Slot22() = 0;
    virtual HRESULT __stdcall GetAvailableVidMem(DDSCAPS2 *Caps, DWORD *Total, DWORD *Free) = 0;
};

extern "C" HRESULT __stdcall DirectDrawCreateEx(GUID *Guid, void **DirectDraw, REFIID Id,
                                                IUnknown *Outer);
extern "C" const GUID IID_IDirectDraw7;

const DWORD VENDOR_ATI = 0x1002;
const DWORD VENDOR_Nvidia = 0x10de;
const INT SHADOWFORMAT_D16 = 80;            // D3DFMT_D16

// The shadow map settings. The names are invented; the format global holds a D3DFORMAT, 21 or 80.
extern INT GShadowMapSize;
extern INT GShadowBlurSize;
extern INT GShadowDetail;
extern INT GShadowMapPitch;

// UD3DRenderDevice::GetVideoMemory: megabytes of texture or local video memory, whichever is
// smaller, rounded up to a power of two.
DWORD __stdcall UD3DRenderDevice::GetVideoMemory()
{
    DWORD Result = 64;
    IDirectDraw7 *DirectDraw;
    DirectDrawCreateEx(0, (void **)&DirectDraw, IID_IDirectDraw7, 0);
    if (DirectDraw) {
        DWORD Total[2];
        DWORD Free;
        DDSCAPS2 Caps;
        memset(&Caps, 0, sizeof(Caps));
        Caps.dwCaps = DDSCAPS_TEXTURE;
        DirectDraw->GetAvailableVidMem(&Caps, &Total[0], &Free);
        Caps.dwCaps = DDSCAPS_LOCALVIDMEM | DDSCAPS_VIDEOMEMORY;
        DirectDraw->GetAvailableVidMem(&Caps, &Total[1], &Free);
        DirectDraw->Release();

        for (INT i = 0; i < 2; i++)
            if (Total[i] == 0)
                Total[i] = 0xffffffff;

        DWORD Megabytes = Total[0] < Total[1] ? Total[0] : Total[1];
        if (Megabytes == 0xffffffff)
            Megabytes = 64 * 1024 * 1024;
        Megabytes >>= 20;

        Result = 1;
        while (Result < Megabytes)
            Result <<= 1;
    }
    return Result;
}

// UD3DRenderDevice::GetDefaultDetail: by the card's PCI ids, limited by its memory.
INT UD3DRenderDevice::GetDefaultDetail(UViewport *Viewport)
{
    DWORD Megabytes = GetVideoMemory();
    INT CardDetail = 0;
    switch (Identifier.VendorId) {
    case VENDOR_ATI:
        switch (Identifier.DeviceId) {
        case 0x4242:
        case 0x4243:
        case 0x4966:
        case 0x4967:
        case 0x496e:
        case 0x496f:
        case 0x514c:
        case 0x516c:
        case 0x54dd:
        case 0x5940:
        case 0x5941:
        case 0x5960:
        case 0x5961:
        case 0x5964:
        case 0x5c61:
        case 0x5c63:
            CardDetail = 1;
            break;
        default:
            CardDetail = 2;
            break;
        }
        break;
    case VENDOR_Nvidia:
        if (Identifier.DeviceId >= 0x200 && Identifier.DeviceId <= 0x202)
            CardDetail = 1;
        else
            CardDetail = 2;
        break;
    }
    INT MemoryDetail;
    if (Megabytes >= 256)
        MemoryDetail = 2;
    else if (Megabytes >= 128)
        MemoryDetail = 2;
    else
        MemoryDetail = 1;
    return CardDetail <= MemoryDetail ? CardDetail : MemoryDetail;
}

// UD3DRenderDevice::GetDefaultTextureDetail
INT UD3DRenderDevice::GetDefaultTextureDetail(UViewport *Viewport)
{
    DWORD Megabytes = GetVideoMemory();
    if (Megabytes >= 256)
        return 4;
    if (Megabytes >= 128)
        return 3;
    return 2;
}

// UD3DRenderDevice::SetShadowDetail
void UD3DRenderDevice::SetShadowDetail(UViewport *Viewport, INT Detail)
{
    INT Size;
    switch (Detail) {
    case 0:
        Size = 1024;
        GShadowBlurSize = 512;
        break;
    case 1:
        Size = 1024;
        GShadowBlurSize = 1024;
        break;
    case 2:
        Size = 2048;
        GShadowBlurSize = 1024;
        break;
    default:
        Size = 512;
        GShadowBlurSize = 512;
        break;
    }
    GShadowMapPitch = (GShadowMapFormat != SHADOWFORMAT_D16 ? 4 : 2) * Size;
    GShadowMapSize = Size;
    GShadowDetail = Detail;
}
