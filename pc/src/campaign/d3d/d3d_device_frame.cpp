// d3d_device_frame.cpp -- how the Direct3D device ends and shows a frame, and small services around it
#include "../canvas/ucanvas.h"
#include "../core/app_memory.h"
#include "../core/output_device.h"
#include "../engine/client.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "../lib/directx/ddraw7.h"
#include "../lib/win32/user32.h"
#include "d3d_screen_quad.h"

struct BINK {
    UINT Width;
    UINT Height;
    UINT Frames;
    UINT FrameNum;
};

extern "C" {
__declspec(dllimport) INT __stdcall BinkDoFrame(HBINK Video);
__declspec(dllimport) void __stdcall BinkNextFrame(HBINK Video);
__declspec(dllimport) INT __stdcall BinkWait(HBINK Video);
__declspec(dllimport) INT __stdcall BinkDX9SurfaceType(void *Surface);
__declspec(dllimport) INT __stdcall BinkCopyToBuffer(HBINK Video, void *Buffer, INT Pitch, UINT Height, UINT X, UINT Y,
                                                     UINT Flags);
HRESULT __stdcall D3DXCreateTextureFromFileW(IDirect3DDevice9 *Device, const TCHAR *Filename, IDirect3DTexture9 **Texture);
}

extern INT GFramesToSkip;       // 0x111c8b58: how many frames stay hidden, or -1; the name is invented
extern INT GUnk_112327d4;

// FD3DScreenQuad::FD3DScreenQuad: turns pixels into the places that the vertex shader wants. The name is invented.
FD3DScreenQuad::FD3DScreenQuad(UD3DRenderDevice *InRenDev, FLOAT X0, FLOAT Y0, FLOAT X1, FLOAT Y1, FLOAT U0, FLOAT V0,
                               FLOAT U1, FLOAT V1)
    : RenDev(InRenDev),
      Position(X0 * 2.f / InRenDev->TargetWidth - 1.f, 1.f - Y0 * 2.f / InRenDev->TargetHeight, 0.f, 1.f),
      Size((X1 - X0) * 2.f / InRenDev->TargetWidth, (Y1 - Y0) * -2.f / InRenDev->TargetHeight, 0.f, 0.f),
      HalfTexel(-1.f / InRenDev->TargetWidth, 1.f / InRenDev->TargetHeight, 0.f, 0.f),
      TexturePosition(U0, V0, 1.f, 1.f), TextureSize(U1 - U0, V1 - V0, 1.f, 1.f)
{
    TextureSize2 = TextureSize;
}

// FD3DScreenQuad::Draw: draws the rectangle with a pixel shader and a color. The name is invented.
void FD3DScreenQuad::Draw(INT PixelShader, FLOAT A, FLOAT R, FLOAT G, FLOAT B)
{
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    FD3DStreamSource Source(RenDev->QuadVertices, 4);
    RenDev->SetStreams(&Source, 1, RenDev->QuadIndices, 0);
    RenDev->SetVertexShader(50, 5);
    RenDev->SetVertexShaderConstants(0x43, &Position.X, 6);
    RenDev->SetPixelShader(RenDev->PlainPixelShaders[PixelShader]);
    FPlane Color(R, G, B, A);
    RenDev->SetPixelShaderConstants(0, &Color.X, 1);
    RenDev->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
}

// FD3DScreenQuad::DrawColor: draws the rectangle with its texture or in one color. The name is invented.
void FD3DScreenQuad::DrawColor(FLOAT A, bool Textured, FLOAT R, FLOAT G, FLOAT B)
{
    Draw(Textured ? (A != 1.f ? 0x2f : 0x2e) : 0x2a, A, R, G, B);
}

