// d3d_particles.cpp -- how the Direct3D interface draws the particle material
#include "../core/app_memory.h"
#include "../render/surface_constants.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

// What the light on a particle needs of the material. All names here are invented.
struct FD3DParticleLight {
    IDirect3DBaseTexture9 *Normal;          // 0x0
    IDirect3DBaseTexture9 *Cube;            // 0x4
    bool Blends;                            // 0x8
    bool AlphaTest;                         // 0x9
    bool unk_a;                             // 0xa
    bool Drawn;                             // 0xb: the answer
    D3DXVECTOR4 Fade;                       // 0xc
    FLOAT Ambient;                          // 0x1c
    FLOAT Brightness;                       // 0x20
    INT AlphaRef;                           // 0x24
    FLOAT AlphaScale;                       // 0x28
    INT SrcBlend;                           // 0x2c
    INT DestBlend;                          // 0x30
    INT PixelShader;                        // 0x34
};

// SetParticleLight: sets the shaders and their constants for the first light that reaches the particles. The name is invented.
void SetParticleLight(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DParticleLight &Options, FLOAT Brightness)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    RenDev->SetVertexShader(53, Pass->Kind);
    if (RI->UsesSecondTarget()) {
        if (Options.PixelShader != 46)
            RenDev->SetPixelShaderFamily(44);
        else
            RenDev->SetPixelShaderFamily(45);
    } else {
        if (Options.PixelShader != 54)
            RenDev->SetPlainPixelShader(52);
        else
            RenDev->SetPlainPixelShader(53);
    }
    RenDev->SetTexture(2, Options.Normal);
    RenDev->SetTexture(3, Options.Cube);

    {
        D3DXVECTOR4 Color;
        FDynamicLightLink *Link = ((const FSurfaceConstants *)Pass->Constants)->Lights;
        if (Link) {
            FDynamicLight *Light = Link->Light;
            ALight *Actor = Light->Actor;
            D3DXVECTOR4 Position;
            D3DXVec3Transform(&Position, (D3DXVECTOR3 *)&Light->Position, (D3DXMATRIX *)&RI->State.Transforms[1]);
            RenDev->SetVertexShaderConstants(0x15, &Position.x, 1);
            FLOAT Falloff = 100.f / Actor->DiffuseRadius;
            FLOAT Scale = Brightness * Options.Brightness;
            SetColor(Color, Light->DiffuseColor.X * Scale, Light->DiffuseColor.Y * Scale, Light->DiffuseColor.Z * Scale);
            Color.w = -((2.f - Falloff * 0.5f) * Falloff);
        } else {
            SetVector(Color, 0.f, 0.f, 0.f, 1.f);
        }
        RenDev->SetVertexShaderConstants(0x16, &Color.x, 1);
    }
    SetVertexVector(RenDev, 0x17, D3DXVECTOR4(Options.Ambient, Options.Ambient, Options.Ambient, 1.f));
    SetPixelVector(RenDev, 1, D3DXVECTOR4(Options.Ambient, Options.Ambient, Options.Ambient, Options.AlphaScale));
    Options.Drawn = true;
}

extern "C" double __cdecl fmod(double X, double Y);
float Unk_10a28dd0(float Value);        // the largest whole number that is not above the value

// Moves the coordinates of a texture as its transform says now. The name is invented.
static __forceinline void UpdateTextureTransform(UD3DRenderDevice *RenDev, INT Index, UTexTransform *Transform)
{
    if (Transform) {
        Transform->Update(RenDev->RenderInterface.Viewport->LevelTime);
        RenDev->SetTextureTransform(Index, Transform->m_transform);
    }
}

