// canvas_shaders.cpp -- how the Direct3D interface draws the materials of the canvas and the menus
#include "../render/surface_constants.h"
#include "d3d_material_passes.h"
#include "d3d_render_device.h"
#include "shader_vectors.h"

// FD3DRenderInterface::SetMaterial: draws with a canvas material (slot 40 of the table 0x11110d98).
void FD3DRenderInterface::SetMaterial(USCX_canvas_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *Device = RenDev;
    Device->SetVertexShader(12, 9);
    if (UsesSecondTarget())
        RenDev->SetPixelShaderFamily(42);
    else
        RenDev->SetPlainPixelShader(49);
    Device->SetTexture(
        0, GetTexture(Material->Base ? Material->Base : GetSharedTexture(1))->Texture);
    Device->SetRenderState(D3DSI_StencilEnable, 0);
    Device->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    if (!Material->ZWrite)
        Device->SetRenderState(D3DSI_ZWriteEnable, 0);
    if (!Material->ZTest)
        Device->SetRenderState(D3DSI_ZFunc, D3DCMP_ALWAYS);
    if (Material->AlphaTest) {
        Device->SetRenderState(D3DSI_AlphaTestEnable, 1);
        Device->SetRenderState(D3DSI_AlphaRef, Material->AlphaRef);
        Device->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATER);
    }

    bool SetsMask = false;
    switch (Material->m_eMaksMode) {
    case eMaskMode_Set:
        if (UsesSecondTarget())
            Device->SetRenderState(D3DSI_ColorWriteEnable, 0);
        else
            SetsMask = true;
        Device->SetRenderState(D3DSI_ZWriteEnable, 1);
        break;
    case eMaskMode_None:
    case eMaskMode_Use:
        Device->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
        break;
    }

    FLOAT Scale = 1.f;
    INT SrcBlend = D3DBLEND_ONE;
    INT DestBlend = D3DBLEND_ONE;
    if (Material->m_eColorOp == eColorOP_Modulate2X)
        Scale = 2.f;
    else if (Material->m_eColorOp == eColorOP_Modulate4X)
        Scale = 4.f;
    D3DXVECTOR4 Scales(Scale, Scale, Scale, Scale);
    Device->SetVertexShaderConstants(0x18, &Scales.x, 1);

    bool Blends;
    switch (Material->GetBlendingMode()) {
    case 1:
        Blends = true;
        SrcBlend = D3DBLEND_SRCALPHA;
        DestBlend = D3DBLEND_INVSRCALPHA;
        break;
    case 2:
        Blends = true;
        SrcBlend = D3DBLEND_ONE;
        DestBlend = D3DBLEND_ONE;
        break;
    case 3:
        Blends = true;
        SrcBlend = D3DBLEND_DESTCOLOR;
        DestBlend = D3DBLEND_SRCCOLOR;
        break;
    case 4:
        Blends = true;
        SrcBlend = D3DBLEND_ZERO;
        DestBlend = D3DBLEND_INVSRCCOLOR;
        break;
    case 5:
        Blends = true;
        SrcBlend = D3DBLEND_ONE;
        DestBlend = D3DBLEND_INVSRCCOLOR;
        break;
    case 6:
        Blends = true;
        SrcBlend = D3DBLEND_INVDESTCOLOR;
        DestBlend = D3DBLEND_INVSRCCOLOR;
        break;
    case 7:
        Blends = true;
        SrcBlend = D3DBLEND_ZERO;
        DestBlend = D3DBLEND_SRCCOLOR;
        break;
    case 8:
        Blends = true;
        SrcBlend = D3DBLEND_SRCCOLOR;
        DestBlend = D3DBLEND_INVSRCCOLOR;
        break;
    case 9:
        Blends = true;
        SrcBlend = D3DBLEND_ONE;
        DestBlend = D3DBLEND_ZERO;
        break;
    case 10:
        Blends = true;
        SrcBlend = D3DBLEND_INVSRCCOLOR;
        DestBlend = D3DBLEND_INVSRCCOLOR;
        break;
    case 11:
        Blends = true;
        SrcBlend = D3DBLEND_DESTCOLOR;
        DestBlend = D3DBLEND_ONE;
        break;
    case 12:
        Blends = true;
        SrcBlend = D3DBLEND_ZERO;
        DestBlend = D3DBLEND_INVSRCALPHA;
        break;
    default:
        Blends = false;
        break;
    }
    if (SetsMask) {
        Blends = true;
        SrcBlend = D3DBLEND_ZERO;
        DestBlend = D3DBLEND_ONE;
    }
    if (Blends) {
        Device->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        Device->SetRenderState(D3DSI_SrcBlend, SrcBlend);
        Device->SetRenderState(D3DSI_DestBlend, DestBlend);
    }
    Pass->Draw(this);

    if (Blends)
        Device->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    if (!Material->ZWrite)
        Device->SetRenderState(D3DSI_ZWriteEnable, 1);
    if (!Material->ZTest)
        Device->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
    if (Material->AlphaTest)
        Device->SetRenderState(D3DSI_AlphaTestEnable, 0);
    Device->SetRenderState(D3DSI_CullMode, D3DCULL_CW);
    Device->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    Device->SetRenderState(D3DSI_StencilEnable, 1);
}

