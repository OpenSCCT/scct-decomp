// versus_hardware_config_defaults.h -- Win32, DirectDraw 7, Direct3D 8 and config declarations
// used by the hardware probe at Versus file offset 0xb440
#ifndef VERSUS_HARDWARE_CONFIG_DEFAULTS_H
#define VERSUS_HARDWARE_CONFIG_DEFAULTS_H

typedef long HRESULT;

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

// Win32
struct GUID {
    DWORD Data1;
    _WORD Data2;
    _WORD Data3;
    BYTE Data4[8];
};

struct LARGE_INTEGER {
    DWORD LowPart;
    long HighPart;
};

struct MEMORYSTATUS {
    DWORD dwLength;
    DWORD dwMemoryLoad;
    DWORD dwTotalPhys;
    DWORD dwAvailPhys;
    DWORD dwTotalPageFile;
    DWORD dwAvailPageFile;
    DWORD dwTotalVirtual;
    DWORD dwAvailVirtual;
};

extern "C" __declspec(dllimport) void __stdcall GlobalMemoryStatus(MEMORYSTATUS *lpBuffer);

// DirectDraw 7. Only the methods this unit calls carry their parameter lists.
#define DDSCAPS_OFFSCREENPLAIN 0x00000040
#define DDSCAPS_TEXTURE 0x00001000
#define DDSCAPS_3DDEVICE 0x00002000
#define DDSCAPS_VIDEOMEMORY 0x00004000
#define DDSCAPS_LOCALVIDMEM 0x10000000

struct DDSCAPS2 {
    DWORD dwCaps;
    DWORD dwCaps2;
    DWORD dwCaps3;
    DWORD dwCaps4;
};

struct IDirectDraw {
    virtual HRESULT __stdcall QueryInterface(const GUID &riid, void **ppvObject) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
};

struct IDirectDraw7 {
    virtual HRESULT __stdcall QueryInterface(const GUID &riid, void **ppvObject) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
    virtual HRESULT __stdcall Compact() = 0;
    virtual HRESULT __stdcall CreateClipper() = 0;
    virtual HRESULT __stdcall CreatePalette() = 0;
    virtual HRESULT __stdcall CreateSurface() = 0;
    virtual HRESULT __stdcall DuplicateSurface() = 0;
    virtual HRESULT __stdcall EnumDisplayModes() = 0;
    virtual HRESULT __stdcall EnumSurfaces() = 0;
    virtual HRESULT __stdcall FlipToGDISurface() = 0;
    virtual HRESULT __stdcall GetCaps() = 0;
    virtual HRESULT __stdcall GetDisplayMode() = 0;
    virtual HRESULT __stdcall GetFourCCCodes() = 0;
    virtual HRESULT __stdcall GetGDISurface() = 0;
    virtual HRESULT __stdcall GetMonitorFrequency() = 0;
    virtual HRESULT __stdcall GetScanLine() = 0;
    virtual HRESULT __stdcall GetVerticalBlankStatus() = 0;
    virtual HRESULT __stdcall Initialize() = 0;
    virtual HRESULT __stdcall RestoreDisplayMode() = 0;
    virtual HRESULT __stdcall SetCooperativeLevel() = 0;
    virtual HRESULT __stdcall SetDisplayMode() = 0;
    virtual HRESULT __stdcall WaitForVerticalBlank() = 0;
    virtual HRESULT __stdcall GetAvailableVidMem(DDSCAPS2 *lpDDSCaps2, DWORD *lpdwTotal,
        DWORD *lpdwFree) = 0;
};

extern "C" const GUID IID_IDirectDraw7;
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
    LARGE_INTEGER DriverVersion;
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

// Engine. Only the config method this unit calls (vtable +0x28) is declared by name.
class FConfigCache {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual void VirtualSlot2() = 0;
    virtual void VirtualSlot3() = 0;
    virtual void VirtualSlot4() = 0;
    virtual void VirtualSlot5() = 0;
    virtual void VirtualSlot6() = 0;
    virtual void VirtualSlot7() = 0;
    virtual void VirtualSlot8() = 0;
    virtual void VirtualSlot9() = 0;
    // guess: the second and last arguments are always null here; their meaning is not known
    virtual void SetString(const TCHAR *Section, const TCHAR *arg1, const TCHAR *Key,
        const TCHAR *Value, const TCHAR *arg4) = 0;
};

extern FConfigCache *GConfig;
extern DOUBLE GSecondsPerCycle;

#endif // VERSUS_HARDWARE_CONFIG_DEFAULTS_H