// FD3DRenderInterface::SetMaterial: draws particles with a particle material (slot 32 of the table 0x11110d98).
void FD3DRenderInterface::SetMaterial(USCX_particle_material *Material, FMaterialPass *Pass)
{
    if (PassIndex)
        return;
    UD3DRenderDevice *Device = RenDev;
    if (Pass->Kind != 8 && Pass->Kind != 7) {
        VirtualSlot50((INT)Pass, 0);
        return;
    }

    FD3DParticleLight Options;
    Options.Normal = GetTexture(Material->Normal ? Material->Normal : GetSharedTexture(4))->Texture;
    Options.Cube = GetTexture(GetSharedTexture(Material->GetLightingTranslucency() > 1.1920929e-07f ? 3 : 2))->CubeTexture;
    Device->SetRenderState(D3DSI_ZWriteEnable, Material->ZWrite);
    Device->SetRenderState(D3DSI_ZFunc, Material->ZTest ? D3DCMP_LESSEQUAL : D3DCMP_ALWAYS);
    Options.Ambient = 0.f;
    if (Material->GetLightingTranslucency() > 1.1920929e-07f)
        Options.Ambient = Material->GetLightingTranslucency();

    FTexFlipParams Flip;
    appMemzero(&Flip, sizeof(Flip));
    if (Material->BaseTransform && !Material->UseRandomSubdivision) {
        UpdateTextureTransform(Device, 0, Material->BaseTransform);
        Material->BaseTransform->GetFlipParams(Flip);
    }
    IDirect3DTexture9 *Base = GetTexture(Material->Base ? Material->Base : GetSharedTexture(1))->Texture;
    Device->SetTexture(0, Base);

    Options.AlphaTest = false;
    Options.AlphaRef = 0;
    Options.unk_a = false;
    Options.SrcBlend = D3DBLEND_ONE;
    Options.DestBlend = D3DBLEND_ONE;
    Options.AlphaScale = 1.f;
    Options.Brightness = 1.f;
    SetVector(Options.Fade, 0.f, 0.f, 0.f, 0.f);
    switch (Material->DrawStyle) {
    case 1:
        Options.SrcBlend = D3DBLEND_SRCALPHA;
        Options.DestBlend = D3DBLEND_INVSRCALPHA;
        Options.Blends = true;
        Options.AlphaTest = true;
        Options.AlphaRef = 0;
        Options.Fade.w = 1.f;
        break;
    case 3:
        Options.SrcBlend = D3DBLEND_DESTCOLOR;
        Options.DestBlend = D3DBLEND_SRCCOLOR;
        Options.Blends = true;
        Options.unk_a = true;
        break;
    case 2:
        Options.SrcBlend = D3DBLEND_ONE;
        Options.DestBlend = D3DBLEND_ONE;
        Options.Blends = true;
        Options.AlphaTest = true;
        Options.AlphaRef = 0;
        Options.Brightness = unk_18c;
        SetVector(Options.Fade, 1.f, 1.f, 1.f, 0.f);
        break;
    case 4:
        Options.SrcBlend = D3DBLEND_ZERO;
        Options.DestBlend = D3DBLEND_INVSRCCOLOR;
        Options.Blends = true;
        break;
    case 5:
        Options.SrcBlend = D3DBLEND_ONE;
        Options.DestBlend = D3DBLEND_INVSRCCOLOR;
        Options.Blends = true;
        Options.Brightness = unk_18c;
        SetVector(Options.Fade, 1.f, 1.f, 1.f, 0.f);
        break;
    default:
        Options.Blends = false;
        break;
    }
    if (Options.Blends) {
        Device->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        Device->SetRenderState(D3DSI_SrcBlend, Options.SrcBlend);
        Device->SetRenderState(D3DSI_DestBlend, Options.DestBlend);
        if (Options.AlphaTest) {
            Device->SetRenderState(D3DSI_AlphaTestEnable, 1);
            Device->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATER);
            Device->SetRenderState(D3DSI_AlphaRef, Options.AlphaRef);
        }
    }

    if (!Material->BlendBetweenSubdivisions) {
        Options.PixelShader = Options.unk_a ? 51 : 49;
        Options.AlphaScale = !Options.unk_a;
        if (Options.unk_a)
            SetVector(Options.Fade, 0.f, 0.f, 0.f, 0.f);
    } else {
        Device->SetTexture(1, Base);
        Options.PixelShader = 54;
        D3DXVECTOR4 Scale(0.f, 0.f, 1.f, 1.f);
        if (Flip.FramesU != 0.f && Flip.FramesV != 0.f) {
            Scale.x = 1.f / Flip.FramesU;
            Scale.y = 1.f / Flip.FramesV;
            if (!Material->UseRandomSubdivision) {
                FLOAT Frame = (FLOAT)fmod(Flip.lastUpdateTime * Flip.FlipSpeedU, 1.0) * Flip.FramesU;
                Options.AlphaScale = Frame - Unk_10a28dd0(Frame);
            }
        }
        Device->SetVertexShaderConstants(0x14, &Scale.x, 1);
    }

    if (((const FSurfaceConstants *)Pass->Constants)->unk_3a[0] && Pass->Kind == 7) {
        SetParticleLight(this, Pass, Options, Material->BrightnessFactor);
    } else {
        Device->SetVertexShader(52, Pass->Kind);
        FLOAT Brightness = Options.Brightness * Material->BrightnessFactor;
        SetVertexVector(Device, 0x16, D3DXVECTOR4(Brightness, Brightness, Brightness, 1.f));
        if (UsesSecondTarget()) {
            switch (Options.PixelShader) {
            case 49:
                Device->SetPixelShaderFamily(42);
                break;
            case 51:
                Device->SetPixelShaderFamily(43);
                break;
            case 54:
                Device->SetPixelShaderFamily(46);
                break;
            default:
                Device->SetPlainPixelShader(Options.PixelShader);
                break;
            }
        } else {
            Device->SetPlainPixelShader(Options.PixelShader);
        }
        if (Options.PixelShader == 54)
            SetPixelVector(Device, 1, D3DXVECTOR4(0.f, 0.f, 0.f, Options.AlphaScale));
    }

    if (State.FogEnabled) {
        FLOAT Scale = 0.f;
        FLOAT Offset = 1.f;
        if (State.FogEnd - State.FogStart > 0.f) {
            Scale = 1.f / (State.FogEnd - State.FogStart);
            Offset = -(Scale * State.FogStart);
        }
        Device->SetVertexShaderConstants(0x18, &Options.Fade.x, 1);
        SetVertexVector(Device, 0x19, D3DXVECTOR4(Scale, Offset, State.unk_16c * (1.f / 255.f), 1.f));
        const FMatrix &World = State.Transforms[0];
        const FMatrix &View = State.Transforms[2];
        FLOAT X = View.M[0][2];
        FLOAT Y = View.M[1][2];
        FLOAT Z = View.M[2][2];
        FLOAT W = View.M[3][2];
        // The depth of a point in the view
        SetVertexVector(Device, 0x1a, D3DXVECTOR4(World.M[0][0] * X + World.M[0][1] * Y + World.M[0][2] * Z + World.M[0][3] * W,
                                                  World.M[1][0] * X + World.M[1][1] * Y + World.M[1][2] * Z + World.M[1][3] * W,
                                                  World.M[2][0] * X + World.M[2][1] * Y + World.M[2][2] * Z + World.M[2][3] * W,
                                                  World.M[3][0] * X + World.M[3][1] * Y + World.M[3][2] * Z + World.M[3][3] * W));
    } else {
        D3DXVECTOR4 Values[3] = {
            D3DXVECTOR4(0.f, 0.f, 0.f, 0.f), D3DXVECTOR4(0.f, 0.f, 0.f, 1.f), D3DXVECTOR4(0.f, 0.f, 0.f, 0.f)
        };
        Device->SetVertexShaderConstants(0x18, &Values[0].x, 3);
    }

    INT Side = Pass->unk_10;
    Device->SetRenderState(D3DSI_CullMode, Device->RenderInterface.bMirrored ? GMirroredCullModes[Side] : GCullModes[Side]);
    if (VirtualSlot100()) {
        if (UsesSecondTarget()) {
            if (!Options.Blends) {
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
    Pass->Draw(this);
    if (VirtualSlot100()) {
        if (UsesSecondTarget()) {
            if (!Options.Blends)
                Device->SetRenderState(D3DSI_AlphaBlendEnable, 0);
            Device->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
        } else {
            Device->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
        }
    }

    if (Material->BaseTransform)
        Device->ResetTextureTransform(0);
    Device->SetCullMode(D3DCULL_CW, D3DCULL_CCW);
    Device->SetRenderState(D3DSI_ZWriteEnable, 1);
    Device->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
    Device->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    Device->SetRenderState(D3DSI_AlphaTestEnable, 0);
}
