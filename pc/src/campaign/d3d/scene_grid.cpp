// scene_grid.cpp -- a copy of the scene on a grid whose points move
#include "../engine/viewport.h"
#include "d3d_render_device.h"
#include "shader_vectors.h"

// FD3DRenderInterface::UsesSecondTarget, here in line. The name is invented.
static __forceinline bool HasSecondTarget(FD3DRenderInterface *RI)
{
    return RI->RenDev->ShaderLevel >= 2 && RI->RenDev->ShaderLevel < 4 && RI->unk_4b0;
}

// VIEW: part of FD3DRenderInterface, to be joined with d3d/d3d_render_interface.h. The names are invented.
class FD3DGridDrawer : public FD3DRenderInterface {
public:
    void DrawSceneGrid(INT Grid, FLOAT Strength);                                           // 0x399b30
    void DistortScene(INT Grid, FLOAT Strength);
};

// Draws a copy of the scene on one of the grids. The name is invented.
void FD3DGridDrawer::DrawSceneGrid(INT Grid, FLOAT Strength)
{
    VirtualSlot75(Viewport->SizeX, Viewport->SizeY);
    IDirect3DTexture9 *Scene = RenDev->SceneCopy;
    RenDev->SetCullMode(D3DCULL_CCW, D3DCULL_CW);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    // The coordinates of the points are bytes from 0 to 63, which the shader gets as 0 to 63 / 255.
    SetVertexVector(RenDev, 0x14, D3DXVECTOR4((1.f / Viewport->SizeX + 1.f) * (2.f * 255.f / 63.f),
                                              (1.f / Viewport->SizeY + 1.f) * (2.f * 255.f / 63.f),
                                              -1.f - 1.f / Viewport->SizeX, -1.f - 1.f / Viewport->SizeY));
    SetVertexVector(RenDev, 0x15, D3DXVECTOR4(255.f / 63.f, -255.f / 63.f, 0.f, 1.f));
    SetVertexVector(RenDev, 0x16, D3DXVECTOR4(Strength, -Strength, 0.f, 0.f));
    RenDev->SetTexture(0, Scene);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->DrawGrid(Grid);
    RenDev->SetTexture(0, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
}

// FD3DRenderInterface::VirtualSlot92: draws the scene again on a grid, in its own colors. The name is invented.
void FD3DGridDrawer::DistortScene(INT Grid, FLOAT Strength)
{
    SetPixelVector(RenDev, 0, D3DXVECTOR4(1.f, 1.f, 1.f, 1.f));
    RenDev->SetVertexShader(38, 5);
    if (HasSecondTarget(this))
        RenDev->SetPixelShaderFamily(39);
    else
        RenDev->SetPlainPixelShader(46);
    DrawSceneGrid(Grid, Strength);
}
