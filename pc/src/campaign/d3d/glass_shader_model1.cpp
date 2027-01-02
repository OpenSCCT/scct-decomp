// glass_shader_model1.cpp -- how the Direct3D interface draws the glass material with shaders of model 1
#include "glass_shader_views.h"

// The vertex shader that masks the highlights of a glass, for each kind of vertices. The name is invented.
extern const INT GGlassMaskVertexShaders[13];       // 0x1112f6a8

// What the passes of a glass share with shaders of model 1: 0x20 bytes. The names are invented.
struct FD3DGlassPasses1 {
    IDirect3DTexture9 *Normal;              // 0x0
    IDirect3DTexture9 *SelfNormal;          // 0x4: the same or 0
    IDirect3DTexture9 *RainNormal;          // 0x8
    IDirect3DCubeTexture9 *NormalizeCube;   // 0xc
    FLOAT Scale;                            // 0x10: of the rain
    FLOAT Fade;                             // 0x14
    FLOAT Fade2;                            // 0x18
    bool IsRaining;                         // 0x1c
};

// The next three stood above DrawGlassMaterial1 in the original file: it keeps members of the state in registers across
// stores, which the compiler allows only when it knows their bodies. Their records are those of d3d_glass_material.cpp
// and shader_keys.cpp.
// VIEW: second definitions, to be joined with d3d_glass_material.cpp

// BlendStates: a state between two others, for glass that is getting wet or dry. The name is invented.
void BlendStates(FSCX_glass_material_state &Out, const FSCX_glass_material_state *First,
                 const FSCX_glass_material_state *Second, FLOAT Alpha)
{
    Out.Alpha = (BYTE)(First->Alpha * (1.f - Alpha) + Second->Alpha * Alpha);
    Out.SpecularExponentMapFactor = (BYTE)(First->SpecularExponentMapFactor * (1.f - Alpha) + Second->SpecularExponentMapFactor * Alpha);
    Out.SpecularExponentLevel = (BYTE)(First->SpecularExponentLevel * (1.f - Alpha) + Second->SpecularExponentLevel * Alpha);
    Out.SpecularMaskMapFactor = (BYTE)(First->SpecularMaskMapFactor * (1.f - Alpha) + Second->SpecularMaskMapFactor * Alpha);
    Out.SpecularMaskLevel = (BYTE)(First->SpecularMaskLevel * (1.f - Alpha) + Second->SpecularMaskLevel * Alpha);
    Out.SpecularFresnelTerm = (BYTE)(First->SpecularFresnelTerm * (1.f - Alpha) + Second->SpecularFresnelTerm * Alpha);
    Out.LightingTranslucency = (BYTE)(First->LightingTranslucency * (1.f - Alpha) + Second->LightingTranslucency * Alpha);
    Out.DiffuseBrightness = (BYTE)(First->DiffuseBrightness * (1.f - Alpha) + Second->DiffuseBrightness * Alpha);
    Out.DiffuseHue = (BYTE)(First->DiffuseHue * (1.f - Alpha) + Second->DiffuseHue * Alpha);
    Out.DiffuseSaturation = (BYTE)(First->DiffuseSaturation * (1.f - Alpha) + Second->DiffuseSaturation * Alpha);
    Out.EnvironmentBrightness = (BYTE)(First->EnvironmentBrightness * (1.f - Alpha) + Second->EnvironmentBrightness * Alpha);
    Out.EnvironmentHue = (BYTE)(First->EnvironmentHue * (1.f - Alpha) + Second->EnvironmentHue * Alpha);
    Out.EnvironmentSaturation = (BYTE)(First->EnvironmentSaturation * (1.f - Alpha) + Second->EnvironmentSaturation * Alpha);
    Out.WaterLevel = (BYTE)(First->WaterLevel * (1.f - Alpha) + Second->WaterLevel * Alpha);
}

// ReadState: the state of a dry glass, from the material. The name is invented.
void ReadState(FSCX_glass_material_state &Out, USCX_glass_material *Material)
{
    Out.Alpha = Material->Alpha;
    Out.SpecularExponentMapFactor = Material->SpecularExponentMapFactor;
    Out.SpecularExponentLevel = Material->SpecularExponentLevel;
    Out.SpecularMaskMapFactor = Material->SpecularMaskMapFactor;
    Out.SpecularMaskLevel = Material->SpecularMaskLevel;
    Out.SpecularFresnelTerm = Material->SpecularFresnelTerm;
    Out.LightingTranslucency = Material->LightingTranslucency;
    Out.DiffuseBrightness = Material->DiffuseBrightness;
    Out.DiffuseHue = Material->DiffuseHue;
    Out.DiffuseSaturation = Material->DiffuseSaturation;
    Out.EnvironmentBrightness = Material->EnvironmentBrightness;
    Out.EnvironmentHue = Material->EnvironmentHue;
    Out.EnvironmentSaturation = Material->EnvironmentSaturation;
    Out.WaterLevel = Material->WaterLevel;
}

