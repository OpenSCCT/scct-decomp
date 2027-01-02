// reflection_material.cpp -- how the Direct3D interface draws a surface that reflects the scene
#include "../materials/color_conversion.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

void DrawReflectionLights(FD3DRenderInterface *RI, USCX_reflection_material *Material,
                          FMaterialPass *Pass);                         // 0x3b5070

// The constants that all passes of a surface have. The name is invented.
static inline const FSurfaceConstants *GetConstants(const FMaterialPass *Pass)
{
    return (const FSurfaceConstants *)Pass->Constants;
}

// DrawReflectionBase: draws a reflecting surface with its textures and its lightmap. The name is
// invented.
void DrawReflectionBase(FD3DRenderInterface *RI, USCX_reflection_material *Material,
                        FMaterialPass *Pass)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    RenDev->SetTexture(0, RI->GetTexture(Material->Base ? Material->Base
                                                        : RI->GetSharedTexture(1))->Texture);
    RenDev->SetTexture(
        1, RI->GetTexture(!Material->Dirt ? RI->GetSharedTexture(0)
                          : Material->CleanMask ? Material->CleanMask
                                                : RI->GetSharedTexture(11))->Texture);
    RenDev->SetTexture(2, RI->GetTexture(Material->Dirt ? Material->Dirt
                                                        : RI->GetSharedTexture(0))->Texture);
    FBaseTexture *Lightmap = GetConstants(Pass)->unk_14;
    RenDev->SetTexture(3, (Lightmap ? RI->CacheTexture(Lightmap)
                                    : RI->GetTexture(RI->GetSharedTexture(0)))->Texture);
    UTexTransform *Transform = Material->CleanMaskTransform;
    if (Transform) {
        Transform->Update(RenDev->RenderInterface.Viewport->LevelTime);
        RenDev->SetTextureTransform(1, Transform->m_transform);
    }
    RenDev->SetChosenFilters(0);
    RenDev->SetChosenFilters(1);
    RenDev->SetChosenFilters(2);
    RenDev->SetVertexShader(77, Pass->Kind);
    if (RI->UsesSecondTarget())
        RenDev->SetPixelShaderFamily(11);
    else
        RenDev->SetPlainPixelShader(20);

    FPlane Diffuse = FGetHSV(Material->DiffuseHue, Material->DiffuseSaturation,
                             Material->DiffuseBrightness);
    RenDev->SetPixelShaderConstant(0, Diffuse.X, Diffuse.Y, Diffuse.Z,
                                   Material->Reflectivity * (1.f / 255.f));
    Pass->Draw(RI);

    RenDev->ResetFilters(0);
    RenDev->ResetFilters(1);
    RenDev->ResetFilters(2);
    if (Material->CleanMaskTransform)
        RenDev->SetTextureTransform(1, GIdentityTransform);
}

// FD3DRenderInterface::SetMaterial: draws a reflecting surface. The kind of the pass tells which
// step of the reflection it is (slot 30 of the table 0x11110d98).
void FD3DRenderInterface::SetMaterial(USCX_reflection_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *RenDev = this->RenDev;
    switch (PassKind) {
    case 9:
        // Marks the surface in the stencil buffer, then clears the depth behind it.
        SetStencilMode(7);
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
        if (UsesSecondTarget()) {
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ZERO);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        } else {
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0);
        }
        RenDev->SetVertexShader(35, Pass->Kind);
        RenDev->SetPlainPixelShader(42);
        Pass->Draw(this);
        SetStencilMode(8);
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_ALWAYS);
        RenDev->SetVertexShader(32, Pass->Kind);
        Pass->Draw(this);
        if (UsesSecondTarget()) {
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
            RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
        } else {
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
        }
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
        break;
    case 10:
        // Lays the surface over the reflection.
        SetStencilMode(9);
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_ALWAYS);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_SRCALPHA);
        DrawReflectionBase(this, Material, Pass);
        SetStencilMode(10);
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
        DrawReflectionLights(this, Material, Pass);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
        if (VirtualSlot100()) {
            RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
            if (UsesSecondTarget()) {
                RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
                RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ZERO);
                RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
                RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
                RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ONE);
                RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ZERO);
            } else {
                RenDev->SetRenderState(D3DSI_ColorWriteEnable, 8);
            }
            RenDev->SetVertexShader(35, Pass->Kind);
            if (UsesSecondTarget()) {
                RenDev->SetPixelShaderFamily(36);
                D3DXVECTOR4 Alpha;
                SetVector(Alpha, 0.f, 0.f, 0.f, 0.f);
                RenDev->SetPixelShaderConstants(1, &Alpha.x, 1);
            } else {
                RenDev->SetPlainPixelShader(42);
            }
            D3DXVECTOR4 Color;
            SetVector(Color, 0.f, 0.f, 0.f, 0.f);
            RenDev->SetPixelShaderConstants(0, &Color.x, 1);
            Pass->Draw(this);
            RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
            if (UsesSecondTarget()) {
                RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
                RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_SRCALPHA);
                RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
                RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
            } else {
                RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
            }
        }
        break;
    default:
        // A reflecting surface inside a reflection of the same zone stays out.
        // guess: 0x46c, a zone as well
        if (*(INT *)&unk_44c[0x20] == Pass->unk_14)
            break;
        RenDev->SetCullMode(D3DCULL_CCW, D3DCULL_CW);
        DrawReflectionBase(this, Material, Pass);
        break;
    }
}
