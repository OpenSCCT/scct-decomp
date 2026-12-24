// device_init.cpp -- the Direct3D render device's start: it lists the video cards,
// reads the capabilities of the chosen one and settles the options that follow from them

#include "device_detail.h"
#include "../core/app_from_ansi.h"
#include "shadow_globals.h"
#include "../core/core_globals.h"
#include "../launch/machine_info.h"
#include "../core/debug_log.h"
#include "../core/array_destroy.h"
#include "../build.h"
#include "../../unreal_types.h"

extern "C" __declspec(dllimport) HWND __stdcall GetDesktopWindow();
extern "C" __declspec(dllimport) HDC __stdcall GetDC(HWND Window);
extern "C" __declspec(dllimport) INT __stdcall GetDeviceCaps(HDC DeviceContext, INT Index);

const INT BITSPIXEL = 12;

const DWORD VENDOR_ATI = 0x1002;
const DWORD VENDOR_Trident = 0x1023;
const DWORD VENDOR_Matrox = 0x102b;
const DWORD VENDOR_SiS = 0x1039;
const DWORD VENDOR_Nvidia = 0x10de;
const DWORD VENDOR_3dfx = 0x121a;
const DWORD VENDOR_Intel = 0x8086;

const DWORD D3DDEVCAPS_HWTRANSFORMANDLIGHT = 0x00010000;
const DWORD D3DPRASTERCAPS_FOGTABLE = 0x00000100;
const DWORD D3DPRASTERCAPS_ZBIAS = 0x00004000;
const DWORD D3DPRASTERCAPS_FOGRANGE = 0x00010000;
const DWORD D3DPRASTERCAPS_WFOG = 0x00100000;
const DWORD D3DPTEXTURECAPS_CUBEMAP = 0x00000800;
const DWORD D3DPTEXTURECAPS_MIPCUBEMAP = 0x00010000;
const DWORD D3DPTFILTERCAPS_MIPFPOINT = 0x00010000;
const DWORD D3DPTFILTERCAPS_MIPFLINEAR = 0x00020000;
const DWORD D3DTEXOPCAPS_BLENDDIFFUSEALPHA = 0x00000800;

// The shadow map settings and the card's description for the log. The names are invented.

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);

template<class T> void TArray<T>::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// The descriptions need no destructor call.
template <> inline void TArray<D3DADAPTER_IDENTIFIER8>::Empty(INT Slack)
{
    FArray::Empty(sizeof(D3DADAPTER_IDENTIFIER8), Slack);
}

template<class T> inline T Min(const T A, const T B)
{
    return (A <= B) ? A : B;
}

