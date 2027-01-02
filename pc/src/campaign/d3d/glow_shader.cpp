// glow_shader.cpp -- how the Direct3D interface draws the glow material
#include "../actor/controllers.h"
#include "../lib/d3dx/math_functions.h"
#include "../materials/color_conversion.h"
#include "../math/crt_sqrt.h"
#include "glass_shader_views.h"

// VIEW: part of D3DXMATRIX, to be joined with lib/d3dx/math_types.h. The name is invented.
struct FD3DMatrix : public D3DXMATRIX {
    FD3DMatrix() {}
    // FD3DMatrix::FD3DMatrix: takes the sixteen numbers of a matrix, one row after the other. Retail keeps
    // it as a function of its own (0x1bd140), which the glow material calls. Class and name are invented.
    FD3DMatrix(FLOAT M00, FLOAT M01, FLOAT M02, FLOAT M03,
               FLOAT M10, FLOAT M11, FLOAT M12, FLOAT M13,
               FLOAT M20, FLOAT M21, FLOAT M22, FLOAT M23,
               FLOAT M30, FLOAT M31, FLOAT M32, FLOAT M33)
    {
        m[0][0] = M00;
        m[0][1] = M01;
        m[0][2] = M02;
        m[0][3] = M03;
        m[1][0] = M10;
        m[1][1] = M11;
        m[1][2] = M12;
        m[1][3] = M13;
        m[2][0] = M20;
        m[2][1] = M21;
        m[2][2] = M22;
        m[2][3] = M23;
        m[3][0] = M30;
        m[3][1] = M31;
        m[3][2] = M32;
        m[3][3] = M33;
    }
};

// Hands one color to the vertex shader. The name is invented.
static __forceinline void SetVertexColor(UD3DRenderDevice *RenDev, UINT Register,
                                         const FPlane &Color)
{
    RenDev->SetVertexShaderConstants(Register, &Color.X, 1);
}

// The device's copy of a bitmap. The editor asks each time. The name is invented.
static __forceinline FD3DTexture *GetDeviceTexture(FD3DRenderInterface *RI,
                                                  UBitmapMaterial *Texture)
{
    if (!GIsEditor && Texture->LastCachedFrame == RI->ResourceRevision)
        return (FD3DTexture *)Texture->Resource;
    return RI->CacheTexture(Texture);
}

// Puts the coordinates of a texture back. The name is invented.
static __forceinline void RestoreTextureTransform(UD3DRenderDevice *RenDev, INT Index)
{
    RenDev->SetTextureTransform(Index, GIdentityTransform);
}

// Gives a flat texture to the device. The name is invented.
static __forceinline void SetFlatTexture(UD3DRenderDevice *RenDev, INT Stage, FD3DTexture *Texture)
{
    RenDev->SetTexture(Stage, Texture->Texture);
}

