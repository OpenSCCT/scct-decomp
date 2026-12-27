// d3d_unlit_material.cpp -- how the Direct3D interface draws the unlit material
#include "../materials/color_conversion.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

// FD3DRenderInterface::SetMaterial: draws an unlit material, which can still ask for the lights that need no normal.
void FD3DRenderInterface::SetMaterial(USCX_unlit_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *Device = RenDev;
    INT Side = Pass->unk_10;
    Device->SetRenderState(D3DSI_CullMode, Device->RenderInterface.bMirrored ? GMirroredCullModes[Side] : GCullModes[Side]);
    Device->SetTexture(0, GetTexture(Material->Base ? Material->Base : GetSharedTexture(1))->Texture);
    Device->SetTextureTransform(0, Material->BaseTransform);
    Device->SetChosenFilters(0);

    bool Blends = false;
    switch (Material->BlendingMode) {
    case 1:
        Device->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        Device->SetRenderState(D3DSI_SrcBlend, D3DBLEND_SRCALPHA);
        Device->SetRenderState(D3DSI_DestBlend, D3DBLEND_INVSRCALPHA);
        Device->SetRenderState(D3DSI_ZWriteEnable, 0);
        Blends = true;
        break;
    case 2:
        Device->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        Device->SetRenderState(D3DSI_SrcBlend, D3DBLEND_SRCALPHA);
        Device->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        Device->SetRenderState(D3DSI_ZWriteEnable, 0);
        Blends = true;
        break;
    }

    FPlane Diffuse = FGetHSV(Material->Hue, Material->Saturation, Material->Brightness);
    D3DXVECTOR4 Color;
    Color.x = Diffuse.X;
    Color.y = Diffuse.Y;
    Color.z = Diffuse.Z;
    Color.w = Material->Alpha * (1.f / 255.f);
    if (VirtualSlot100()) {
        if (!Material->BlendingMode) {
            Color.w = 0.f;
        } else if (UsesSecondTarget()) {
            if (!Blends) {
                Device->SetRenderState(D3DSI_AlphaBlendEnable, 1);
                Device->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
                Device->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
            }
            Device->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
            Device->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
            Device->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
        } else {
            Device->SetRenderState(D3DSI_ColorWriteEnable, 7);
        }
    }

    switch (Material->LightingMode) {
    default:
        Device->SetVertexShader(35, Pass->Kind);
        if (UsesSecondTarget())
            Device->SetPixelShaderFamily(39);
        else
            Device->SetPlainPixelShader(46);
        SetPixelVector(Device, 0, Color);
        Pass->Draw(this);
        break;
    case 1: {
        FD3DLightPasses Options;
        Options.unk_0 = 0x32;
        Options.Diffuse = Color;
        SetVector(Options.unk_14, 0.f, 0.f, 0.f, 0.f);
        Options.unk_24 = true;
        Options.Drawn = true;
        Options.BackLight = 0.f;
        Options.BackLightScale = 0.f;
        Options.unk_30 = false;
        Options.unk_31 = false;
        DrawLightPasses(this, Pass, Options);
        break;
    }
    }
    DrawFogPass(this, Pass);

    Device->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    Device->SetRenderState(D3DSI_ZWriteEnable, 1);
    Device->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    if (VirtualSlot100() && Material->BlendingMode) {
        if (UsesSecondTarget())
            Device->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
        else
            Device->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    }
    Device->ResetFilters(0);
    if (Material->BaseTransform)
        Device->ResetTextureTransform(0);
}
