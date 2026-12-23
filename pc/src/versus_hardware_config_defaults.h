// versus_hardware_config_defaults.h -- Win32, DirectDraw 7, Direct3D 8 and config declarations
// used by the hardware probe at Versus file offset 0xb440
#ifndef VERSUS_HARDWARE_CONFIG_DEFAULTS_H
#define VERSUS_HARDWARE_CONFIG_DEFAULTS_H

#include "campaign_import_GUID.h"
#include "versus_core_config_cache.h"
#include "versus_timing.h"
#include "versus_windows_system_types.h"
#include "versus_directdraw.h"


#ifndef NULL
#define NULL 0
#endif
#define TEXT(s) L##s
#define MAXINT 0x7fffffff
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
#define FAILED(hr) ((HRESULT)(hr) < 0)

template <class T> inline T Min(const T A, const T B)
{
    return (A <= B) ? A : B;
}

extern "C" __declspec(dllimport) void __stdcall GlobalMemoryStatus(MEMORYSTATUS *lpBuffer);

// DirectDraw 7. Only the methods this unit calls carry their parameter lists.

struct IDirectDraw {
    virtual HRESULT __stdcall QueryInterface(const GUID &riid, void **ppvObject) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
};

extern "C" HRESULT __stdcall DirectDrawCreate(GUID *lpGUID, IDirectDraw **lplpDD,
    void *pUnkOuter);

// Direct3D 8. Only the methods this unit calls carry their parameter lists.
#define D3D_SDK_VERSION 220
#define D3DADAPTER_DEFAULT 0
#define D3DENUM_NO_WHQL_LEVEL 0x00000002
#define D3DDEVCAPS_HWTRANSFORMANDLIGHT 0x00010000

enum D3DDEVTYPE {
    D3DDEVTYPE_HAL = 1
};

enum D3DRESOURCETYPE {
    D3DRTYPE_TEXTURE = 3
};

enum D3DFORMAT {
    D3DFMT_X8R8G8B8 = 22,
    D3DFMT_DXT3 = 0x33545844
};

struct D3DCAPS8 {
    D3DDEVTYPE DeviceType;
    DWORD AdapterOrdinal;
    DWORD Caps;
    DWORD Caps2;
    DWORD Caps3;
    DWORD PresentationIntervals;
    DWORD CursorCaps;
    DWORD DevCaps;
    DWORD PrimitiveMiscCaps;
    DWORD RasterCaps;
    DWORD ZCmpCaps;
    DWORD SrcBlendCaps;
    DWORD DestBlendCaps;
    DWORD AlphaCmpCaps;
    DWORD ShadeCaps;
    DWORD TextureCaps;
    DWORD TextureFilterCaps;
    DWORD CubeTextureFilterCaps;
    DWORD VolumeTextureFilterCaps;
    DWORD TextureAddressCaps;
    DWORD VolumeTextureAddressCaps;
    DWORD LineCaps;
    DWORD MaxTextureWidth;
    DWORD MaxTextureHeight;
    DWORD MaxVolumeExtent;
    DWORD MaxTextureRepeat;
    DWORD MaxTextureAspectRatio;
    DWORD MaxAnisotropy;
    FLOAT MaxVertexW;
    FLOAT GuardBandLeft;
    FLOAT GuardBandTop;
    FLOAT GuardBandRight;
    FLOAT GuardBandBottom;
    FLOAT ExtentsAdjust;
    DWORD StencilCaps;
    DWORD FVFCaps;
    DWORD TextureOpCaps;
    DWORD MaxTextureBlendStages;
    DWORD MaxSimultaneousTextures;
    DWORD VertexProcessingCaps;
    DWORD MaxActiveLights;
    DWORD MaxUserClipPlanes;
    DWORD MaxVertexBlendMatrices;
    DWORD MaxVertexBlendMatrixIndex;
    FLOAT MaxPointSize;
    DWORD MaxPrimitiveCount;
    DWORD MaxVertexIndex;
    DWORD MaxStreams;
    DWORD MaxStreamStride;
    DWORD VertexShaderVersion;
    DWORD MaxVertexShaderConst;
    DWORD PixelShaderVersion;
    FLOAT MaxPixelShaderValue;
};

struct D3DADAPTER_IDENTIFIER8 {
    char Driver[512];
    char Description[512];
    DWORD DriverVersionLowPart;
    DWORD DriverVersionHighPart;
    DWORD VendorId;
    DWORD DeviceId;
    DWORD SubSysId;
    DWORD Revision;
    GUID DeviceIdentifier;
    DWORD WHQLLevel;
};

struct IDirect3D8 {
    virtual HRESULT __stdcall QueryInterface(const GUID &riid, void **ppvObject) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
    virtual HRESULT __stdcall RegisterSoftwareDevice() = 0;
    virtual DWORD __stdcall GetAdapterCount() = 0;
    virtual HRESULT __stdcall GetAdapterIdentifier(DWORD Adapter, DWORD Flags,
        D3DADAPTER_IDENTIFIER8 *pIdentifier) = 0;
    virtual DWORD __stdcall GetAdapterModeCount() = 0;
    virtual HRESULT __stdcall EnumAdapterModes() = 0;
    virtual HRESULT __stdcall GetAdapterDisplayMode() = 0;
    virtual HRESULT __stdcall CheckDeviceType() = 0;
    virtual HRESULT __stdcall CheckDeviceFormat(DWORD Adapter, D3DDEVTYPE DeviceType,
        D3DFORMAT AdapterFormat, DWORD Usage, D3DRESOURCETYPE RType, D3DFORMAT CheckFormat) = 0;
    virtual HRESULT __stdcall CheckDeviceMultiSampleType() = 0;
    virtual HRESULT __stdcall CheckDepthStencilMatch() = 0;
    virtual HRESULT __stdcall GetDeviceCaps(DWORD Adapter, D3DDEVTYPE DeviceType,
        D3DCAPS8 *pCaps) = 0;
};

extern "C" IDirect3D8 *__stdcall Direct3DCreate8(DWORD SDKVersion);

#endif // VERSUS_HARDWARE_CONFIG_DEFAULTS_H
