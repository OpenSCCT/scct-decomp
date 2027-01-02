// glass_shader_model2.cpp -- how the Direct3D interface draws the glass material with shaders of model 2
#include "glass_shader_views.h"

// DrawGlassMaterial2: draws a glass material with shaders of model 2. The name is invented.
void DrawGlassMaterial2(FD3DRenderInterface *RI, USCX_glass_material *Material, FMaterialPass *Pass, bool HasModel2b)
{
    const FSurfaceConstants *Constants = (const FSurfaceConstants *)Pass->Constants;
    FSCX_glass_material_state State;
    FSCX_glass_material_state Dry;
    ReadBlendedState(State, Dry, Material, RI);
    State.EnvironmentBrightness = (BYTE)(State.EnvironmentBrightness * Constants->EnvironmentScale);

    UD3DRenderDevice *RenDev = RI->RenDev;
    if (Pass->Kind == 0) {
        KeepTargetAlpha(RI, RenDev);
        RI->VirtualSlot50((INT)Pass, 0);
        if (RI->UsesSecondTarget()) {
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
            RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
        } else {
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
        }
        return;
    }

    FLOAT BackLight = 0.f;
    FLOAT BackLightScale = 0.f;
    if (State.LightingTranslucency) {
        BackLight = State.LightingTranslucency * (-1.f / 255.f);
        BackLightScale = -1.f / (BackLight * BackLight);
    }
    UBitmapMaterial *Environment = Constants->Environment;
    if (!Environment || !Material->Environment)
        Environment = Material->Environment;
    BYTE EnvironmentBrightness = (BYTE)((1.f - (1.f - Constants->EnvironmentKeep) * Constants->EnvironmentFade)
                                        * State.EnvironmentBrightness);
    FD3DGlassRain Rain;
    Rain.Fade = RI->GetRainFade();
    Rain.Fade2 = RI->GetRainFade2();
    Rain.IsRaining = !IsNotNegative(Rain.Fade2);
    UBitmapMaterial *Normal = Material->Normal ? Material->Normal : RI->GetSharedTexture(4);
    UBitmapMaterial *RainNormal = Material->RainNormal && !Rain.IsRaining ? Material->RainNormal : RI->GetSharedTexture(4);
    Rain.Normal = RI->GetTexture(Normal)->Texture;
    Rain.RainNormal = RI->GetTexture(RainNormal)->Texture;
    Rain.NormalizeCube = RI->GetTexture(RI->GetSharedTexture(2))->CubeTexture;
    Rain.Scale = Material->RainScale;
    bool HasLights = Constants->unk_34 && (Constants->unk_10 || Constants->unk_8);
    bool HasEnvironment = EnvironmentBrightness > 0 && Constants->HasEnvironment && Environment;

    if (Material->bEnableZWrite) {
        RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
        if (RI->UsesSecondTarget()) {
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ZERO);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        } else {
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0);
        }
        RenDev->SetVertexShader(35, Pass->Kind);
        if (RI->UsesSecondTarget())
            RenDev->SetPixelShaderFamily(36);
        else
            RenDev->SetPlainPixelShader(42);
        Pass->Draw(RI);
    }

    INT Side = Pass->unk_10;
    RenDev->SetRenderState(D3DSI_CullMode, RenDev->RenderInterface.bMirrored ? GMirroredCullModes[Side] : GCullModes[Side]);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    KeepTargetAlpha(RI, RenDev);
    UBitmapMaterial *Base = Material->Base ? Material->Base : RI->GetSharedTexture(1);
    RenDev->SetTexture(0, RI->GetTexture(Base)->Texture);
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
        UpdateTextureTransform(RenDev, 1, Material->NormalTransform);
        UpdateTextureTransform(RenDev, 2, Material->NormalTransform);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
        if (RI->UsesSecondTarget())
            RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
        FD3DGlassMaterial2 Options;
        Options.Base = Base;
        Options.Normal = Normal;
        Options.RainNormal = RainNormal;
        Options.SpecularMask = Normal;
        Options.Environment = Environment;
        Options.HeightMap = Material->HeightMap;
        Options.HDRMask = 0;
        Options.SpecularSource = 0;
        Options.RainScale = Rain.Scale;
        Options.unk_3c = Material->Normal && Constants->unk_38;
        Options.RainFade = Rain.Fade;
        Options.RainFade2 = Rain.Fade2;
        Options.IsRaining = Rain.IsRaining;
        Options.HeightScale = Material->HeightScale;
        Options.HDRMaskMapFactor = 0;
        Options.HDRMaskLevel = 0;
        if (State.LightingTranslucency) {
            Options.BackLight = State.LightingTranslucency * (-1.f / 255.f);
            Options.BackLightScale = -1.f / (Options.BackLight * Options.BackLight);
        } else {
            Options.BackLight = Options.BackLightScale = 0.f;
        }
        Options.State.SpecularExponentMapFactor = State.SpecularExponentMapFactor;
        Options.State.SpecularExponentLevel = State.SpecularExponentLevel;
        Options.State.SpecularMaskMapFactor = State.SpecularMaskMapFactor;
        Options.State.SpecularMaskLevel = State.SpecularMaskLevel;
        Options.State.SpecularFresnelTerm = State.SpecularFresnelTerm;
        // FAKEMATCH: a plain read; the compiler had forgotten the value that it tested for the light from behind
        Options.State.LightingTranslucency = *(volatile BYTE *)&State.LightingTranslucency;
        Options.State.SpecularBrightness = 255;
        Options.State.SpecularHue = 0;
        Options.State.SpecularSaturation = 255;
        Options.State.DiffuseBrightness = State.DiffuseBrightness;
        Options.State.DiffuseHue = State.DiffuseHue;
        Options.State.DiffuseSaturation = State.DiffuseSaturation;
        Options.State.EnvironmentBrightness = EnvironmentBrightness;
        Options.State.EnvironmentHue = State.EnvironmentHue;
        Options.State.EnvironmentSaturation = State.EnvironmentSaturation;
        Options.State.PunchThroughLevel = 0;
        Options.State.WaterLevel = State.WaterLevel;
        DrawGlassSurface2(RI, Pass, Options, Material->bEnableZWrite, HasModel2b);
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        if (Material->NormalTransform)
            RenDev->ResetTextureTransform(1);
        if (Material->NormalTransform)
            RenDev->ResetTextureTransform(2);
    }
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    if (RI->UsesSecondTarget())
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
}