// ReadState: a copy of a state without its first member. The name is invented.
void ReadState(FSCX_glass_material_state &Out, const FSCX_glass_material_state *State)
{
    Out.Alpha = State->Alpha;
    Out.SpecularExponentMapFactor = State->SpecularExponentMapFactor;
    Out.SpecularExponentLevel = State->SpecularExponentLevel;
    Out.SpecularMaskMapFactor = State->SpecularMaskMapFactor;
    Out.SpecularMaskLevel = State->SpecularMaskLevel;
    Out.SpecularFresnelTerm = State->SpecularFresnelTerm;
    Out.LightingTranslucency = State->LightingTranslucency;
    Out.DiffuseBrightness = State->DiffuseBrightness;
    Out.DiffuseHue = State->DiffuseHue;
    Out.DiffuseSaturation = State->DiffuseSaturation;
    Out.EnvironmentBrightness = State->EnvironmentBrightness;
    Out.EnvironmentHue = State->EnvironmentHue;
    Out.EnvironmentSaturation = State->EnvironmentSaturation;
    Out.WaterLevel = State->WaterLevel;
}

// DrawGlassMaterial1: draws a glass material with shaders of model 1. The name is invented.
void DrawGlassMaterial1(FD3DRenderInterface *RI, USCX_glass_material *Material, FMaterialPass *Pass)
{
    const FSurfaceConstants *Constants = (const FSurfaceConstants *)Pass->Constants;
    FSCX_glass_material_state State;
    FSCX_glass_material_state Dry;
    ReadBlendedState(State, Dry, Material, RI);
    State.EnvironmentBrightness = (BYTE)(State.EnvironmentBrightness * Constants->EnvironmentScale);

    UD3DRenderDevice *RenDev = RI->RenDev;
    if (Pass->Kind == 0) {
        RI->VirtualSlot50((INT)Pass, 0);
        return;
    }

    FLOAT BackLight = 0.f;
    FLOAT BackLightScale = 0.f;
    if (State.LightingTranslucency) {
        BackLight = State.LightingTranslucency * (-1.f / 255.f);
        BackLightScale = -1.f / (BackLight * BackLight);
    }
    INT Side = Pass->unk_10;
    RenDev->SetRenderState(D3DSI_CullMode, RenDev->RenderInterface.bMirrored ? GMirroredCullModes[Side] : GCullModes[Side]);
    UBitmapMaterial *Environment = Constants->Environment;
    if (!Environment || !Material->Environment)
        Environment = Material->Environment;
    BYTE EnvironmentBrightness = (BYTE)((1.f - (1.f - Constants->EnvironmentKeep) * Constants->EnvironmentFade)
                                        * State.EnvironmentBrightness);
    FD3DGlassPasses1 Passes;
    Passes.Fade = RI->GetRainFade();
    Passes.Fade2 = RI->GetRainFade2();
    Passes.IsRaining = !IsNotNegative(Passes.Fade2);
    UBitmapMaterial *Normal = Material->Normal ? Material->Normal : RI->GetSharedTexture(4);
    UBitmapMaterial *RainNormal = Material->RainNormal && !Passes.IsRaining ? Material->RainNormal : RI->GetSharedTexture(4);
    Passes.Normal = RI->GetTexture(Normal)->Texture;
    Passes.SelfNormal = Material->Normal && Constants->unk_38 ? Passes.Normal : 0;
    Passes.RainNormal = RI->GetTexture(RainNormal)->Texture;
    Passes.NormalizeCube = RI->GetTexture(RI->GetSharedTexture(2))->CubeTexture;
    Passes.Scale = Material->RainScale;
    RenDev->SetRenderState(D3DSI_ZWriteEnable, Material->bEnableZWrite);
    bool HasLights = Constants->unk_34 && (Constants->unk_10 || Constants->unk_8);
    bool HasEnvironment = EnvironmentBrightness > 0 && Constants->HasEnvironment && Environment;

    if (HasLights || HasEnvironment) {
        // How much of the highlights and of the reflection is seen goes to the alpha of the target.
        INT Shader = GGlassMaskVertexShaders[Pass->Kind];
        if (Shader == 74 && Pass->unk_d)
            Shader = 65;
        RenDev->SetVertexShader(Shader, Pass->Kind);
        RenDev->SetPlainPixelShader(27);
        const FMatrix &View = RI->State.Transforms[2];
        FLOAT FogScale = 0.f;
        FLOAT FogOffset = 1.f;
        if (RI->State.FogEnd - RI->State.FogStart > 0.f) {
            FogScale = 1.f / (RI->State.FogEnd - RI->State.FogStart);
            FogOffset = -(FogScale * RI->State.FogStart);
        }
        // The depth of a point in the view, as the fog counts it
        RenDev->SetVertexShaderConstant(0x15,
            (RI->State.Transforms[0].M[0][0] * View.M[0][2] + RI->State.Transforms[0].M[0][1] * View.M[1][2] +
                RI->State.Transforms[0].M[0][2] * View.M[2][2] + RI->State.Transforms[0].M[0][3] * View.M[3][2]) * FogScale,
            (RI->State.Transforms[0].M[1][0] * View.M[0][2] + RI->State.Transforms[0].M[1][1] * View.M[1][2] +
                RI->State.Transforms[0].M[1][2] * View.M[2][2] + RI->State.Transforms[0].M[1][3] * View.M[3][2]) * FogScale,
            (RI->State.Transforms[0].M[2][0] * View.M[0][2] + RI->State.Transforms[0].M[2][1] * View.M[1][2] +
                RI->State.Transforms[0].M[2][2] * View.M[2][2] + RI->State.Transforms[0].M[2][3] * View.M[3][2]) * FogScale,
            (RI->State.Transforms[0].M[3][0] * View.M[0][2] + RI->State.Transforms[0].M[3][1] * View.M[1][2] +
                RI->State.Transforms[0].M[3][2] * View.M[2][2] + RI->State.Transforms[0].M[3][3] * View.M[3][2]) * FogScale + FogOffset);
        FLOAT FogAlpha = RI->State.FogEnabled ? RI->State.unk_16c * (1.f / 255.f) : 0.f;
        RenDev->SetTexture(1, Passes.Normal);
        RenDev->SetTexture(3, Passes.NormalizeCube);
        UpdateTextureTransform(RenDev, 1, Material->NormalTransform);
        RenDev->SetVertexShaderConstant(0x14, FogAlpha, 0.f, State.SpecularMaskMapFactor * (1.f / 255.f),
                                        State.SpecularMaskLevel * (1.f / 255.f));
        FLOAT Fresnel = State.SpecularFresnelTerm * (1.f / 255.f);
        RenDev->SetPixelShaderConstant(0, 0.f, 0.f, 1.f - Fresnel, Fresnel);
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 8);
        RI->DrawSides(Pass, 0.f, 0.f);
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    }

    RenDev->SetTexture(0, RI->GetTexture(Material->Base ? Material->Base : RI->GetSharedTexture(1))->Texture);
    UpdateTextureTransform(RenDev, 0, Material->BaseTransform);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_SRCALPHA);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_INVSRCALPHA);
    {
        FPlane Diffuse = FGetHSV(State.DiffuseHue, State.DiffuseSaturation, State.DiffuseBrightness);
        FD3DLightPasses Options;
        bool Fogged = RI->State.FogEnabled != 0;
        Options.unk_0 = Fogged ? 0x4d : 0x32;
        Options.Diffuse.x = Diffuse.X;
        Options.Diffuse.y = Diffuse.Y;
        Options.Diffuse.z = Diffuse.Z;
        Options.Diffuse.w = State.Alpha * (1.f / 255.f);
        Options.unk_14 = Constants->Ambient;
        Options.unk_24 = true;
        Options.Drawn = true;
        Options.BackLight = BackLight;
        Options.BackLightScale = BackLightScale;
        Options.unk_30 = true;
        Options.unk_31 = Fogged;
        DrawLightPasses(RI, Pass, Options);
    }
    if (Material->BaseTransform)
        RenDev->ResetTextureTransform(0);

    if (HasLights || HasEnvironment) {
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_DESTALPHA);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        if (HasLights) {
            FD3DSpecularPasses1 Options = {
                Passes.Normal, Passes.RainNormal, Passes.NormalizeCube, FPlane(1.f, 1.f, 1.f, 1.f),
                State.SpecularExponentMapFactor, State.SpecularExponentLevel, State.WaterLevel, Passes.Scale,
                Passes.IsRaining, Passes.Fade, Passes.Fade2
            };
            DrawSpecularSpots(RI, Pass, Options, false);
            DrawSpecularLights(RI, Pass, Options);
        }
        if (HasEnvironment) {
            IDirect3DCubeTexture9 *Cube = RI->GetTexture(Environment)->CubeTexture;
            FD3DEnvironmentPass1 Options = {
                Passes.SelfNormal, Passes.RainNormal, Cube, Passes.SelfNormal, 0,
                FGetHSV(State.EnvironmentHue, State.EnvironmentSaturation, EnvironmentBrightness),
                State.WaterLevel, Passes.Scale, Passes.IsRaining, Passes.Fade, Passes.Fade2, 0.f, 0.f, 0, 0.f, { false }
            };
            DrawEnvironment(RI, Pass, Options);
        }
        if (Material->NormalTransform)
            RenDev->ResetTextureTransform(1);
    }
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
}
