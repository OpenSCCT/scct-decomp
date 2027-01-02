// decal_shader.cpp -- how the Direct3D interface draws decals
#include "../math/core_math.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

// What is outside the picture of a decal: the grey that changes nothing. The name is invented.
static __forceinline void SetDecalBorder(UD3DRenderDevice *RenDev, INT Stage)
{
    RenDev->SetSamplerState(Stage, D3DSI_AddressU, D3DTADDRESS_BORDER);
    RenDev->SetSamplerState(Stage, D3DSI_AddressV, D3DTADDRESS_BORDER);
    RenDev->SetSamplerState(Stage, D3DSI_AddressW, D3DTADDRESS_BORDER);
    RenDev->SetSamplerState(Stage, D3DSI_BorderColor, 0x808080);
}

// Puts a stage back to what the other materials expect. The name is invented.
static __forceinline void ResetBorder(UD3DRenderDevice *RenDev, INT Stage, DWORD Address)
{
    RenDev->SetSamplerState(Stage, D3DSI_AddressU, Address);
    RenDev->SetSamplerState(Stage, D3DSI_AddressV, Address);
    RenDev->SetSamplerState(Stage, D3DSI_AddressW, Address);
    RenDev->SetSamplerState(Stage, D3DSI_BorderColor, 0);
}

// DrawDecals: draws up to four decals at once. Each of them is one channel of a texture, and the
// shader multiplies them all. Nobody calls the function: its body stands once more in the method
// below, hence __forceinline. The name is invented.
extern __forceinline void DrawDecals(FD3DRenderInterface *RI, USCX_decal_material *Material,
                                     FMaterialPass *Pass)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    RenDev->SetVertexShader(94, Pass->Kind);

    TShaderConstants<0, 5> Colors;
    INT Index;
    for (Index = 0; Index < 4; Index++) {
        if (!Material->decalsTexture[Index])
            break;
        UTexture *Texture = Material->decalsTexture[Index];
        FLOAT Fade = Material->decalsFadeOut[Index];
        DWORD Channel = 0xff << (Material->channelSelector[Index] * 8);
        SetVector(Colors[Index], (Channel & 0xff) * Fade * (1.f / 255.f),
                  (Channel >> 8 & 0xff) * Fade * (1.f / 255.f),
                  (Channel >> 16 & 0xff) * Fade * (1.f / 255.f), 0.5f);
        RenDev->SetTexture(Index, RI->GetTexture(Texture)->VolumeTexture);
    }

    // The shaders take two decals or four.
    INT Count = Index > 2 ? 4 : 2;
    if (RI->UsesSecondTarget()) {
        if (Index <= 2)
            RenDev->SetPixelShaderFamily(9);
        else
            RenDev->SetPixelShaderFamily(10);
    } else {
        if (Index <= 2)
            RenDev->SetPlainPixelShader(72);
        else
            RenDev->SetPlainPixelShader(71);
    }
    FLOAT Scale = Count == 2 ? appSqrt(0.5) : appSqrt(appSqrt(0.5));
    SetVector(Colors[Count], Scale * 0.5f, Scale * 0.5f, Scale * 0.5f, Scale);
    for (INT i = Index; i < Count; i++)
        SetVector(Colors[i], 0.f, 0.f, 0.f, 0.5f);
    RenDev->SetPixelShaderConstants(0, &Colors[0].x, Count + 1);
    for (; Index < Count; Index++)
        RenDev->SetTexture(Index, RI->GetTexture(RI->GetSharedTexture(12))->Texture);

    if (Material->TestPunchThrough)
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_EQUAL);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    SetDecalBorder(RenDev, 0);
    SetDecalBorder(RenDev, 1);
    if (Count > 2) {
        SetDecalBorder(RenDev, 2);
        SetDecalBorder(RenDev, 3);
    }
    RenDev->SetRenderState(D3DSI_AlphaRef, 0);
    RenDev->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATER);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_DESTCOLOR);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_SRCCOLOR);

    if (RI->State.FogEnabled) {
        FLOAT FogScale = 0.f;
        FLOAT FogOffset = 1.f;
        if (RI->State.FogEnd - RI->State.FogStart > 0.f) {
            FogScale = 1.f / (RI->State.FogEnd - RI->State.FogStart);
            FogOffset = -(FogScale * RI->State.FogStart);
        }
        RenDev->SetVertexShaderConstant(0x21, FogScale, FogOffset, 0.f, 0.f);
        const FMatrix &World = RI->State.Transforms[0];
        const FMatrix &View = RI->State.Transforms[2];
        FLOAT X = View.M[0][2];
        FLOAT Y = View.M[1][2];
        FLOAT Z = View.M[2][2];
        FLOAT W = View.M[3][2];
        // The depth of a point in the view
        RenDev->SetVertexShaderConstant(
            0x22, World.M[0][0] * X + World.M[0][1] * Y + World.M[0][2] * Z + World.M[0][3] * W,
            World.M[1][0] * X + World.M[1][1] * Y + World.M[1][2] * Z + World.M[1][3] * W,
            World.M[2][0] * X + World.M[2][1] * Y + World.M[2][2] * Z + World.M[2][3] * W,
            World.M[3][0] * X + World.M[3][1] * Y + World.M[3][2] * Z + World.M[3][3] * W);
        RenDev->SetVertexShaderConstant(0x23, 0.5f, 0.5f, 0.5f, RI->State.unk_16c * (1.f / 255.f));
    } else {
        RenDev->SetVertexShaderConstant(0x21, 0.f, 0.f, 0.f, 0.f);
        RenDev->SetVertexShaderConstant(0x22, 0.f, 0.f, 0.f, 0.f);
        RenDev->SetVertexShaderConstant(0x23, 0.f, 0.f, 0.f, 0.f);
    }

    if (RI->VirtualSlot100()) {
        if (RI->UsesSecondTarget()) {
            RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
            RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
        } else {
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
        }
    }
    Pass->Draw(RI);
    if (RI->VirtualSlot100()) {
        if (RI->UsesSecondTarget())
            RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
        else
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    }

    if (Material->TestPunchThrough)
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    ResetBorder(RenDev, 0, D3DTADDRESS_WRAP);
    ResetBorder(RenDev, 1, D3DTADDRESS_WRAP);
    if (Count > 2) {
        ResetBorder(RenDev, 2, D3DTADDRESS_WRAP);
        ResetBorder(RenDev, 3, D3DTADDRESS_CLAMP);
    }
    RenDev->SetRenderState(D3DSI_AlphaTestEnable, 0);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
}

// FD3DRenderInterface::SetMaterial: draws decals with their material (slot 37 of the table
// 0x11110d98).
void FD3DRenderInterface::SetMaterial(USCX_decal_material *Material, FMaterialPass *Pass)
{
    DrawDecals(this, Material, Pass);
}
