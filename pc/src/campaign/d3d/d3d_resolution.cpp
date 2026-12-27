// d3d_resolution.cpp -- how the Direct3D device takes a new screen size
#include "d3d_render_device.h"
#include "d3d_format_bits.h"
#include "../core/app_memory.h"
#include "../core/compiled_out_check.h"
#include "../core/core_globals.h"
#include "../engine/client.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"

#define VREFRESH 116

extern "C" {
unsigned int __cdecl _control87(unsigned int New, unsigned int Mask);
__declspec(dllimport) HDC __stdcall GetDC(HWND Window);
__declspec(dllimport) int __stdcall ReleaseDC(HWND Window, HDC Context);
__declspec(dllimport) int __stdcall GetDeviceCaps(HDC Context, int Index);
}

const DWORD *GetPixelShaderCode(INT Index);
const DWORD *GetPixelShader2Code(INT Index);
const DWORD *GetPixelShader3Code(INT Index);

// UD3DRenderDevice::SetRes: makes the device or resets it for this size. The game has a function of its own. Vtable slot
// 26; the name is from Versus.
UBOOL UD3DRenderDevice::SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL Fullscreen, INT ColorBytes)
{
    if (!GIsEditor)
        return SetGameRes(Viewport, NewX, NewY, Fullscreen, ColorBytes);

    UINT i;
    Flush(Viewport);
    if (unk_4694 && Viewport && !Fullscreen)
        return 0;
    DescFlags = 0;
    Description = L"";
    if (ForceSetRes || !Device || Fullscreen || IsFullscreen) {
        BackBufferFormat = D3DFMT_A8R8G8B8;
        ForceSetRes = 0;
        UINT Count = Direct3D->GetAdapterModeCount(Adapter, D3DFMT_X8R8G8B8);
        DisplayModes.Empty(Count);
        for (i = 0; i < Count; i++) {
            D3DDISPLAYMODE Found;
            Direct3D->EnumAdapterModes(Adapter, D3DFMT_X8R8G8B8, i, &Found);
            DisplayModes.AddItem(Found);
        }
        SizeX = Max(NewX, 1);
        SizeY = Max(NewY, 1);
        D3DDISPLAYMODE Mode;
        if (Fullscreen) {
            if (DisplayModes.Num() == 0)
                return 0;
            INT Best = 0;
            INT BestError = 0x7fffffff;
            HDC Screen = GetDC(0);
            INT DesktopRate = GetDeviceCaps(Screen, VREFRESH);
            ReleaseDC(0, Screen);
            if (OverrideOptimalRefreshRate)
                DesktopRate = 60;
            for (INT Index = 0; Index < DisplayModes.Num(); Index++) {
                INT ErrorX = Abs((INT)DisplayModes(Index).Width - NewX);
                INT ErrorY = Abs((INT)DisplayModes(Index).Height - NewY);
                INT Bits = GetFormatBits(DisplayModes(Index).Format);
                INT Error = Abs(Bits - 32) + ErrorY + ErrorX;
                if ((Error < BestError ||
                     (Error == BestError && (DesktopRate ? DisplayModes(Index).RefreshRate == DesktopRate
                                                         : DisplayModes(Index).RefreshRate > DisplayModes(Best).RefreshRate))) &&
                    Bits == 32) {
                    Best = Index;
                    BestError = Error;
                }
            }
            if (BestError == 0x7fffffff)
                return 0;
            Mode = DisplayModes(Best);
            NewX = DisplayModes(Best).Width;
            NewY = DisplayModes(Best).Height;
            SizeX = Max(NewX, 1);
            SizeY = Max(NewY, 1);
            IsFullscreen = 1;
            AdapterFormat = DisplayModes(Best).Format;
            RefreshRate = DisplayModes(Best).RefreshRate;
        } else {
            if (Direct3D->GetAdapterDisplayMode(Adapter, &Mode) != 0)
                return 0;
            AdapterFormat = Mode.Format;
            if (GIsEditor) {
                SizeX = Mode.Width;
                SizeY = Mode.Height;
            }
            IsFullscreen = 0;
        }

        memset(&GD3DPresentParameters, 0, sizeof(GD3DPresentParameters));
        GD3DPresentParameters.Flags = GIsEditor ? 1 : 0;
        GD3DPresentParameters.Windowed = !Fullscreen;
        GD3DPresentParameters.hDeviceWindow = (HWND)Viewport->GetWindow();
        GD3DPresentParameters.SwapEffect = GIsEditor ? D3DSWAPEFFECT_COPY : D3DSWAPEFFECT_DISCARD;
        GD3DPresentParameters.BackBufferWidth = SizeX;
        GD3DPresentParameters.BackBufferHeight = SizeY;
        GD3DPresentParameters.EnableAutoDepthStencil = 1;
        if (GD3DPresentParameters.SwapEffect != D3DSWAPEFFECT_DISCARD) {
            GD3DPresentParameters.MultiSampleType = D3DMULTISAMPLE_NONE;
            GD3DPresentParameters.MultiSampleQuality = 0;
        } else {
            GD3DPresentParameters.MultiSampleType = MultiSampleType;
            GD3DPresentParameters.MultiSampleQuality = MultiSampleQuality;
        }
        GD3DPresentParameters.BackBufferCount = Fullscreen && UseTripleBuffering ? 2 : 1;
        GD3DPresentParameters.FullScreen_RefreshRateInHz = Fullscreen ? RefreshRate : 0;
        GD3DPresentParameters.PresentationInterval =
            Fullscreen ? (UseVSync ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE) : 0;
        if (Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, AdapterFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_SURFACE,
                                        BackBufferFormat) != 0)
            return 0;
        GD3DPresentParameters.BackBufferFormat = BackBufferFormat;
        DepthFormat = D3DFMT_D24S8;
        if (Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, AdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE,
                                        DepthFormat) != 0 ||
            Direct3D->CheckDepthStencilMatch(Adapter, D3DDEVTYPE_HAL, AdapterFormat, BackBufferFormat, DepthFormat) != 0) {
            DepthFormat = D3DFMT_D24X4S4;
            if (Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, AdapterFormat, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE,
                                        DepthFormat) != 0 ||
                Direct3D->CheckDepthStencilMatch(Adapter, D3DDEVTYPE_HAL, AdapterFormat, BackBufferFormat, DepthFormat) != 0)
                return 0;
        }
        GD3DPresentParameters.AutoDepthStencilFormat = DepthFormat;

        if (Device) {
            if (GIsEditor)
                ResetDevice(&GD3DPresentParameters);
            else
                ReleaseDevice();
        }
        if (!Device) {
            CreateDevice(&GD3DPresentParameters, (HWND)Viewport->GetWindow());
            // calculate with 53 bits again
            _control87(0x10000, 0x30000);
        }

        SetDefaultStates();
        CreateBuffers();
        CreateRenderTargets(SizeX, SizeY);
        CreateVertexShaders();
        for (i = 1; i < 78; i++)
            PlainPixelShaders[i] = CreatePixelShader(GetPixelShaderCode(i));
        if (MaxShaderLevel >= 2) {
            for (i = 1; i < 49; i++)
                PlainPixelShaders2[i] = CreatePixelShader(GetPixelShader2Code(i));
        }
        if (MaxShaderLevel >= 4) {
            for (i = 1; i < 26; i++)
                PlainPixelShaders3[i] = CreatePixelShader(GetPixelShader3Code(i));
        }
        SetShaderConstants();
        if (MaxShaderLevel >= 2)
            CreatePixelShaderFamilies();
        VirtualSlot54();

        D3DMATERIAL9 Material;
        memset(&Material, 0, sizeof(Material));
        Material.Power = 0.f;
        Material.Ambient.r = 1.f;
        Material.Ambient.g = 1.f;
        Material.Ambient.b = 1.f;
        Material.Ambient.a = 1.f;
        Material.Diffuse.r = 1.f;
        Material.Diffuse.g = 1.f;
        Material.Diffuse.b = 1.f;
        Material.Diffuse.a = 1.f;
        Device->SetMaterial(&Material);
    }

    if (IsVideoShown && !VideoTexture) {
        if (Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, AdapterFormat, D3DUSAGE_DYNAMIC, D3DRTYPE_TEXTURE,
                                        D3DFMT_X8R8G8B8) == 0)
            Device->CreateTexture(640, 480, 1, D3DUSAGE_DYNAMIC, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &VideoTexture, 0);
        else
            Device->CreateTexture(640, 480, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &VideoTexture, 0);
    }

    if (Viewport) {
        UEngine *Engine = ((UClient *)Viewport->GetOuter())->Engine;
        DWORD BlitFlags = (Fullscreen != 0) | 0x10;
        if (Engine->bMultiplayer && !Engine->bOnline)
            BlitFlags |= 0x20;
        Viewport->VirtualSlot37(BlitFlags, NewX, NewY);
        SetGamma(Viewport, 0, 0);
    }
    return 1;
}
