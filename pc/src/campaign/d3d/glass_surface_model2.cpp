// glass_surface_model2.cpp -- the lights and the reflection on glass with shaders of model 2
#include "glass_surface_views.h"

// The registers of two spot lights, without and with other lights, and the shaders for each kind of
// pass. The names are invented.
extern const FD3DSpotRegisters GGlassSpotRegisters2[2][2];      // 0x1112f488
extern const INT GGlassPixelShaders2[13];                       // 0x1112f4f8
extern const INT GGlassPixelShadersTwoTargets2[13];             // 0x1112f52c
extern const INT GGlassVertexShaders2[13];                      // 0x1112f560

// DrawGlassSurface2: adds the highlights of the lights and the reflection to a glass that is drawn
// already. One pass has room for a few lights only, and it repeats until all are drawn. The name is
// invented.
void DrawGlassSurface2(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DGlassMaterial2 &Material,
                       bool WritesDepth, bool HasModel2b)
{
    const FSurfaceConstants *Constants = (const FSurfaceConstants *)Pass->Constants;
    UD3DRenderDevice *RenDev = RI->RenDev;
    bool HasMask = Material.State.SpecularMaskLevel ||
                   (Material.State.SpecularMaskMapFactor && Material.SpecularMask);
    bool HasEnvironment = HasMask && Material.State.EnvironmentBrightness > 0 &&
                          Constants->HasEnvironment && Material.Environment;
    bool HasLights = HasMask && Constants->unk_34 && (Constants->unk_10 || Constants->unk_8);
    bool HasSpecular = HasEnvironment || HasLights;

    INT VertexShader = GGlassVertexShaders2[Pass->Kind];
    if (VertexShader == 15 && Pass->unk_d)
        VertexShader = 11;
    RenDev->SetVertexShader2(VertexShader, Pass->Kind);
    if (RI->UsesSecondTarget())
        RenDev->SetPixelShaderFamily(GGlassPixelShadersTwoTargets2[Pass->Kind]);
    else
        RenDev->SetPixelShaderFamily(GGlassPixelShaders2[Pass->Kind]);

    UBitmapMaterial *NormalizeCube =
        RI->GetSharedTexture(Material.State.LightingTranslucency ? 3 : 2);
    IDirect3DTexture9 *Base = RI->GetTexture(Material.Base)->Texture;
    IDirect3DTexture9 *Normal =
        RI->GetTexture(Material.Normal ? Material.Normal : RI->GetSharedTexture(4))->Texture;
    IDirect3DTexture9 *SpecularMask =
        RI->GetTexture(Material.SpecularMask ? Material.SpecularMask
                                             : RI->GetSharedTexture(1))->Texture;
    IDirect3DTexture9 *HDRMask =
        Material.HDRMask ? RI->GetTexture(Material.HDRMask)->Texture : SpecularMask;
    RenDev->SetTexture(0, Base);
    RenDev->SetTexture(1, Normal);
    RenDev->SetTexture(2, SpecularMask);
    RenDev->SetTexture(3, RI->GetTexture(NormalizeCube)->CubeTexture);
    RenDev->SetTexture(4, RI->GetTexture(RI->GetSharedTexture(6))->Texture);
    RenDev->SetTexture(8, RI->GetTexture(Material.RainNormal)->Texture);
    RenDev->SetSamplerState(4, D3DSI_AddressU, D3DTADDRESS_BORDER);
    if (Pass->Kind == 0)
        RenDev->SetTexture(9, (Constants->unk_14
                                   ? RI->CacheTexture(Constants->unk_14)
                                   : RI->GetTexture(RI->GetSharedTexture(0)))->Texture);
    RenDev->SetSamplerState(8, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(8, D3DSI_AddressV, D3DTADDRESS_WRAP);

    FLOAT HeightScale = Material.HeightScale * (1.f / 512.f);
    bool HasHeight = RenDev->unk_4c5d && Material.HeightMap && HeightScale > 0.f;
    IDirect3DTexture9 *HeightMap = HasHeight ? RI->GetTexture(Material.HeightMap)->Texture : 0;
    RenDev->SetTexture(10, HeightMap);
    if (HasHeight) {
        RenDev->SetSamplerState(10, D3DSI_AddressU, D3DTADDRESS_WRAP);
        RenDev->SetSamplerState(10, D3DSI_AddressV, D3DTADDRESS_WRAP);
    }
    RenDev->SetTexture(11, HDRMask);
    RenDev->SetSamplerState(11, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(11, D3DSI_AddressV, D3DTADDRESS_WRAP);

    RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    if (RI->UsesSecondTarget()) {
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
    } else {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    }
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);

    const FPlane &Diffuse = FGetHSV(Material.State.DiffuseHue, Material.State.DiffuseSaturation,
                             Material.State.DiffuseBrightness);
    const FPlane &Specular = FGetHSV(Material.State.SpecularHue, Material.State.SpecularSaturation,
                              Material.State.SpecularBrightness);
    FLOAT MaskMapFactor = Material.State.SpecularMaskMapFactor * (1.f / 255.f);
    FLOAT MaskLevel = Material.State.SpecularMaskLevel * (1.f / 255.f);
    FLOAT Fresnel = Material.State.SpecularFresnelTerm * (1.f / 255.f);
    TShaderConstants<2, 3> Surface;
    SetVector(Surface[2], MaskMapFactor, MaskLevel,
              Material.State.SpecularExponentMapFactor * (32.f / 255.f),
              Material.State.SpecularExponentLevel * (32.f / 255.f));
    SetVector(Surface[3], 0.f, 0.f, 1.f - Fresnel, Fresnel);
    SetVector(Surface[4], HeightScale, HeightScale * 0.5f, 1.f, 0.5f);
    SetPixelVector(RenDev, 0x14, D3DXVECTOR4(1.f, 1.f, 0.5f, 0.f));

    TShaderConstants<0x76, 6> Vertex;
    FLOAT FogScale = 0.f;
    FLOAT FogOffset = 1.f;
    if (RI->State.FogEnd - RI->State.FogStart > 0.f) {
        FogScale = 1.f / (RI->State.FogEnd - RI->State.FogStart);
        FogOffset = -(FogScale * RI->State.FogStart);
    }
    {
        // The depth of a point in the view
        const FMatrix &View = RI->State.Transforms[2];
        Vertex[0x76].x = (RI->State.Transforms[0].M[0][0] * View.M[0][2] +
                          RI->State.Transforms[0].M[0][1] * View.M[1][2] +
                          RI->State.Transforms[0].M[0][2] * View.M[2][2] +
                          RI->State.Transforms[0].M[0][3] * View.M[3][2]) * FogScale;
        Vertex[0x76].y = (RI->State.Transforms[0].M[1][0] * View.M[0][2] +
                          RI->State.Transforms[0].M[1][1] * View.M[1][2] +
                          RI->State.Transforms[0].M[1][2] * View.M[2][2] +
                          RI->State.Transforms[0].M[1][3] * View.M[3][2]) * FogScale;
        Vertex[0x76].z = (RI->State.Transforms[0].M[2][0] * View.M[0][2] +
                          RI->State.Transforms[0].M[2][1] * View.M[1][2] +
                          RI->State.Transforms[0].M[2][2] * View.M[2][2] +
                          RI->State.Transforms[0].M[2][3] * View.M[3][2]) * FogScale;
        Vertex[0x76].w = (RI->State.Transforms[0].M[3][0] * View.M[0][2] +
                          RI->State.Transforms[0].M[3][1] * View.M[1][2] +
                          RI->State.Transforms[0].M[3][2] * View.M[2][2] +
                          RI->State.Transforms[0].M[3][3] * View.M[3][2]) * FogScale + FogOffset;
    }
    SetVector(Vertex[0x7b], RI->State.FogEnabled ? RI->State.unk_16c * (1.f / 255.f) : 0.f, 0.f,
              MaskMapFactor * 2.f, MaskLevel * 2.f);
    const FMatrix &WorldToLocal = RI->State.Transforms[1];
    D3DXVECTOR4 Up;
    D3DXVec3TransformNormal((D3DXVECTOR3 *)&Up, (D3DXVECTOR3 *)&RI->unk_174,
                            (D3DXMATRIX *)&WorldToLocal);
    FLOAT RainScale = Material.RainScale * 0.01f;
    FLOAT WaterLevel = Material.State.WaterLevel * (1.f / 512.f);
    FLOAT FadeScale = GetRainFadeScale(Material);
    FLOAT FadeOffset = GetRainFadeOffset(Material, FadeScale);
    SetVector(Vertex[0x77],
              RainScale * WorldToLocal.M[0][0],
              RainScale * WorldToLocal.M[0][1],
              RainScale * WorldToLocal.M[0][2],
              0.f);
    SetVector(Vertex[0x78],
              RainScale * WorldToLocal.M[1][0],
              RainScale * WorldToLocal.M[1][1],
              RainScale * WorldToLocal.M[1][2],
              0.f);
    SetVector(Vertex[0x79], Up.x, Up.y, Up.z, 0.f);
    SetVector(Vertex[0x7a], Material.RainFade2 != 0.f && Material.State.WaterLevel ? 1.f : 0.f,
              WaterLevel, FadeScale, FadeOffset);
    RenDev->SetVertexShaderConstants(0x76, &Vertex[0x76].x, 6);
    RenDev->SetPixelShaderConstants(2, &Surface[2].x, 3);

    FDynamicLightLink *OmniLinks = Constants->unk_10;
    FDynamicLightLink *SpotLinks = Constants->unk_8;
    FDynamicLightLink *Lists[4] = {
        Constants->Lights, OmniLinks, Constants->SpotLights, SpotLinks
    };
    for (UINT i = 0; i < 4; i++) {
        for (FDynamicLightLink *Link = Lists[i]; Link; Link = Link->Next)
            Link->Light->Flags &= ~0x800;
    }
    FDynamicLightLink *Omni = OmniLinks;
    FDynamicLightLink *Spot = SpotLinks;
    D3DXVECTOR4 Bias;
    Bias.x = Bias.y = Bias.z = 0.f;
    Bias.w = 0.0001f;
    if (Pass->Kind == 1 || Pass->Kind == 3)
        RenDev->SetVertexShaderConstants(0x7d, &Bias.x, 1);
    RenDev->SetPixelShaderConstants(0xf, &Bias.x, 1);

    do {
        UBOOL Switches[8];
        UBOOL Options[16];
        appMemzero(Switches, sizeof(Switches));
        appMemzero(Options, sizeof(Options));
        Options[12] = HasSpecular;
        Options[13] = 0;
        Options[14] = Material.State.SpecularFresnelTerm < 255;
        Options[15] = HasHeight;
        Options[7] = Switches[7] = 1;
        UINT OmniCount = 0;

        bool HasLightmap = Pass->Kind == 0;
        UINT Instructions = 11;
        if (HasLightmap)
            Instructions = 12;
        if (HasHeight) {
            if (HasLightmap)
                Instructions += 4;
            else
                Instructions += 5;
        } else {
            Instructions += 2;
        }
        if (HasSpecular) {
            Instructions += 6;
            if (Material.State.SpecularFresnelTerm < 255)
                Instructions += 6;
        }
        if (!HasLightmap)
            Instructions += 3;
        Instructions += 2;
        if (RI->UsesSecondTarget())
            Instructions += 2;
        UINT PerLight = 0;
        UINT MaxLights;
        if (!HasModel2b) {
            PerLight = 5;
            if (HasLights)
                PerLight = 18;
            MaxLights = (64 - Instructions) / PerLight;
            if (MaxLights >= 4)
                MaxLights = 4;
        } else {
            MaxLights = 4;
        }

        TShaderConstants<6, 8> Colors;
        TShaderConstants<0x66, 11> Places;
        while (Omni && OmniCount < MaxLights) {
            FDynamicLight *Light = Omni->Light;
            ALight *Actor = Light->Actor;
            if (!(Light->Flags & 0x800) && Actor->bEnableSpecular) {
                D3DXVECTOR4 Position;
                D3DXVec3Transform(&Position, (D3DXVECTOR3 *)&Light->Position,
                                  (D3DXMATRIX *)&RI->State.Transforms[1]);
                SetVector(Places[0x66 + OmniCount], Position.x, Position.y, Position.z, Position.w);
                FLOAT DiffuseScale = GetIntensity(Actor->SM3_LightIntensity);
                DiffuseScale *= 8.f;
                FLOAT SpecularScale = GetIntensity(Actor->SM3_LightSpecularIntensity);
                SpecularScale *= 4.f;
                FLOAT Falloff = 100.f / Actor->DiffuseRadius;
                SetVector(Colors[6 + OmniCount * 2],
                          DiffuseScale * Light->DiffuseColor.X * Diffuse.X,
                          DiffuseScale * Light->DiffuseColor.Y * Diffuse.Y,
                          DiffuseScale * Light->DiffuseColor.Z * Diffuse.Z,
                          -(Falloff * 0.25f + 1.f) * Falloff);
                FLOAT SpecularFalloff = 100.f / Actor->SpecularRadius;
                SetVector(Colors[7 + OmniCount * 2],
                          SpecularScale * Light->SpecularColor.X * Specular.X,
                          SpecularScale * Light->SpecularColor.Y * Specular.Y,
                          SpecularScale * Light->SpecularColor.Z * Specular.Z,
                          (SpecularFalloff * 0.25f + 1.f) * SpecularFalloff * -4.f);
                Switches[OmniCount] = 1;
                Options[OmniCount] = 1;
                if (Actor->bEnableSpecular)
                    Options[8 + OmniCount] = HasLights;
                OmniCount++;
                Light->Flags |= 0x800;
            }
            Omni = Omni->Next;
            // FAKEMATCH: most likely the step to a second list, which is always empty here
            if (!Omni)
                Omni = 0;
        }

        Instructions += OmniCount * PerLight;
        UINT MaxSpots = 0;
        if (OmniCount <= 2)
            MaxSpots = (OmniCount == 0) + 1;
        UINT PerSpot = 7;
        if (HasLights)
            PerSpot = 18;
        UINT Room = (64 - Instructions) / PerSpot;
        if (MaxSpots >= Room)
            MaxSpots = Room;
        UINT SpotCount = 0;
        FLOAT BackLight = Material.State.LightingTranslucency ? Material.BackLight + 1.f : 0.f;
        while (Spot && SpotCount < MaxSpots) {
            FDynamicLight *Light = Spot->Light;
            ALight *Actor = Light->Actor;
            bool HasShadow = Actor->ShadowsTurnOffDistance == 0.f || Light->unk_90 < 1.f;
            bool IsShadowed = (Light->Flags & 0x10) && RI->unk_194 && HasShadow;
            if (!(Light->Flags & 0x800) && !IsShadowed && Actor->bEnableSpecular) {
                const FD3DSpotRegisters &Registers =
                    GGlassSpotRegisters2[OmniCount != 0][SpotCount];
                D3DXVECTOR4 Position;
                D3DXVec3Transform(&Position, (D3DXVECTOR3 *)&Light->Position,
                                  (D3DXMATRIX *)&RI->State.Transforms[1]);
                Position.w = BackLight;
                SetVector(Places[Registers.Position], Position.x, Position.y, Position.z,
                          Position.w);
                RenDev->SetTexture(Registers.Stage,
                                   RI->GetTexture(Actor->SpotTexture
                                                      ? Actor->SpotTexture
                                                      : RI->GetSharedTexture(1))->Texture);
                FLOAT Intensity = GetIntensity(Actor->SM3_LightIntensity);
                FLOAT SpecularIntensity = GetIntensity(Actor->SM3_LightSpecularIntensity);
                FLOAT DiffuseScale = Intensity * 4.f;
                FLOAT SpecularScale = SpecularIntensity * 4.f;
                SetVector(Colors[Registers.Diffuse],
                          DiffuseScale * Light->DiffuseColor.X * Diffuse.X,
                          DiffuseScale * Light->DiffuseColor.Y * Diffuse.Y,
                          DiffuseScale * Light->DiffuseColor.Z * Diffuse.Z,
                          0.f);
                SetVector(Colors[Registers.Specular],
                          SpecularScale * Light->SpecularColor.X * Specular.X,
                          SpecularScale * Light->SpecularColor.Y * Specular.Y,
                          SpecularScale * Light->SpecularColor.Z * Specular.Z,
                          0.f);
                RenDev->SetSamplerState(Registers.Stage, D3DSI_AddressU, D3DTADDRESS_BORDER);
                RenDev->SetSamplerState(Registers.Stage, D3DSI_AddressV, D3DTADDRESS_BORDER);
                FMatrix Matrix = Light->WorldToTexture;
                FLOAT Scale = 1.f / Actor->DiffuseRadius;
                const FMatrix &World = RI->State.Transforms[0];
                const FMatrix &ToLight = Light->WorldToLight;
                Matrix.M[2][0] = (World.M[0][0] * ToLight.M[0][0] +
                                  World.M[0][1] * ToLight.M[1][0] +
                                  World.M[0][2] * ToLight.M[2][0] +
                                  World.M[0][3] * ToLight.M[3][0]) * Scale;
                Matrix.M[2][1] = (World.M[1][0] * ToLight.M[0][0] +
                                  World.M[1][1] * ToLight.M[1][0] +
                                  World.M[1][2] * ToLight.M[2][0] +
                                  World.M[1][3] * ToLight.M[3][0]) * Scale;
                Matrix.M[2][2] = (World.M[2][0] * ToLight.M[0][0] +
                                  World.M[2][1] * ToLight.M[1][0] +
                                  World.M[2][2] * ToLight.M[2][0] +
                                  World.M[2][3] * ToLight.M[3][0]) * Scale;
                Matrix.M[2][3] = (World.M[3][0] * ToLight.M[0][0] +
                                  World.M[3][1] * ToLight.M[1][0] +
                                  World.M[3][2] * ToLight.M[2][0] +
                                  World.M[3][3] * ToLight.M[3][0]) * Scale;
                *(FMatrix *)&Places[Registers.Matrix] = Matrix;
                Switches[Registers.Switch] = 1;
                Options[Registers.Switch] = 1;
                if (Actor->bEnableSpecular)
                    Options[Registers.SpecularSwitch] = HasLights;
                SpotCount++;
                Light->Flags |= 0x800;
            }
            Spot = Spot->Next;
            // FAKEMATCH: most likely the step to a second list, which is always empty here
            if (!Spot)
                Spot = 0;
        }

        if (OmniCount) {
            RenDev->SetVertexShaderConstants(0x66, &Places[0x66].x, OmniCount);
            RenDev->SetPixelShaderConstants(6, &Colors[6].x, OmniCount * 2);
        }
        if (SpotCount) {
            UINT First = OmniCount ? 0x6c - (SpotCount - 1) * 5 : 0x67;
            RenDev->SetVertexShaderConstants(First, &Places[First].x, SpotCount * 5);
            First = OmniCount ? (5 - (SpotCount - 1)) * 2 : 8;
            RenDev->SetPixelShaderConstants(First, &Colors[First].x, SpotCount * 2);
        }
        if (OmniCount || SpotCount) {
            RenDev->Device->SetVertexShaderConstantB(0, Switches, 8);
            if (RenDev->ShaderLevel != 2 && RenDev->ShaderLevel != 3) {
                RenDev->Device->SetPixelShaderConstantB(0, Options, 16);
            } else {
                appMemcpy(RenDev->PixelShaderOptions, Options, sizeof(Options));
                RenDev->PixelShaderChanged = 1;
            }
            ((UD3DShaderRecorder *)RenDev)->RecordShader(Switches, Options, Pass->Kind);
            RI->DrawSides(Pass, Material.BackLight, Material.BackLightScale);
            if (Pass->Kind == 0)
                RenDev->SetTexture(9, RI->GetTexture(RI->GetSharedTexture(0))->Texture);
        }
    } while (Omni || Spot);

    if (HasEnvironment) {
        IDirect3DTexture9 *SelfNormal = Material.unk_3c ? Normal : 0;
        IDirect3DTexture9 *RainNormal = RI->GetTexture(Material.RainNormal)->Texture;
        IDirect3DCubeTexture9 *Environment = RI->GetTexture(Material.Environment)->CubeTexture;
        FD3DEnvironmentPass1 Options = {
            SelfNormal,
            RainNormal,
            Environment,
            Normal,
            HeightMap,
            FGetHSV(Material.State.EnvironmentHue, Material.State.EnvironmentSaturation,
                    Material.State.EnvironmentBrightness),
            Material.State.WaterLevel,
            Material.RainScale,
            Material.IsRaining,
            Material.RainFade,
            Material.RainFade2,
            MaskMapFactor,
            MaskLevel,
            Material.State.SpecularFresnelTerm,
            HeightScale,
            { true }
        };
        DrawEnvironment2(RI, Pass, Options);
    }

    RenDev->SetSamplerState(4, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(5, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(5, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(6, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(6, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(7, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(7, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(8, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(8, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    if (HasHeight) {
        RenDev->SetSamplerState(10, D3DSI_AddressU, D3DTADDRESS_CLAMP);
        RenDev->SetSamplerState(10, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    }
    RenDev->SetSamplerState(11, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(11, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    if (RI->UsesSecondTarget())
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
}