// UD3DRenderDevice::GetVideoMemory: the size of the video memory, rounded up to one of the usual sizes, in megabytes.
// Vtable slot 85; the name is invented.
INT UD3DRenderDevice::GetVideoMemory()
{
    IDirectDraw7 *DirectDraw = 0;
    if (DirectDrawCreateEx(0, (void **)&DirectDraw, IID_IDirectDraw7, 0) < 0)
        return 0;
    DDSCAPS2 Caps;
    memset(&Caps, 0, sizeof(Caps));
    DWORD Total = 0, Free = 0;
    DWORD LocalTotal = 0, LocalFree = 0;
    DWORD NonlocalTotal = 0, NonlocalFree = 0;
    DWORD TextureTotal = 0, TextureFree = 0;
    Caps.dwCaps = DDSCAPS_VIDEOMEMORY;
    DirectDraw->GetAvailableVidMem(&Caps, &Total, &Free);
    Caps.dwCaps = DDSCAPS_LOCALVIDMEM;
    DirectDraw->GetAvailableVidMem(&Caps, &LocalTotal, &LocalFree);
    Caps.dwCaps = DDSCAPS_NONLOCALVIDMEM;
    DirectDraw->GetAvailableVidMem(&Caps, &NonlocalTotal, &NonlocalFree);
    Caps.dwCaps = DDSCAPS_TEXTURE;
    DirectDraw->GetAvailableVidMem(&Caps, &TextureTotal, &TextureFree);
    DirectDraw->Release();
    FLOAT Megabytes = Total / 1048576.f;
    if (Megabytes <= 32.f)
        return 32;
    if (Megabytes > 32.f && Megabytes <= 64.f)
        return 64;
    if (Megabytes > 64.f && Megabytes <= 128.f)
        return 128;
    if (Megabytes > 128.f && Megabytes <= 256.f)
        return 256;
    return 512;
}

// UD3DRenderDevice::Unlock: ends the scene. It waits for the graphics card if the player wants less delay. Vtable
// slot 59; the name is from Versus.
void UD3DRenderDevice::Unlock(FRenderInterface *RI)
{
    FD3DRenderInterface *Interface = (FD3DRenderInterface *)RI;
    if (Interface->HitSize)
        *Interface->HitSize = Interface->HitCount;
    RenderInterface.Unlocked();
    if (UseDelagQueries && DelagQueries) {
        DelagQueries[DelagQuery]->Issue(D3DISSUE_END);
        DelagQuery = (DelagQuery + 1) % DelagQueryCount;
        while (DelagQueries[DelagQuery]->GetData(0, 0, D3DGETDATA_FLUSH) == 1)
            ;
    }
    Device->EndScene();
    LockedViewport = 0;
}

// UD3DRenderDevice::StartVideo: shows the video of a canvas at a place or in the middle of the screen. Vtable slot 70;
// the name is invented.
void UD3DRenderDevice::StartVideo(UCanvas *Canvas, INT PosX, INT PosY, UBOOL Centered)
{
    HBINK Video = Canvas->m_hBink;
    if (Video) {
        if (Centered) {
            PosX = Canvas->Viewport->SizeX / 2 - Video->Width / 2;
            PosY = Canvas->Viewport->SizeY / 2 - Video->Height / 2;
        }
        Canvas->m_iPosX = PosX;
        Canvas->m_iPosY = PosY;
        Canvas->m_bPlaying = 1;
    }
    IsVideoShown = true;
}

// UD3DRenderDevice::UpdateGamma: sets the gamma of the client again if it has changed. Vtable slot 33; the name is
// invented.
void UD3DRenderDevice::UpdateGamma(UViewport *Viewport)
{
    UClient *Client = (UClient *)Viewport->GetOuter();
    if (Gamma != Client->Gamma || Brightness != Client->Brightness || Contrast != Client->Contrast)
        SetGamma(Viewport, 0, 0);
}