// UD3DRenderDevice::Init
UBOOL UD3DRenderDevice::Init()
{
    if (CheckForOverflow) {
        OverflowBuffer.Empty();
        OverflowBuffer.FArray::Add(0x80000, sizeof(BYTE));
    }

    HDC DeviceContext = GetDC(GetDesktopWindow());
    DesktopColorBits = GetDeviceCaps(DeviceContext, BITSPIXEL);

    if (!Direct3D8 || !Direct3DDevice8) {
        Direct3D8 = Direct3DCreate8(D3D_SDK_VERSION);
        INT NumAdapters = Direct3D8->GetAdapterCount();
        Adapters.Empty(NumAdapters);
        D3DADAPTER_IDENTIFIER8 Ident;
        for (INT i = 0; i < NumAdapters; i++) {
            Direct3D8->GetAdapterIdentifier(i, D3DENUM_NO_WHQL_LEVEL, &Ident);
            Adapters.AddItem(Ident);
        }
    }

    Adapter = 0;
    if (AdapterNumber >= 0 && AdapterNumber < Adapters.Num())
        Adapter = AdapterNumber;
    Direct3D8->GetDeviceCaps(Adapter, D3DDEVTYPE_HAL, &Caps);

    if (Caps.MaxStreams < 8)
        UseHardwareTL = 0;
    if (!(Caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) || !UseHardwareTL) {
        Caps.MaxStreams = 16;
        Caps.MaxActiveLights = 8;
    }

    PixelShaderVersion = ((Caps.PixelShaderVersion >> 8) * 10 + Caps.PixelShaderVersion) & 0xff;
    PixelShaderVersion = Min(PixelShaderVersion, MaxPixelShaderVersion);

    unk_58 = Caps.RasterCaps & D3DPRASTERCAPS_ZBIAS;
    if (Caps.TextureCaps & D3DPTEXTURECAPS_CUBEMAP)
        SupportsCubemaps = UseCubemaps;
    else
        SupportsCubemaps = 0;
    if (Caps.TextureCaps & D3DPTEXTURECAPS_MIPCUBEMAP)
        SupportsMipCubeMap = 1;
    else
        SupportsMipCubeMap = 0;

    SupportsDXT1 = SUCCEEDED(Direct3D8->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL,
        D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT1));
    SupportsDXT3 = SUCCEEDED(Direct3D8->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL,
        D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT3));
    SupportsDXT5 = SUCCEEDED(Direct3D8->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL,
        D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT5));
    if (DecompressTextures)
        SupportsDXT1 = SupportsDXT3 = SupportsDXT5 = 0;
    if (SupportsDXT1)
        Use16bitTextures = 0;

    UseTableFog = 0;
    UseRangeFog = 0;
    if (!(Caps.RasterCaps & D3DPRASTERCAPS_FOGTABLE) || !(Caps.RasterCaps & D3DPRASTERCAPS_WFOG)) {
        UseTableFog = 1;
        if (Caps.RasterCaps & D3DPRASTERCAPS_FOGRANGE)
            UseRangeFog = 1;
    }

    FirstColoredMip = 0xffff;
    if (!(Caps.TextureFilterCaps & (D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR))) {
        unk_40d0 = 0;
    } else {
        unk_40d0 = 1;
        if (!(Caps.TextureFilterCaps & D3DPTFILTERCAPS_MIPFLINEAR))
            UseTrilinear = 0;
    }

    if (Use16bitTextures)
        Caps.MaxTextureWidth = Caps.MaxTextureHeight = 256;
    if (!(Caps.TextureOpCaps & D3DTEXOPCAPS_BLENDDIFFUSEALPHA))
        DetailTextures = 0;

    Identifier = Adapters(Adapter);
    Description = appAnsiToText(Identifier.Description, 0);
    appSprintf(GVideoCardName, L"%s (%i)", appAnsiToText(Identifier.Description, 0),
        (_WORD)Identifier.DriverVersionLow);

    unk_4658 = 3;
    unk_40fc = 0;
    unk_68 = 0;
    unk_6c = 0;
    unk_4100 = 0;
    if (!ParseParam(GCmdLine, L"nodeviceid")) {
        if (Identifier.VendorId == VENDOR_ATI) {
            DebugLogf(NAME_Init, L"D3D Detected: ATI video card");
            if (Caps.MaxSimultaneousTextures == 3)
                Caps.MaxSimultaneousTextures = 2;
        } else if (Identifier.VendorId == VENDOR_3dfx) {
            DebugErrorf(NAME_FriendlyError, L"3dfx video cards aren't supported. Please consult the FAQ");
            DebugLogf(NAME_Init, L"D3D Detected: 3dfx video card");
            unk_6c = 1;
            if (Identifier.DeviceId < 9) {
                unk_68 = 1;
                Use16bitTextures = 1;
            }
        } else if (Identifier.VendorId == VENDOR_Intel) {
            DebugLogf(NAME_Init, L"D3D Detected: Intel video card");
        } else if (Identifier.DeviceId == 0x10) {
            DebugLogf(NAME_Init, L"D3D Detected: Kyro video card");
            unk_40fc = 1;
        } else if (Identifier.VendorId == VENDOR_Nvidia) {
            if (Caps.MaxSimultaneousTextures == 2) {
                Caps.MaxTextureBlendStages = 3;
                unk_4100 = 1;
            }
            unk_4658 = 1;
            DebugLogf(NAME_Init, L"D3D Detected: NVidia video card");
            if (Identifier.DeviceId == 0x150) {
                DebugLogf(NAME_Init, L"D3D Detected: GeForce2 GTS");
                SupportsMipCubeMap = 0;
            }
            if (Identifier.DeviceId == 0x151) {
                DebugLogf(NAME_Init, L"D3D Detected: GeForce2 GTS");
                SupportsMipCubeMap = 0;
            }
            if (Identifier.DeviceId == 0x152) {
                DebugLogf(NAME_Init, L"D3D Detected: GeForce2 Ultra");
                SupportsMipCubeMap = 0;
            }
            if (Identifier.DeviceId == 0x153) {
                DebugLogf(NAME_Init, L"D3D Detected: Quadro2 Pro");
                SupportsMipCubeMap = 0;
            }
        } else if (Identifier.VendorId == VENDOR_Matrox) {
            DebugLogf(NAME_Init, L"D3D Detected: Matrox video card");
            if (Identifier.DeviceId == 0x521)
                unk_6c = 1;
            if (Identifier.DeviceId == 0x525 || Identifier.DeviceId == 0x2527) {
                unk_6c = 1;
                Caps.MaxSimultaneousTextures = 2;
            }
        } else if (Identifier.VendorId == VENDOR_Trident) {
            DebugLogf(NAME_Init, L"D3D Detected: Trident video card");
        } else if (Identifier.VendorId == VENDOR_SiS) {
            DebugLogf(NAME_Init, L"D3D Detected: SiS video card");
        } else {
            DebugLogf(NAME_Init, L"D3D Detected: Generic 3D accelerator");
        }
    }

    if (Caps.MaxTextureBlendStages > 8)
        Caps.MaxTextureBlendStages = 8;
    if (Caps.MaxSimultaneousTextures > 8)
        Caps.MaxSimultaneousTextures = 8;

    if (SUCCEEDED(Direct3D8->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8,
            D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE, D3DFMT_D16))) {
        DWORD **Current = &unk_47b0;
        *Current = &unk_4718;
        GShadowMapFormat = D3DFMT_D16;
        GShadowDepthScale = 65535.0f;
        GShadowMapPitch = 2 * GShadowMapSize;
        Caps.MaxTextureBlendStages = Min<INT>(5, Caps.MaxTextureBlendStages);
        Caps.MaxSimultaneousTextures = Min<INT>(4, Caps.MaxTextureBlendStages);
    } else if (SUCCEEDED(Direct3D8->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8,
                   D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE, D3DFMT_D24X8))) {
        DWORD **Current = &unk_47b0;
        *Current = &unk_4718;
        GShadowMapFormat = D3DFMT_D24X8;
        GShadowDepthScale = 16777215.0f;
        GShadowMapPitch = 4 * GShadowMapSize;
        Caps.MaxTextureBlendStages = Min<INT>(5, Caps.MaxTextureBlendStages);
        Caps.MaxSimultaneousTextures = Min<INT>(4, Caps.MaxTextureBlendStages);
    } else {
        DWORD **Current = &unk_47b0;
        *Current = &unk_471c;
        GShadowMapFormat = D3DFMT_A8R8G8B8;
        GShadowDepthScale = 2047.0f;
        GShadowMapPitch = 4 * GShadowMapSize;
        Caps.MaxTextureBlendStages = Min<INT>(6, Caps.MaxTextureBlendStages);
        Caps.MaxSimultaneousTextures = Min<INT>(6, Caps.MaxTextureBlendStages);
    }

    Stats.Init();
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);
extern const TCHAR DriverSwitch[];
UBOOL Driver_5b900(const TCHAR *Text, UD3DRenderDevice *Device)
{
    Escape(&GMalloc);
    Device->UD3DRenderDevice::Init();
    return ParseParam(Text, DriverSwitch) && ParseParam(Text + 1, DriverSwitch);
}

// Never a unit of its own. The body follows the unit versus-vd-121c0; noinline stands for the
// callers this link does not have.

// The link reads the functions below as context. Other sources record them.

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// ParseParam
__declspec(noinline) UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}
