// d3d_device_start.cpp -- how the Direct3D device looks at the graphics card, and its gamma
#include "d3d_render_device.h"
#include "multi_gpu.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../engine/client.h"
#include "../engine/viewport.h"
#include "../math/app_math.h"
#include "../math/app_round.h"

#define MB_ICONERROR 0x10
#define VENDOR_ATI 0x1002
#define VENDOR_NVIDIA 0x10de
#define VENDOR_3DFX 0x121a
#define VENDOR_INTEL 0x8086

const TCHAR *appCmdLine();              // 0x3ccbd0
UBOOL Unk_10ccbae0(const TCHAR *Stream, const TCHAR *Param);       // 0x3cbae0: whether the text has an option
void appRequestExit(UBOOL Force);       // 0x3d0df0
extern "C" __declspec(dllimport) int __stdcall MessageBoxW(HWND Window, const TCHAR *Text, const TCHAR *Caption, UINT Type);
extern "C" IDirect3D9 *__stdcall Direct3DCreate9(UINT Version);

// UD3DRenderDevice::SetGamma: gives the card the gamma, brightness and contrast of the client. Vtable slot 31; the name
// is from Versus.
void UD3DRenderDevice::SetGamma(UViewport *Viewport, INT, INT)
{
    UClient *Client = (UClient *)Viewport->GetOuter();
    FLOAT NewGamma = Client->Gamma;
    FLOAT NewBrightness = Client->Brightness;
    FLOAT NewContrast = Client->Contrast;
    if (Device && (Caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA)) {
        D3DGAMMARAMP Ramp;
        for (INT i = 0; i < 256; i++) {
            FLOAT Value = appPow(i * (1.f / 255.f), 1.f / NewGamma) * (NewContrast + 0.5f) * 65535.0 +
                          (NewBrightness - 0.5f) * 32768.f - NewContrast * 32768.f + 16384.0;
            Ramp.red[i] = Ramp.green[i] = Ramp.blue[i] = Clamp(appRound(Value), 0, 65535);
        }
        Device->SetGammaRamp(0, 1, &Ramp);
        Gamma = NewGamma;
        Brightness = NewBrightness;
        Contrast = NewContrast;
    }
}

// UD3DRenderDevice::RestoreGamma: gives the card a straight ramp. Vtable slot 32; the name is from Versus.
void UD3DRenderDevice::RestoreGamma()
{
    if (Device && (Caps.Caps2 & D3DCAPS2_FULLSCREENGAMMA)) {
        D3DGAMMARAMP Ramp;
        for (INT i = 0; i < 256; i++)
            Ramp.red[i] = Ramp.green[i] = Ramp.blue[i] = i << 8;
        Device->SetGammaRamp(0, 1, &Ramp);
        Gamma = Brightness = Contrast = -1.f;
    }
}

