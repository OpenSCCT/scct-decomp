// rain_material.cpp -- how the Direct3D interface draws the rain
#include "../materials/color_conversion.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

// FD3DRenderInterface::SetMaterial: draws falling rain, which adds its light to what lies behind it
// (slot 31 of the table 0x11110d98).
void FD3DRenderInterface::SetMaterial(USCX_rain_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *RenDev = this->RenDev;
    if (!Pass->Kind) {
        VirtualSlot50((INT)Pass, 0);
        return;
    }
    INT Side = Pass->unk_10;
    RenDev->SetRenderState(D3DSI_CullMode, RenDev->RenderInterface.bMirrored
                                               ? GMirroredCullModes[Side]
                                               : GCullModes[Side]);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    IDirect3DTexture9 *Base = GetTexture(Material->Base ? Material->Base
                                                        : GetSharedTexture(1))->Texture;
    IDirect3DTexture9 *Light;
    if (!VirtualSlot84())
        Light = GetTexture(GetSharedTexture(0))->Texture;
    else
        Light = RenDev->unk_4c0c;
    RenDev->SetTexture(0, Base);
    RenDev->SetTexture(1, Light);
    UTexTransform *Transform = Material->BaseTransform;
    if (Transform) {
        Transform->Update(RenDev->RenderInterface.Viewport->LevelTime);
        RenDev->SetTextureTransform(0, Transform->m_transform);
    }
    RenDev->SetChosenFilters(0);
    RenDev->SetStageState(1, D3DSI_TextureTransformFlags, D3DTTFF_PROJECTED);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
    if (UsesSecondTarget()) {
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
    } else {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    }
    RenDev->SetVertexShader(49, Pass->Kind);
    if (UsesSecondTarget())
        RenDev->SetPixelShaderFamily(27);
    else
        RenDev->SetPlainPixelShader(35);
    RenDev->SetPixelShaderConstant(0, 1.f, 1.f, 1.f, 1.f);

    TShaderConstants<0x14, 8> Constants;
    FPlane Color = FGetHSV(Material->DiffuseHue, Material->DiffuseSaturation,
                           Material->DiffuseBrightness);
    SetVector(Constants[0x14], Color.X * 0.25f, Color.Y * 0.25f, Color.Z * 0.25f,
              Material->Alpha * (1.f / 255.f));
    Color = FGetHSV(Material->AmbientHue, Material->AmbientSaturation,
                    Material->AmbientBrightness);
    SetVector(Constants[0x15], Color.X * 0.25f, Color.Y * 0.25f, Color.Z * 0.25f, 0.f);
    SetVector(Constants[0x16], 1.f, -1.f, 0.f, 0.f);
    if (State.FogEnabled) {
        FLOAT Scale = 0.f;
        FLOAT Offset = 1.f;
        if (State.FogEnd - State.FogStart > 0.f) {
            Scale = 1.f / (State.FogEnd - State.FogStart);
            Offset = Scale * State.FogEnd;
        }
        SetVector(Constants[0x1a], -Scale, Offset, 0.f, 0.f);
        const FMatrix &World = State.Transforms[0];
        const FMatrix &View = State.Transforms[2];
        FLOAT X = View.M[0][2];
        FLOAT Y = View.M[1][2];
        FLOAT Z = View.M[2][2];
        FLOAT W = View.M[3][2];
        // The depth of a point in the view
        SetVector(Constants[0x1b],
                  World.M[0][0] * X + World.M[0][1] * Y + World.M[0][2] * Z + World.M[0][3] * W,
                  World.M[1][0] * X + World.M[1][1] * Y + World.M[1][2] * Z + World.M[1][3] * W,
                  World.M[2][0] * X + World.M[2][1] * Y + World.M[2][2] * Z + World.M[2][3] * W,
                  World.M[3][0] * X + World.M[3][1] * Y + World.M[3][2] * Z + World.M[3][3] * W);
    } else {
        SetVector(Constants[0x1a], 0.f, 1.f, 0.f, 0.f);
        SetVector(Constants[0x1b], 0.f, 0.f, 0.f, 0.f);
    }
    RenDev->SetVertexShaderConstants(0x14, Constants.Values[0], Constants.GetCount());
    Pass->Draw(this);

    RenDev->ResetFilters(0);
    if (Material->BaseTransform)
        RenDev->SetTextureTransform(0, GIdentityTransform);
    RenDev->SetStageState(1, D3DSI_TextureTransformFlags, D3DTTFF_DISABLE);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    if (UsesSecondTarget())
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
    else
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
}
