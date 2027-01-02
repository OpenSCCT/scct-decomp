// textured_quad.cpp -- passes that add up to four textures over the whole target: the glow of a frame
#include "../lib/win32/user32.h"
#include "d3d_globals.h"
#include "textured_quad.h"

// FD3DRenderInterface::DrawTexturedQuad: adds four textures to the target. Each has a place of its own.
void FD3DQuadDrawer::DrawTexturedQuad(IDirect3DTexture9 *const *Textures, const FLOAT *Transforms)
{
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader(47, 5);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    for (DWORD i = 0; i < 4; i++)
        RenDev->SetTexture(i, Textures[i]);
    RenDev->SetVertexShaderConstants(0x14, Transforms, 4);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_WRAP);
}

// FD3DRenderInterface::DrawBlurTextures: adds the first four blur textures to the target. The name is invented.
void FD3DQuadDrawer::DrawBlurTextures()
{
    IDirect3DTexture9 *Textures[4] = { RenDev->BlurTextures[0], RenDev->BlurTextures[1], RenDev->BlurTextures[2],
                                       RenDev->BlurTextures[3] };
    FLOAT Transforms[4][4] = { { 1.f, -1.f, 0.5f / 128, 1.f + 0.5f / 128 },
                               { 1.f, -1.f, 0.5f / 64, 1.f + 0.5f / 64 },
                               { 1.f, -1.f, 0.5f / 32, 1.f + 0.5f / 32 },
                               { 1.f, -1.f, 0.5f / 16, 1.f + 0.5f / 16 } };
    DrawTexturedQuad(Textures, Transforms[0]);
}

// FD3DRenderInterface::VirtualSlot86: adds the glow of the frame at full strength. The name is invented.
void FD3DQuadDrawer::AddBlur(INT, INT)
{
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    RenDev->SetPlainPixelShader(40);
    FLOAT Weights[4][4] = { { 1.f, 1.f, 1.f, 1.f }, { 1.f, 1.f, 1.f, 1.f }, { 1.f, 1.f, 1.f, 1.f },
                            { 0.5f, 0.5f, 0.5f, 0.5f } };
    RenDev->SetPixelShaderConstants(0, Weights[0], 4);
    DrawBlurTextures();
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
}

// FD3DRenderInterface::VirtualSlot110: replaces the frame by a soft copy of itself. The name is invented.
void FD3DQuadDrawer::BlurFrame()
{
    VirtualSlot75(Viewport->SizeX, Viewport->SizeY);
    ReduceScene(Viewport->SizeX, Viewport->SizeY, 1, 1, 0, 0, true);
    if (VirtualSlot100())
        SetTargets(RenDev->SceneCopySurface, RenDev->HdrDepth);
    else
        VirtualSlot79(Viewport->SizeX, Viewport->SizeY);
    RenDev->SetPlainPixelShader(40);
    FLOAT Weights[4][4] = { { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.4f, 0.4f, 0.4f, 0.4f }, { 0.35f, 0.35f, 0.35f, 0.35f },
                            { 0.15f, 0.15f, 0.15f, 0.15f } };
    RenDev->SetPixelShaderConstants(0, Weights[0], 4);
    DrawBlurTextures();
    if (VirtualSlot100()) {
        RECT Source = { GUnk_11230370, GUnk_1123036c, Viewport->SizeX + GUnk_11230370,
                        Viewport->SizeY + GUnk_1123036c };
        RECT Target = { GUnk_11230370, GUnk_1123036c, Viewport->SizeX + GUnk_11230370,
                        Viewport->SizeY + GUnk_1123036c };
        RenDev->Device->StretchRect(RenDev->SceneCopySurface, &Source, RenDev->BackBuffer, &Target, D3DTEXF_NONE);
        VirtualSlot79(Viewport->SizeX, Viewport->SizeY);
    }
}

// FD3DRenderInterface::VirtualSlot124: draws a soft copy of the frame into the copy of the scene. The name is invented.
void FD3DQuadDrawer::BlurTo(INT Width, INT Height)
{
    ReduceScene(Viewport->SizeX, Viewport->SizeY, 1, 1, 0, 0, false);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    SetTargets(RenDev->SceneCopySurface, 0);
    SetViewport(GUnk_11230370, GUnk_1123036c, Width, Height);
    RenDev->SetPlainPixelShader(40);
    FLOAT Weights[4][4] = { { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.4f, 0.4f, 0.4f, 0.4f }, { 0.35f, 0.35f, 0.35f, 0.35f },
                            { 0.15f, 0.15f, 0.15f, 0.15f } };
    RenDev->SetPixelShaderConstants(0, Weights[0], 4);
    DrawBlurTextures();
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
}