// UD3DRenderDevice::Init: starts Direct3D and finds out what the card can do. Vtable slot 25; the name is from Versus.
UBOOL UD3DRenderDevice::Init()
{
    if (!Direct3D || !Device) {
        Direct3D = Direct3DCreate9(D3D_SDK_VERSION);
        if (!Direct3D) {
            MessageBoxW(0, Localize(L"MessageWindow", L"DirectXInitFailure", L"Localization\\PreGame_PC", 0, 0, 1),
                        L"Splinter Cell - Chaos Theory", MB_ICONERROR);
            appRequestExit(1);
        }
        check(Direct3D);
        INT Count = Direct3D->GetAdapterCount();
        Adapters.Empty(Count);
        for (INT i = 0; i < Count; i++) {
            D3DADAPTER_IDENTIFIER9 Identifier;
            Direct3D->GetAdapterIdentifier(i, 0, &Identifier);
            Adapters.AddItem(Identifier);
        }
        if (Adapters.Num() == 0) {
            Direct3D->Release();
            MessageBoxW(0, Localize(L"MessageWindow", L"DirectXInitFailure", L"Localization\\PreGame_PC", 0, 0, 1),
                        L"Splinter Cell - Chaos Theory", MB_ICONERROR);
            appRequestExit(1);
        }
    }

    Adapter = 0;
    if (AdapterNumber >= 0 && AdapterNumber < Adapters.Num())
        Adapter = AdapterNumber;
    Direct3D->GetDeviceCaps(Adapter, D3DDEVTYPE_HAL, &Caps);
    MaxAnisotropy = Caps.MaxAnisotropy;
    SupportsCubemaps = (Caps.TextureCaps & D3DPTEXTURECAPS_CUBEMAP) != 0;
    if (Caps.TextureCaps & D3DPTEXTURECAPS_MIPCUBEMAP)
        SupportsMipCubemaps = 1;
    else
        SupportsMipCubemaps = 0;
    SupportsDXT1 = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT1) >= 0;
    SupportsDXT3 = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT3) >= 0;
    SupportsDXT5 = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, 0, D3DRTYPE_TEXTURE, D3DFMT_DXT5) >= 0;

    DWORD PixelShaderVersion = Caps.PixelShaderVersion & 0xffff;
    DWORD VertexShaderVersion = Caps.VertexShaderVersion & 0xffff;
    MaxShaderLevel = 0;
    if (PixelShaderVersion >= 0x300 && VertexShaderVersion >= 0x300)
        MaxShaderLevel = 4;
    else if (PixelShaderVersion >= 0x200 && VertexShaderVersion >= 0x200)
        MaxShaderLevel = 2;
    else if (PixelShaderVersion >= 0x101 && VertexShaderVersion >= 0x101)
        MaxShaderLevel = 1;
    if (MaxShaderLevel >= 2 && Caps.PS20Caps.NumInstructionSlots >= 512)
        unk_7490 = true;
    else
        unk_7490 = false;
    if (MaxShaderLevel == 2 && unk_7490)
        MaxShaderLevel = 3;
    if (MaxShaderLevel == 0) {
        Direct3D->Release();
        MessageBoxW(0, Localize(L"MessageWindow", L"DirectXMissingShaderModel", L"Localization\\PreGame_PC", 0, 0, 1),
                    L"Splinter Cell - Chaos Theory", MB_ICONERROR);
        appRequestExit(1);
    }
    ShaderLevel = 1;
    unk_4c48 = false;
    unk_4c4a = false;
    unk_4c49 = false;
    if (MaxShaderLevel >= 2) {
        unk_4c5f = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_RENDERTARGET,
                                                D3DRTYPE_TEXTURE, D3DFMT_A16B16G16R16F) >= 0 &&
                   Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_RENDERTARGET,
                                                D3DRTYPE_TEXTURE, D3DFMT_G16R16F) >= 0;
        unk_4c60 = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING | D3DUSAGE_RENDERTARGET,
                                                D3DRTYPE_SURFACE, D3DFMT_A16B16G16R16F) >= 0;
        unk_4c5e = unk_4c5f && unk_4c60;
        unk_4c4a = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_QUERY_FILTER | D3DUSAGE_RENDERTARGET,
                                                D3DRTYPE_TEXTURE, D3DFMT_A16B16G16R16F) >= 0 &&
                   Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_QUERY_FILTER | D3DUSAGE_RENDERTARGET,
                                                D3DRTYPE_TEXTURE, D3DFMT_G16R16F) >= 0;
        unk_4c48 = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_QUERY_FILTER | D3DUSAGE_RENDERTARGET,
                                                D3DRTYPE_TEXTURE, D3DFMT_A16B16G16R16) >= 0 &&
                   Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_QUERY_FILTER | D3DUSAGE_RENDERTARGET,
                                                D3DRTYPE_TEXTURE, D3DFMT_G16R16) >= 0;
        if (Caps.NumSimultaneousRTs >= 2 && (Caps.PrimitiveMiscCaps & D3DPMISCCAPS_MRTPOSTPIXELSHADERBLENDING))
            unk_4c49 = true;
    }
    unk_4c61 = (Caps.PrimitiveMiscCaps & D3DPMISCCAPS_SEPARATEALPHABLEND) != 0;
    unk_4d4c = true;
    unk_4d4d = !GIsEditor;
    unk_4d4e = true;
    FirstColoredMip = 0xffff;
    if (UseMipmapping && !(Caps.TextureFilterCaps & (D3DPTFILTERCAPS_MIPFPOINT | D3DPTFILTERCAPS_MIPFLINEAR)))
        UseMipmapping = 0;
    else if (!(Caps.TextureFilterCaps & D3DPTFILTERCAPS_MIPFLINEAR))
        UseTrilinear = 0;
    unk_4d69 = (Caps.TextureFilterCaps & D3DPTFILTERCAPS_MINFANISOTROPIC) != 0;
    unk_4d6a = (Caps.TextureFilterCaps & D3DPTFILTERCAPS_MAGFANISOTROPIC) != 0;
    if (Caps.TextureCaps & D3DPTEXTURECAPS_SQUAREONLY)
        Caps.MaxTextureAspectRatio = 1;
    else if (!Caps.MaxTextureAspectRatio)
        Caps.MaxTextureAspectRatio = Max(1, Max<INT>(Caps.MaxTextureWidth, Caps.MaxTextureHeight));
    AdapterIdentifier = Adapters(Adapter);
    Description = appFromAnsi(AdapterIdentifier.Description);
    unk_7491 = MaxShaderLevel >= 2 && AdapterIdentifier.VendorId != VENDOR_NVIDIA;
    unk_468c = 3;
    if (!Unk_10ccbae0(appCmdLine(), L"nodeviceid")) {
        DWORD Vendor = AdapterIdentifier.VendorId;
        if (Vendor != VENDOR_ATI && Vendor != VENDOR_3DFX && Vendor != VENDOR_INTEL && Vendor == VENDOR_NVIDIA) {
            unk_468c = 1;
            if (AdapterIdentifier.DeviceId == 0x150)              // the GeForce 2 cards
                SupportsMipCubemaps = 0;
            if (AdapterIdentifier.DeviceId == 0x151)
                SupportsMipCubemaps = 0;
            if (AdapterIdentifier.DeviceId == 0x152)
                SupportsMipCubemaps = 0;
            if (AdapterIdentifier.DeviceId == 0x153)
                SupportsMipCubemaps = 0;
        }
    }
    ReadMultiSampleModes();
    if (AdapterIdentifier.VendorId == VENDOR_NVIDIA)
        MultiGpu = new (L"new") FD3DMultiGpuNvidia;
    else if (AdapterIdentifier.VendorId == VENDOR_ATI)
        MultiGpu = new (L"new") FD3DMultiGpuAti;
    NumTargetSets = 1;
    if (!GIsEditor) {
        if (MultiGpu)
            NumTargetSets = MultiGpu->GetCount();
        GConfig->GetInt(L"D3DDrv.D3DRenderDevice", L"NumGPUs", NumTargetSets);
        if (NumTargetSets > 1 && MultiGpu && !MultiGpu->Enable())
            NumTargetSets = 1;
    }
    if (!DelagQueryCount)
        DelagQueryCount = NumTargetSets * 2;
    return 1;
}