// FD3DRenderInterface::SetMaterial: draws the glow over the picture, or only the plain color in the
// pass that draws the base.
void FD3DRenderInterface::SetMaterial(USCX_glow_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *Device = RenDev;
    if ((PassKind == 0xb && !bMirrored) || PassType == 2) {
        if (UsesSecondTarget()) {
            Device->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
            Device->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
            Device->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
        } else {
            Device->SetRenderState(D3DSI_ColorWriteEnable, 7);
        }
        INT PixelShader = 48;
        if (Material->Base) {
            SetFlatTexture(Device, 0, GetDeviceTexture(this, Material->Base));
            UpdateTextureTransform(Device, 0, Material->GlowTransform);
            PixelShader = 43;
        }
        const FMatrix &World = State.Transforms[0];
        // guess: unk_4 points at the place to look from when it is not the player
        const FVector *Eye = unk_4 ? (const FVector *)unk_4 : &Viewport->Actor->Location;
        FVector Delta(World.M[3][0] - Eye->X, World.M[3][1] - Eye->Y,
                      World.M[3][2] - Eye->Z);
        FLOAT Distance = Delta.Size() * 0.01f;
        FLOAT Scale =
            Material->bDistanceAmplify && Distance > 1.f ? (FLOAT)sqrt(Distance) : 1.f;
        FLOAT Brightness = Material->Brightness * Scale;
        INT VertexShader = 35;
        if (Material->bSideFade && Pass->Kind != 8 && Pass->Kind != 7) {
            VertexShader = Pass->unk_c ? 75 : 66;
            if (!Material->Base)
                SetFlatTexture(Device, 0, GetDeviceTexture(this, GetSharedTexture(1)));
            PixelShader = 28;
            FD3DTexture *Volume =
                GetDeviceTexture(this, Material->Volume ? Material->Volume : GetSharedTexture(1));
            Device->SetTexture(1, Volume->VolumeTexture
                                      ? (IDirect3DBaseTexture9 *)Volume->VolumeTexture
                                      : Volume->Texture);
            Device->SetTexture(3, GetDeviceTexture(this, GetSharedTexture(2))->CubeTexture);
            FLOAT Depth = 1.f / Material->VolumeHeight;
            D3DXMATRIX WorldToVolume;
            if (Material->VolumeTransform) {
                Material->VolumeTransform->Update(Viewport->LevelTime);
                const FMatrix24 &Move = Material->VolumeTransform->m_transform;
                FD3DMatrix Transform(
                    Move.M[0][0] * 20.48f, Move.M[1][0] * 20.48f, 0.f, 0.f,
                    Move.M[0][1] * 20.48f, Move.M[1][1] * 20.48f, 0.f, 0.f,
                    Move.M[0][2] * 20.48f, Move.M[1][2] * 20.48f, Depth * 0.01f, 0.f,
                    Move.M[0][3], Move.M[1][3], 0.f, 1.f);
                D3DXMatrixMultiply(&WorldToVolume, (const D3DXMATRIX *)&World, &Transform);
            } else {
                WorldToVolume.m[0][0] = World.M[0][0] * 0.01f;
                WorldToVolume.m[0][1] = World.M[0][1] * 0.01f;
                WorldToVolume.m[0][2] = World.M[0][2] * Depth * 0.01f;
                WorldToVolume.m[0][3] = World.M[0][3] * 0.01f;
                WorldToVolume.m[1][0] = World.M[1][0] * 0.01f;
                WorldToVolume.m[1][1] = World.M[1][1] * 0.01f;
                WorldToVolume.m[1][2] = World.M[1][2] * Depth * 0.01f;
                WorldToVolume.m[1][3] = World.M[1][3] * 0.01f;
                WorldToVolume.m[2][0] = World.M[2][0] * 0.01f;
                WorldToVolume.m[2][1] = World.M[2][1] * 0.01f;
                WorldToVolume.m[2][2] = World.M[2][2] * Depth * 0.01f;
                WorldToVolume.m[2][3] = World.M[2][3] * 0.01f;
                WorldToVolume.m[3][0] = World.M[3][0] * 0.01f;
                WorldToVolume.m[3][1] = World.M[3][1] * 0.01f;
                WorldToVolume.m[3][2] = World.M[3][2] * 0.01f;
                WorldToVolume.m[3][3] = World.M[3][3] * 0.01f;
            }
            SetVertexColor(Device, 0x14,
                           FGetHSV(Material->Hue, Material->Saturation,
                                   (BYTE)(Brightness > 255.f ? 255.f : Brightness)));
            D3DXMATRIX Transposed;
            D3DXMatrixTranspose(&Transposed, &WorldToVolume);
            Device->SetVertexShaderConstants(0x15, Transposed.m[0], 3);
        } else {
            SetVertexColor(Device, 0x14,
                           FGetHSV(Material->Hue, Material->Saturation,
                                   (BYTE)(Brightness > 255.f ? 255.f : Brightness)));
        }
        Device->SetVertexShader(VertexShader, Pass->Kind);
        if (UsesSecondTarget()) {
            switch (PixelShader) {
            case 28:
                Device->SetPixelShaderFamily(19);
                break;
            case 43:
                Device->SetPixelShaderFamily(37);
                break;
            case 48:
                Device->SetPixelShaderFamily(40);
                break;
            default:
                Device->SetPlainPixelShader(PixelShader);
                break;
            }
        } else {
            Device->SetPlainPixelShader(PixelShader);
        }
        Device->SetPixelShaderConstant(
            0, 0.f, 0.f, 0.f, Clamp(*(FLOAT *)&unk_190 * (1.f / 255.f) + 0.25f, 0.f, 1.f));
        Device->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        Device->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        Device->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        Device->SetRenderState(D3DSI_ZWriteEnable, 0);
        Device->SetRenderState(D3DSI_StencilWriteMask, 0);
        INT Side = Pass->unk_10;
        Device->SetRenderState(D3DSI_CullMode, Device->RenderInterface.bMirrored
                                                   ? GMirroredCullModes[Side]
                                                   : GCullModes[Side]);
        Pass->Draw(this);
        Device->SetRenderState(D3DSI_AlphaBlendEnable, 0);
        if (Material->Base && Material->GlowTransform)
            RestoreTextureTransform(Device, 0);
        Device->SetRenderState(D3DSI_ZWriteEnable, 1);
        Device->SetRenderState(D3DSI_StencilWriteMask, StencilBit);
        if (UsesSecondTarget())
            Device->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
        else
            Device->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    } else if (Material->bRenderBase && PassType == 1) {
        Device->SetVertexShader(35, Pass->Kind);
        INT Side = Pass->unk_10;
        Device->SetRenderState(D3DSI_CullMode, Device->RenderInterface.bMirrored
                                                   ? GMirroredCullModes[Side]
                                                   : GCullModes[Side]);
        FPlane Color = FGetHSV(Material->Hue, Material->Saturation, 255);
        Color.W = 0.f;
        if (Material->Base) {
            SetFlatTexture(Device, 0, GetDeviceTexture(this, Material->Base));
            UpdateTextureTransform(Device, 0, Material->GlowTransform);
            if (UsesSecondTarget()) {
                Device->SetPixelShaderFamily(39);
        FPlane Faint = Color * 0.25f;
                SetPixelColor(Device, 1, Faint);
            } else {
                Device->SetPlainPixelShader(46);
            }
            SetPixelColor(Device, 0, Color);
            Pass->Draw(this);
            if (Material->GlowTransform)
                RestoreTextureTransform(Device, 0);
        } else {
            if (UsesSecondTarget()) {
                Device->SetPixelShaderFamily(36);
        FPlane Faint = Color * 0.25f;
                SetPixelColor(Device, 1, Faint);
            } else {
                Device->SetPlainPixelShader(42);
            }
            SetPixelColor(Device, 0, Color);
            Pass->Draw(this);
        }
    }
}