// UD3DRenderDevice::SetAnisotropy: sets the filter of all samplers. Vtable slot 79; the name is invented.
void UD3DRenderDevice::SetAnisotropy(DWORD Level)
{
    Anisotropy = (INT)Level < (INT)MaxAnisotropy ? Level : MaxAnisotropy;
    MinFilter = Anisotropy > 1 && unk_4d69 ? D3DTEXF_ANISOTROPIC : D3DTEXF_LINEAR;
    MagFilter = Anisotropy > 1 && unk_4d6a ? D3DTEXF_ANISOTROPIC : D3DTEXF_LINEAR;
    UINT NumSamplers = MaxShaderLevel >= 2 ? 16 : 4;
    FLOAT Bias = 0.f;
    if (Anisotropy <= 1)
        Bias = -0.5f;
    for (UINT i = 0; i < NumSamplers; i++) {
        Device->SetSamplerState(i, D3DSAMP_MAXANISOTROPY, Anisotropy);
        Device->SetSamplerState(i, D3DSAMP_MIPMAPLODBIAS, *(DWORD *)&Bias);
    }
}

// UD3DRenderDevice::DrawGrid: draws a grid of 64 by 64 points. The name is invented.
void UD3DRenderDevice::DrawGrid(INT Index)
{
    if (!GIsEditor) {
        FD3DStreamSource Source(GridVertices[Index], 4);
        SetStreams(&Source, 1, GridIndices, 0);
        DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP, 0, 0x1000, 0, 0x1f40);
    }
}

// UD3DRenderDevice::GetDisplayModes: the names of all screen sizes. Vtable slot 74; the name is invented.
void UD3DRenderDevice::GetDisplayModes(TArray<FString> &Names)
{
    for (INT i = 0; i < DisplayModes.Num(); i++) {
        D3DDISPLAYMODE &Mode = DisplayModes(i);
        new (Names) FString(FString::Printf(L"%ux%u@%u", Mode.Width, Mode.Height, Mode.RefreshRate));
    }
}

// UD3DRenderDevice::FinishMenuViewports: ends the frames of both players while a menu is open. The name is invented.
void UD3DRenderDevice::FinishMenuViewports(UClient *Client)
{
    if (Client->Engine->bMenuRendering) {
        FinishViewports(Client);
        DrawStats(Client);
    }
}

// UD3DRenderDevice::NextPass: takes the next copy of each render target. The name is invented.
void UD3DRenderDevice::NextPass()
{
    if (TargetRing)
        TargetRing->Advance();
}

// UD3DRenderDevice::DrawScreenTexture: draws a texture or a color into a rectangle of the screen. The name is
// invented.
void UD3DRenderDevice::DrawScreenTexture(FLOAT X0, FLOAT Y0, FLOAT X1, FLOAT Y1, FLOAT U0, FLOAT V0, FLOAT U1, FLOAT V1,
                                         IDirect3DTexture9 *Texture, FLOAT R, FLOAT G, FLOAT B)
{
    if (Texture) {
        SetTexture(0, Texture);
        FD3DScreenQuad(this, X0, Y0, X1, Y1, U0, V0, U1, V1).DrawColor(1.f, true, R, G, B);
        SetTexture(0, 0);
    } else {
        FD3DScreenQuad(this, X0, Y0, X1, Y1, U0, V0, U1, V1).DrawColor(1.f, false, R, G, B);
    }
}

// UD3DRenderDevice::DrawQuad: draws a rectangle of the screen in one color. Vtable slot 73; the name is invented.
void UD3DRenderDevice::DrawQuad(FLOAT X0, FLOAT Y0, FLOAT X1, FLOAT Y1, FLOAT U0, FLOAT V0, FLOAT U1, FLOAT V1, FLOAT R,
                                FLOAT G, FLOAT B)
{
    FD3DScreenQuad(this, X0, Y0, X1, Y1, U0, V0, U1, V1).DrawColor(1.f, false, R, G, B);
}

// UD3DRenderDevice::VirtualSlot64: does nothing here. Vtable slot 64.
INT UD3DRenderDevice::VirtualSlot64()
{
    return 0;
}

// UD3DRenderDevice::VirtualSlot72: does nothing here. Vtable slot 72.
void UD3DRenderDevice::VirtualSlot72(INT)
{
}

// UD3DRenderDevice::VirtualSlot51: does nothing here. Vtable slot 51.
void UD3DRenderDevice::VirtualSlot51()
{
}

