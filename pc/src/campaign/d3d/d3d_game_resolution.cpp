// d3d_game_resolution.cpp -- how the Direct3D device takes a new screen size in the game
#include "../engine/client.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../core/app_memory.h"
#include "../core/compiled_out_check.h"
#include "d3d_render_device.h"

extern "C" unsigned int __cdecl _control87(unsigned int New, unsigned int Mask);

const DWORD *GetPixelShaderCode(INT Index);
const DWORD *GetPixelShader2Code(INT Index);
const DWORD *GetPixelShader3Code(INT Index);

// UD3DRenderDevice::ReadDisplayModes: lists the screen sizes of the card. The name is invented.
void UD3DRenderDevice::ReadDisplayModes()
{
    UINT Count = Direct3D->GetAdapterModeCount(Adapter, D3DFMT_X8R8G8B8);
    DisplayModes.Empty(Count);
    for (UINT i = 0; i < Count; i++) {
        D3DDISPLAYMODE Mode;
        Direct3D->EnumAdapterModes(Adapter, D3DFMT_X8R8G8B8, i, &Mode);
        check(i < Count);
        DisplayModes.AddItem(Mode);
    }
}

// UD3DRenderDevice::SetGameRes: makes the device or resets it for this size. SetRes calls it unless the editor
// runs. The name is invented.
UBOOL UD3DRenderDevice::SetGameRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL Fullscreen, INT ColorBytes)
{
    UINT i;
    Flush(Viewport);
    if (NewY == 0 || NewX == 0)
        return 1;
    if (unk_4694 && !Fullscreen)
        return 0;
    SizeX = Max(NewX, 1);
    SizeY = Max(NewY, 1);
    ReadDisplayModes();
    if (DisplayModes.Num() == 0)
        return 0;
    D3DDISPLAYMODE Mode;
    D3DDISPLAYMODE DesktopMode;
    if (Fullscreen) {
        INT Found = -1;
        for (INT Index = 0; Index < DisplayModes.Num(); Index++) {
            Mode = DisplayModes(Index);
            if (Mode.Width == NewX && Mode.Height == NewY && Mode.Format == D3DFMT_X8R8G8B8) {
                Found = Index;
                break;
            }
        }
        if (Found == -1)
            return 0;
        Mode = DisplayModes(Found);
        AdapterFormat = Mode.Format;
        IsFullscreen = 1;
        SizeX = NewX;
        SizeY = NewY;
        RefreshRate = 0;
    } else {
        if (Direct3D->GetAdapterDisplayMode(Adapter, &DesktopMode) != 0)
            return 0;
        AdapterFormat = DesktopMode.Format;
        if (GIsEditor) {
            SizeX = DesktopMode.Width;
            SizeY = DesktopMode.Height;
        }
        IsFullscreen = 0;
    }

    memset(&PresentParameters, 0, sizeof(PresentParameters));
    PresentParameters.Flags = GIsEditor ? D3DPRESENTFLAG_LOCKABLE_BACKBUFFER : 0;
    PresentParameters.Windowed = !Fullscreen;
    PresentParameters.hDeviceWindow = (HWND)Viewport->GetWindow();
    PresentParameters.SwapEffect = GIsEditor ? D3DSWAPEFFECT_COPY : D3DSWAPEFFECT_DISCARD;
    PresentParameters.BackBufferWidth = SizeX;
    PresentParameters.BackBufferHeight = SizeY;
    PresentParameters.EnableAutoDepthStencil = 1;
    if (PresentParameters.SwapEffect != D3DSWAPEFFECT_DISCARD) {
        PresentParameters.MultiSampleType = D3DMULTISAMPLE_NONE;
        PresentParameters.MultiSampleQuality = 0;
    } else {
        PresentParameters.MultiSampleType = MultiSampleType;
        PresentParameters.MultiSampleQuality = MultiSampleQuality;
    }
    PresentParameters.BackBufferCount = Fullscreen && UseTripleBuffering ? 2 : 1;
    PresentParameters.FullScreen_RefreshRateInHz = Fullscreen ? RefreshRate : 0;
    PresentParameters.PresentationInterval =
        Fullscreen ? (UseVSync || unk_4d4f || unk_4d38 ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE) : 0;

    BackBufferFormat = D3DFMT_A8R8G8B8;
    if (Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, AdapterFormat, D3DUSAGE_RENDERTARGET, D3DRTYPE_SURFACE,
                                    BackBufferFormat) != 0)
        return 0;
    PresentParameters.BackBufferFormat = BackBufferFormat;
    DepthFormat = D3DFMT_D24S8;
    HRESULT FormatResult = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, AdapterFormat, D3DUSAGE_DEPTHSTENCIL,
                                                       D3DRTYPE_SURFACE, DepthFormat);
    HRESULT MatchResult = Direct3D->CheckDepthStencilMatch(Adapter, D3DDEVTYPE_HAL, AdapterFormat, BackBufferFormat,
                                                           DepthFormat);
    if (FormatResult != 0 || MatchResult != 0) {
        DepthFormat = D3DFMT_D24X4S4;
        FormatResult = Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, AdapterFormat, D3DUSAGE_DEPTHSTENCIL,
                                                   D3DRTYPE_SURFACE, DepthFormat);
        MatchResult = Direct3D->CheckDepthStencilMatch(Adapter, D3DDEVTYPE_HAL, AdapterFormat, BackBufferFormat,
                                                       DepthFormat);
        if (FormatResult != 0 || MatchResult != 0)
            return 0;
    }
    PresentParameters.AutoDepthStencilFormat = DepthFormat;

    if (Device) {
        if (GIsEditor)
            ResetDevice(&PresentParameters);
        else
            ReleaseDevice();
    }
    if (!Device) {
        CreateDevice(&PresentParameters, (HWND)Viewport->GetWindow());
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

    if (IsVideoShown && !VideoTexture) {
        if (Direct3D->CheckDeviceFormat(Adapter, D3DDEVTYPE_HAL, AdapterFormat, D3DUSAGE_DYNAMIC, D3DRTYPE_TEXTURE,
                                        D3DFMT_X8R8G8B8) == 0)
            Device->CreateTexture(640, 480, 1, D3DUSAGE_DYNAMIC, D3DFMT_X8R8G8B8, D3DPOOL_DEFAULT, &VideoTexture, 0);
        else
            Device->CreateTexture(640, 480, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &VideoTexture, 0);
    }

    UEngine *Engine = ((UClient *)Viewport->GetOuter())->Engine;
    DWORD BlitFlags = (Fullscreen != 0) | 0x10;
    if (Engine->bMultiplayer && !Engine->bOnline)
        BlitFlags |= 0x20;
    Viewport->VirtualSlot37(BlitFlags, NewX, NewY);
    SetGamma(Viewport, 0, 0);
    if (unk_4d4f)
        ShowScreen(L"..\\Data\\Screens\\loadmenuPC.tga", 0, 0, 0);
    return 1;
}