// FD3DRenderInterface::SetMaterial: draws the quads that wait for a gui material (slot 33).
void FD3DRenderInterface::SetMaterial(USCX_gui_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *Device = RenDev;
    Device->SetQuadStreams();
    Device->SetVertexShader(40, 5);
    if (UsesSecondTarget())
        RenDev->SetPixelShaderFamily(42);
    else
        RenDev->SetPlainPixelShader(49);
    Device->SetTexture(
        0, GetTexture(Material->Base ? Material->Base : GetSharedTexture(21))->Texture);
    if (Material->UVAddressClamp) {
        Device->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
        Device->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    }
    SetVertexVector(Device, 0x14, D3DXVECTOR4(768.f, 0.f, 0.f, 0.f));
    Device->SetVertexShaderConstants(0x15, Material->TransformPos.M[0], 1);
    SetVertexVector(Device, 0x16, D3DXVECTOR4(Material->Pivot.X, Material->Pivot.Y, 0.f, 0.f));
    Device->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    Device->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    Device->SetRenderState(D3DSI_ZEnable, 0);
    Device->SetRenderState(D3DSI_StencilEnable, 0);

    INT SrcBlend = D3DBLEND_SRCALPHA;
    INT DestBlend = D3DBLEND_INVSRCALPHA;
    switch (Material->BlendingMode) {
    case 2:
        SrcBlend = D3DBLEND_ONE;
        DestBlend = D3DBLEND_ONE;
        break;
    case 3:
        SrcBlend = D3DBLEND_DESTCOLOR;
        DestBlend = D3DBLEND_SRCCOLOR;
        break;
    case 11:
        SrcBlend = D3DBLEND_DESTCOLOR;
        DestBlend = D3DBLEND_ONE;
        break;
    }
    Device->SetRenderState(D3DSI_SrcBlend, SrcBlend);
    Device->SetRenderState(D3DSI_DestBlend, DestBlend);

    const D3DXVECTOR4 *Constants = QuadConstants;
    UINT Left = QuadCount;
    while (Left) {
        UINT Count = Left < 24 ? Left : 24;
        Device->SetVertexShaderConstants(0x18, &Constants->x, Count * 3);
        Device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, Count * 4, 0, Count * 2);
        Constants += Count * 3;
        Left -= Count;
    }

    if (Material->UVAddressClamp) {
        Device->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
        Device->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    }
    Device->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    Device->SetRenderState(D3DSI_ZEnable, 1);
    Device->SetRenderState(D3DSI_StencilEnable, 1);
    Device->SetRenderState(D3DSI_CullMode, D3DCULL_CW);
}
