// frame_passes.cpp -- passes over the whole viewport that are not part of a material
#include "../lib/win32/user32.h"
#include "d3d_globals.h"
#include "d3d_render_device.h"
#include "shader_vectors.h"

// VIEW: part of UD3DRenderDevice, to be joined with d3d/d3d_render_device.h. The name is invented.
class UD3DRenderDeviceFrame : public UD3DRenderDevice {
public:
    void DrawOverlay(IDirect3DTexture9 *Texture, FLOAT Strength, INT Mode);                 // 0x384f80
};

// FD3DRenderInterface::UsesSecondTarget, here in line. The name is invented.
static __forceinline bool HasSecondTarget(FD3DRenderInterface *RI)
{
    return RI->RenDev->ShaderLevel >= 2 && RI->RenDev->ShaderLevel < 4 && RI->unk_4b0;
}

// VIEW: part of FD3DRenderInterface, to be joined with d3d/d3d_render_interface.h. The names are invented.
class FD3DFrameDrawer : public FD3DRenderInterface {
public:
    void ClearStencil(FLOAT Depth, bool UseStencil);
    void DrawFrameOverlay(INT UseTexture, FLOAT Strength, INT Mode);
};

// FD3DRenderInterface::VirtualSlot6: writes one depth into the whole viewport and leaves the colors alone. The name is
// invented.
void FD3DFrameDrawer::ClearStencil(FLOAT Depth, bool UseStencil)
{
    UD3DRenderDevice *RenDev = this->RenDev;
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader(43, 5);
    RenDev->SetPlainPixelShader(42);
    if (HasSecondTarget(this)) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
    } else {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0);
    }
    RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_ALWAYS);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    if (!UseStencil)
        RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    SetVertexVector(RenDev, 0x5f, D3DXVECTOR4(0.f, 0.f, Depth, 1.f));
    SetVertexVector(RenDev, 0x14, D3DXVECTOR4(1.f, 1.f, 0.f, 0.f));
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
    if (HasSecondTarget(this)) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
    } else {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 15);
    }
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_CW);
    if (!UseStencil)
        RenDev->SetRenderState(D3DSI_StencilEnable, 1);
}

// FD3DRenderInterface::VirtualSlot94: draws an effect over the frame with a copy of it that is 640 by 480 pixels large.
// The name is invented.
void FD3DFrameDrawer::DrawFrameOverlay(INT UseTexture, FLOAT Strength, INT Mode)
{
    FLOAT ScaleX = 640.f / RenDev->TargetWidth;
    FLOAT ScaleY = 480.f / RenDev->TargetHeight;
    RECT Source = { GUnk_11230370, GUnk_1123036c, Viewport->SizeX + GUnk_11230370, Viewport->SizeY + GUnk_1123036c };
    RECT Target = { (LONG)(Source.left * ScaleX), (LONG)(Source.top * ScaleY), (LONG)(Source.right * ScaleX),
                    (LONG)(Source.bottom * ScaleY) };
    if (1.f == Strength) {
        RenDev->DrawQuad(0.f, 0.f, (FLOAT)RenDev->TargetWidth, (FLOAT)RenDev->TargetHeight, 0.f, 0.f, 0.f, 0.f, 1.f, 1.f,
                         1.f);
        RenDev->Device->StretchRect(RenDev->BackBuffer, &Source, RenDev->unk_4c44, &Target, D3DTEXF_NONE);
    }
    IDirect3DTexture9 *Texture = RenDev->unk_4c40;
    ((UD3DRenderDeviceFrame *)RenDev)->DrawOverlay(UseTexture ? Texture : 0, Strength, Mode);
    RenDev->Device->StretchRect(RenDev->BackBuffer, &Source, RenDev->unk_4c44, &Target, D3DTEXF_NONE);
}