// UD3DRenderDevice::Present: shows the frame. Vtable slot 60; the name is from Versus.
void UD3DRenderDevice::Present(UViewport *Viewport, UBOOL Wait)
{
    if (IsFullscreen) {
        if (GFramesToSkip == -1 || Wait) {
            UClient *Client = ((UClient *)Viewport->GetOuter());
            if (Client->Engine->bMultiplayer && !Client->Engine->bOnline) {
                if (((UClient *)Viewport->GetOuter())->Engine->bMenuRendering) {
                    FinishViewports(Client);
                    DrawStats(Client);
                }
            }
            Device->Present(0, 0, 0, 0);
            NextPass();
        } else {
            GFramesToSkip--;
            if (GFramesToSkip == -1)
                GUnk_112327d4 = 0;
        }
    } else {
        HWND Window = (HWND)Viewport->GetWindow();
        RECT Rect;
        Rect.top = 0;
        Rect.left = 0;
        if (((UClient *)Viewport->GetOuter())->Engine->bMultiplayer && !((UClient *)Viewport->GetOuter())->Engine->bOnline) {
            Rect.right = ((UClient *)Viewport->GetOuter())->WindowedViewportX;
            Rect.bottom = ((UClient *)Viewport->GetOuter())->WindowedViewportY;
        } else {
            Rect.right = Viewport->SizeX;
            Rect.bottom = Viewport->SizeY;
        }
        if (GFramesToSkip == -1) {
            if (((UClient *)Viewport->GetOuter())->Engine->bMultiplayer && !((UClient *)Viewport->GetOuter())->Engine->bOnline)
                FinishMenuViewports(((UClient *)Viewport->GetOuter()));
            if (GIsEditor) {
                Device->Present(&Rect, &Rect, Window, 0);
                NextPass();
            } else {
                Device->Present(0, 0, Window, 0);
                NextPass();
            }
        } else {
            GFramesToSkip--;
            if (GFramesToSkip == -1)
                GUnk_112327d4 = 0;
        }
    }
    BackBuffer->Release();
    Device->GetRenderTarget(0, &BackBuffer);
    DefaultTarget = BackBuffer;
}

// UD3DRenderDevice::ShowScreen: shows a picture from a file at once. Vtable slot 65; the name is invented.
bool UD3DRenderDevice::ShowScreen(const TCHAR *Filename, INT, INT, INT)
{
    IDirect3DTexture9 *Texture = 0;
    if (D3DXCreateTextureFromFileW(Device, Filename, &Texture) >= 0) {
        for (INT i = 0; i < NumTargetSets; i++) {
            Device->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL, 0xffffffff, 1.f, 0);
            Device->BeginScene();
            DrawScreenTexture(-2.f, -2.f, TargetWidth + 2, TargetHeight + 2, 0.f, 0.f, 1.f, 1.f, Texture, 1.f, 1.f, 1.f);
            Device->EndScene();
            Device->Present(0, 0, 0, 0);
        }
        if (Texture)
            Texture->Release();
    }
    return false;
}

// UD3DRenderDevice::ForgetRenderTarget: takes a texture out of the ring of render targets. The name is invented.
void UD3DRenderDevice::ForgetRenderTarget(IDirect3DTexture9 **Texture)
{
    if (TargetRing)
        TargetRing->Forget(Texture);
}

// UD3DRenderDevice::RememberRenderTarget: puts a texture into the ring of render targets. The name is invented.
void UD3DRenderDevice::RememberRenderTarget(IDirect3DTexture9 **Texture, IDirect3DSurface9 **Surface)
{
    if (TargetRing)
        TargetRing->Add(Texture, Surface);
}

// UD3DRenderDevice::Exit: gives everything back to Direct3D. Vtable slot 27; the name is from Versus.
void UD3DRenderDevice::Exit()
{
    if (Device) {
        ReleaseResources();
        if (Device) {
            Device->Release();
            Device = 0;
        }
    }
}
