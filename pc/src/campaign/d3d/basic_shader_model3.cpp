// basic_shader_model3.cpp -- the basic material of Direct3D with shaders of model 3
#include "../actor/lights.h"
#include "../core/app_memory.h"
#include "../lib/d3dx/math_functions.h"
#include "../materials/color_conversion.h"
#include "basic_shader_model3.h"
#include "d3d_basic_material.h"
#include "shader_vectors.h"

// The constants that all passes of a surface have. The name is invented.
static inline const FSurfaceConstants *GetConstants(const FMaterialPass *Pass)
{
    return (const FSurfaceConstants *)Pass->Constants;
}

// Writes down which shaders the game uses. The name is invented.
static __forceinline void RecordShader(UD3DRenderDevice *RenDev, const UBOOL *VertexOptions,
                                       const UBOOL *PixelOptions, INT Kind)
{
    ((UD3DShaderRecorder *)RenDev)->RecordShader(VertexOptions, PixelOptions, Kind);
}

// Gives all sixteen switches of the pixel shader to the device. The name is invented.
static __forceinline void SetPixelShaderOptions(UD3DRenderDevice *RenDev, const UBOOL *Values)
{
    if (RenDev->ShaderLevel != 2 && RenDev->ShaderLevel != 3) {
        RenDev->Device->SetPixelShaderConstantB(0, Values, 16);
    } else {
        appMemcpy(RenDev->PixelShaderOptions, Values, sizeof(RenDev->PixelShaderOptions));
        RenDev->PixelShaderChanged = 1;
    }
}

// How much brighter a light is with shaders of model 3. The name is invented.
static inline FLOAT GetLightScale(BYTE Intensity, FLOAT Scale)
{
    FLOAT Rate = Intensity * (2.f / 255.f);
    return Rate * Scale;
}

// How fast a light fades, for the pixel shaders. The name is invented.
static inline FLOAT GetFalloff(FLOAT Rate)
{
    return (Rate * 0.25f + 1.f) * Rate;
}

// The color times a number, without the fourth part. The name is invented.
static inline D3DXVECTOR4 ScaleColor(const FPlane &Color, FLOAT Scale)
{
    return D3DXVECTOR4(Color.X * Scale, Color.Y * Scale, Color.Z * Scale, 0.f);
}

// SetScaledColor: the same, written into a constant. The name is invented.
static inline void SetScaledColor(D3DXVECTOR4 &Vector, const FPlane &Color, FLOAT Scale)
{
    SetVector(Vector, Color.X * Scale, Color.Y * Scale, Color.Z * Scale, 0.f);
}

// What a light adds to the color of the surface. The name is invented.
static inline void SetDiffuseLight(D3DXVECTOR4 &Vector, const FDynamicLight *Light,
                                   const FPlane &Color, FLOAT Scale, FLOAT Falloff)
{
    SetVector(Vector, Scale * Light->DiffuseColor.X * Color.X,
              Scale * Light->DiffuseColor.Y * Color.Y, Scale * Light->DiffuseColor.Z * Color.Z,
              Falloff);
}

// The same for the highlight.
static inline void SetSpecularLight(D3DXVECTOR4 &Vector, const FDynamicLight *Light,
                                    const FPlane &Color, FLOAT Scale, FLOAT Falloff)
{
    SetVector(Vector, Scale * Light->SpecularColor.X * Color.X,
              Scale * Light->SpecularColor.Y * Color.Y, Scale * Light->SpecularColor.Z * Color.Z,
              Falloff);
}

// DrawBasicMaterial3: draws a basic material with shaders of model 3. Each pass takes as many
// lights as the shaders have room for. The name is invented.
void DrawBasicMaterial3(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material)
{
    const FSurfaceConstants *Constants = GetConstants(Pass);
    UD3DRenderDevice *RenDev = RI->RenDev;
    bool HasMask = Material.State.SpecularMaskLevel
                   || (Material.State.SpecularMaskMapFactor && Material.SpecularMask);
    bool HasEnvironment = HasMask && Material.State.EnvironmentBrightness > 0
                          && Constants->HasEnvironment && Material.Environment;
    bool HasSpecular = HasMask && Constants->unk_34 && (Constants->unk_10 || Constants->unk_8);
    bool UsesMask = HasEnvironment || HasSpecular;
    bool HasLightmap = Constants->unk_14 != 0;
    bool HasShadowSpots = false;
    bool Drawn = false;

    if (RI->StencilMode != 1) {
        if (Material.State.PunchThroughLevel)
            RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_EQUAL);
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    } else if (Material.State.PunchThroughLevel) {
        // Only the depth of what the texture leaves
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0);
        RenDev->SetVertexShader(35, Pass->Kind);
        RenDev->SetPlainPixelShader(46);
        SetPixelVector(RenDev, 0, D3DXVECTOR4(0.f, 0.f, 0.f, 1.f));
        RenDev->SetTexture(0, RI->GetTexture(Material.Base)->Texture);
        RenDev->SetRenderState(D3DSI_AlphaTestEnable, 1);
        RenDev->SetRenderState(D3DSI_AlphaRef, Material.State.PunchThroughLevel);
        RenDev->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATEREQUAL);
        Pass->Draw(RI);
        RenDev->SetRenderState(D3DSI_AlphaTestEnable, 0);
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_EQUAL);
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    }

    if (RI->VirtualSlot100()) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
    } else {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    }
    RenDev->SetVertexShader3(GBasicVertexShaders3[Pass->Kind], Pass->Kind);
    RenDev->SetPlainPixelShader3(GBasicPixelShaders3[Pass->Kind]);

    UBitmapMaterial *Cube = RI->GetSharedTexture(Material.State.LightingTranslucency ? 3 : 2);
    IDirect3DTexture9 *Base = RI->GetTexture(Material.Base)->Texture;
    IDirect3DTexture9 *Normal = RI->GetTexture(Material.Normal)->Texture;
    IDirect3DTexture9 *SpecularMask =
        RI->GetTexture(Material.SpecularMask ? Material.SpecularMask
                                             : RI->GetSharedTexture(1))->Texture;
    IDirect3DTexture9 *HDRMask =
        Material.HDRMask ? RI->GetTexture(Material.HDRMask)->Texture : SpecularMask;
    RenDev->SetTexture(0, Base);
    RenDev->SetTexture(1, Normal);
    RenDev->SetTexture(2, SpecularMask);
    RenDev->SetTexture(3, RI->GetTexture(Cube)->CubeTexture);
    RenDev->SetTexture(4, RI->GetTexture(RI->GetSharedTexture(6))->Texture);
    for (UINT i = 5; i <= 7; i++)
        RenDev->SetTexture(i, RI->GetTexture(RI->GetSharedTexture(1))->Texture);
    RenDev->SetTexture(8, RI->GetTexture(Material.RainNormal)->Texture);
    RenDev->SetSamplerState(4, D3DSI_AddressU, D3DTADDRESS_BORDER);
    if (Pass->Kind == 0) {
        FD3DTexture *Lightmap = Constants->unk_14 ? RI->CacheTexture(Constants->unk_14)
                                                  : RI->GetTexture(RI->GetSharedTexture(0));
        RenDev->SetTexture(9, Lightmap->Texture);
    }
    RenDev->SetSamplerState(8, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(8, D3DSI_AddressV, D3DTADDRESS_WRAP);
    FLOAT HeightScale = Material.HeightScale * (1.f / 512.f);
    bool HasHeight = RenDev->unk_4c5d && Material.HeightMap && HeightScale > 0.f;
    IDirect3DTexture9 *Height =
        RI->GetTexture(HasHeight ? Material.HeightMap : RI->GetSharedTexture(0))->Texture;
    RenDev->SetTexture(10, Height);
    if (HasHeight) {
        RenDev->SetSamplerState(10, D3DSI_AddressU, D3DTADDRESS_WRAP);
        RenDev->SetSamplerState(10, D3DSI_AddressV, D3DTADDRESS_WRAP);
    }
    RenDev->SetTexture(11, HDRMask);
    RenDev->SetSamplerState(11, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(11, D3DSI_AddressV, D3DTADDRESS_WRAP);

    FPlane Diffuse = FGetHSV(Material.State.DiffuseHue, Material.State.DiffuseSaturation,
                             Material.State.DiffuseBrightness);
    FPlane Specular = FGetHSV(Material.State.SpecularHue, Material.State.SpecularSaturation,
                              Material.State.SpecularBrightness);
    TShaderConstants<1, 5> PixelConstants;
    FLOAT Fresnel = Material.State.SpecularFresnelTerm * (1.f / 255.f);
    SetVector(PixelConstants[2], Material.State.SpecularMaskMapFactor * (1.f / 255.f),
              Material.State.SpecularMaskLevel * (1.f / 255.f),
              Material.State.SpecularExponentMapFactor * (32.f / 255.f),
              Material.State.SpecularExponentLevel * (32.f / 255.f));
    SetVector(PixelConstants[3], Material.HDRMaskMapFactor * Material.HDRScale * (1.f / 255.f),
              (Material.HDRMaskLevel * Material.HDRScale - 128.f) * (1.f / 255.f), 1.f - Fresnel,
              Fresnel);
    SetVector(PixelConstants[4], HeightScale, HeightScale * 0.5f, 1.f, 0.5f);
    TShaderConstants<0x76, 7> VertexConstants;
    INT VertexCount = 5;

    // The depth of a point in the fog
    FLOAT FogScale = 0.f;
    FLOAT FogOffset = 1.f;
    if (RI->State.FogEnd - RI->State.FogStart > 0.f) {
        FogScale = 1.f / (RI->State.FogEnd - RI->State.FogStart);
        FogOffset = -(FogScale * RI->State.FogStart);
    }
    const FMatrix &View = RI->State.Transforms[2];
    VertexConstants[0x76].x = (RI->State.Transforms[0].M[0][0] * View.M[0][2]
                                 + RI->State.Transforms[0].M[0][1] * View.M[1][2]
                                 + RI->State.Transforms[0].M[0][2] * View.M[2][2]
                                 + RI->State.Transforms[0].M[0][3] * View.M[3][2]) * FogScale;
    VertexConstants[0x76].y = (RI->State.Transforms[0].M[1][0] * View.M[0][2]
                                 + RI->State.Transforms[0].M[1][1] * View.M[1][2]
                                 + RI->State.Transforms[0].M[1][2] * View.M[2][2]
                                 + RI->State.Transforms[0].M[1][3] * View.M[3][2]) * FogScale;
    VertexConstants[0x76].z = (RI->State.Transforms[0].M[2][0] * View.M[0][2]
                                 + RI->State.Transforms[0].M[2][1] * View.M[1][2]
                                 + RI->State.Transforms[0].M[2][2] * View.M[2][2]
                                 + RI->State.Transforms[0].M[2][3] * View.M[3][2]) * FogScale;
    VertexConstants[0x76].w = (RI->State.Transforms[0].M[3][0] * View.M[0][2]
                                 + RI->State.Transforms[0].M[3][1] * View.M[1][2]
                                 + RI->State.Transforms[0].M[3][2] * View.M[2][2]
                                 + RI->State.Transforms[0].M[3][3] * View.M[3][2]) * FogScale
                                + FogOffset;
    FLOAT FogAlpha = RI->State.FogEnabled ? RI->State.unk_16c * (1.f / 255.f) : 0.f;
    FLOAT FogLight = RI->State.unk_174 * (-45.f / (255.f * 255.f));
    SetVector(PixelConstants[1], FogAlpha, FogLight, 0.f, 0.f);

    INT PixelCount = 4;

    D3DXVECTOR4 RainDirection;
    D3DXVec3TransformNormal((D3DXVECTOR3 *)&RainDirection, (D3DXVECTOR3 *)&RI->unk_174,
                            (D3DXMATRIX *)&RI->State.Transforms[1]);
    const FMatrix &ToView = RI->State.Transforms[1];
    FLOAT RainScale = (Material.RainScale * 0.01f);
    FLOAT WaterLevel = Material.State.WaterLevel * (1.f / 512.f);
    FLOAT FadeScale = GetRainFadeScale(Material);
    FLOAT FadeOffset = GetRainFadeOffset(Material, FadeScale);
    SetVector(VertexConstants[0x77], RainScale * ToView.M[0][0], RainScale * ToView.M[0][1],
              RainScale * ToView.M[0][2], 0.f);
    SetVector(VertexConstants[0x78], RainScale * ToView.M[1][0], RainScale * ToView.M[1][1],
              RainScale * ToView.M[1][2], 0.f);
    SetVector(VertexConstants[0x79], RainDirection.x, RainDirection.y, RainDirection.z, 0.f);
    FLOAT RainRate = Material.RainFade2 != 0.f && Material.State.WaterLevel ? 1.f : 0.f;
    SetVector(VertexConstants[0x7a], RainRate, WaterLevel, FadeScale, FadeOffset);

    bool IsSkin = Pass->Kind == 2;
    bool HasWrap = Material.WrapLevel && IsSkin;
    D3DXVECTOR4 Wrap;
    {
        FColor WrapColor(FGetHSV(Material.WrapHue, Material.WrapSaturation,
                                 Material.WrapBrightness));
        SetVector(Wrap, WrapColor.R * (4.f / 255.f), WrapColor.G * (4.f / 255.f),
                  WrapColor.B * (4.f / 255.f), 0.f);
    }
    if (IsSkin) {
        if (HasWrap) {
            SetVector(PixelConstants[5], 0.5f, 0.f, 0.5f, Material.WrapLevel * (1.f / 255.f));
            PixelCount = 5;
            VertexConstants[0x7b] = ScaleColor(Diffuse, 4.f);
            VertexConstants[0x7c] = Wrap;
            VertexCount = 7;
        }
        RenDev->SetTexture(12, RI->GetTexture(RI->GetSharedTexture(23))->Texture);
    } else if (Pass->Kind == 3) {
        SetScaledColor(VertexConstants[0x7b], Diffuse, 0.5f);
        VertexCount = 6;
    }
    RenDev->SetVertexShaderConstants(0x76, &VertexConstants[0x76].x, VertexCount);
    RenDev->SetPixelShaderConstants(1, &PixelConstants[1].x, PixelCount);

    FDynamicLightLink *Lights = Constants->Lights;
    FDynamicLightLink *MoreLights = Constants->unk_10;
    FDynamicLightLink *Spots = Constants->SpotLights;
    FDynamicLightLink *MoreSpots = Constants->unk_8;
    if (!Lights) {
        Lights = MoreLights;
        MoreLights = 0;
    }
    if (!Spots) {
        Spots = MoreSpots;
        MoreSpots = 0;
    }
    {
        FDynamicLightLink *Lists[4] = { Lights, MoreLights, Spots, MoreSpots };
        for (UINT i = 0; i < 4; i++) {
            for (FDynamicLightLink *Link = Lists[i]; Link; Link = Link->Next)
                Link->Light->Flags &= ~0x800;
        }
    }

    bool Fogged = RI->State.FogEnabled != 0;
    D3DXVECTOR4 Ambient = Constants->Ambient;
    Ambient.x = Ambient.x * Diffuse.X * 2.f;
    Ambient.y = Diffuse.Y * Ambient.y * 2.f;
    Ambient.z = Diffuse.Z * Ambient.z * 2.f;
    bool ShadowPass = false;
    const FColor &FogColor = RI->State.FogColor;
    D3DXVECTOR4 Fog(FogColor.R * (1.f / 255.f), FogColor.G * (1.f / 255.f),
                    FogColor.B * (1.f / 255.f), 0.f);
    do {
        UBOOL VertexOptions[8] = { 0 };
        UBOOL PixelOptions[16] = { 0 };
        TShaderConstants<0x66, 16> VertexLights;
        TShaderConstants<6, 13> PixelLights;
        PixelOptions[12] = UsesMask;
        PixelOptions[13] = Fogged;
        PixelOptions[14] = Material.State.SpecularFresnelTerm < 255;
        PixelOptions[15] = HasHeight;
        UINT LightCount = 0;
        if (IsSkin) {
            D3DXVECTOR4 Color(Diffuse.X * 4.f, Diffuse.Y * 4.f, Diffuse.Z * 4.f, 0.f);
            D3DXVECTOR4 LightColor = HasWrap ? D3DXVECTOR4(1.f, 1.f, 1.f, 0.f) : Color;
            if (SetDiffuseLights(RI, Lights, -Material.BackLight, LightColor)) {
                VertexOptions[0] = 1;
                PixelOptions[0] = 1;
                LightCount = 1;
            }
            Lights = 0;
            VertexOptions[1] = HasWrap;
            PixelOptions[1] = HasWrap;
            if (MoreLights) {
                FPlane Highlight =
                    FGetHSV(Material.State.SpecularHue, Material.State.SpecularSaturation,
                            Material.State.SpecularBrightness);
                if (SetSpecularLights(RI, Pass, *(D3DXVECTOR4 *)&Highlight, MoreLights)
                    && HasSpecular) {
                    VertexOptions[2] = 1;
                    PixelOptions[2] = 1;
                    LightCount = 2;
                }
                MoreLights = 0;
            }
        } else {
            while (Lights && LightCount < 4) {
                FDynamicLight *Light = Lights->Light;
                ALight *Actor = Light->Actor;
                if (!(Light->Flags & 0x800)) {
                    D3DXVECTOR4 Position;
                    D3DXVec3Transform(&Position, (D3DXVECTOR3 *)&Light->Position,
                                      (D3DXMATRIX *)&RI->State.Transforms[1]);
                    SetVector(VertexLights[0x66 + LightCount], Position.x, Position.y, Position.z,
                              Position.w);
                    FLOAT DiffuseScale = GetLightScale(Actor->SM3_LightIntensity, 8.f);
                    FLOAT SpecularScale = GetLightScale(Actor->SM3_LightSpecularIntensity, 8.f);
                    FLOAT DiffuseFade = 100.f / Actor->DiffuseRadius;
                    SetDiffuseLight(PixelLights[6 + LightCount * 2], Light, Diffuse, DiffuseScale,
                                    -GetFalloff(DiffuseFade));
                    FLOAT SpecularFade = 100.f / Actor->SpecularRadius;
                    SetSpecularLight(PixelLights[7 + LightCount * 2], Light, Specular,
                                     SpecularScale, GetFalloff(SpecularFade) * -8.f);
                    VertexOptions[LightCount] = 1;
                    PixelOptions[LightCount] = 1;
                    if (Actor->bEnableSpecular)
                        PixelOptions[8 + LightCount] = HasSpecular;
                    LightCount++;
                    Light->Flags |= 0x800;
                }
                Lights = Lights->Next;
                if (!Lights) {
                    Lights = MoreLights;
                    MoreLights = 0;
                }
            }
        }

        UINT MaxSpots = !IsSkin ? (6 - LightCount < (4 - LightCount) * 2 ? 6 - LightCount
                                                                         : (4 - LightCount) * 2)
                                : (3 - LightCount) * 2;
        UINT SpotCount = 0;
        FLOAT BackLight = Material.State.LightingTranslucency ? Material.BackLight + 1.f : 0.f;
        while (Spots && SpotCount * 2 < MaxSpots) {
            FDynamicLight *Light = Spots->Light;
            ALight *Actor = Light->Actor;
            bool CastsShadow = Actor->ShadowsTurnOffDistance == 0.f || Light->unk_90 < 1.f;
            bool InShadowPass = (Light->Flags & 0x10) && RI->unk_194 && CastsShadow;
            HasShadowSpots |= InShadowPass;
            if (!(Light->Flags & 0x800) && InShadowPass == ShadowPass) {
                const FD3DSpotSlot &Slot = GSpotSlots[LightCount != 0][SpotCount];
                D3DXVECTOR4 Position;
                D3DXVec3Transform(&Position, (D3DXVECTOR3 *)&Light->Position,
                                  (D3DXMATRIX *)&RI->State.Transforms[1]);
                Position.w = BackLight;
                SetVector(VertexLights[Slot.Position], Position.x, Position.y, Position.z,
                          Position.w);
                UBitmapMaterial *Texture =
                    Actor->SpotTexture ? Actor->SpotTexture : RI->GetSharedTexture(1);
                RenDev->SetTexture(Slot.Stage, RI->GetTexture(Texture)->Texture);
                FLOAT DiffuseScale = GetLightScale(Actor->SM3_LightIntensity, 4.f);
                FLOAT SpecularScale = GetLightScale(Actor->SM3_LightSpecularIntensity, 4.f);
                SetVector(PixelLights[Slot.Diffuse],
                          DiffuseScale * Diffuse.X * Light->DiffuseColor.X,
                          DiffuseScale * Diffuse.Y * Light->DiffuseColor.Y,
                          DiffuseScale * Diffuse.Z * Light->DiffuseColor.Z, 0.f);
                if (HasWrap) {
                    SetVector(PixelLights[Slot.Wrap], Wrap.x * Light->DiffuseColor.X,
                              Wrap.y * Light->DiffuseColor.Y, Wrap.z * Light->DiffuseColor.Z, 0.f);
                }
                SetSpecularLight(PixelLights[Slot.Specular], Light, Specular, SpecularScale, 0.f);
                RenDev->SetSamplerState(Slot.Stage, D3DSI_AddressU, D3DTADDRESS_BORDER);
                RenDev->SetSamplerState(Slot.Stage, D3DSI_AddressV, D3DTADDRESS_BORDER);

                // The third row is the distance along the light.
                FMatrix Matrix = Light->WorldToTexture;
                FLOAT Scale = 1.f / Actor->DiffuseRadius;
                const FMatrix &ToWorld = RI->State.Transforms[0];
                const FMatrix &ToLight = Light->WorldToLight;
                Matrix.M[2][0] = (ToWorld.M[0][0] * ToLight.M[0][0]
                                  + ToWorld.M[0][1] * ToLight.M[1][0]
                                  + ToWorld.M[0][2] * ToLight.M[2][0]
                                  + ToWorld.M[0][3] * ToLight.M[3][0]) * Scale;
                Matrix.M[2][1] = (ToWorld.M[1][0] * ToLight.M[0][0]
                                  + ToWorld.M[1][1] * ToLight.M[1][0]
                                  + ToWorld.M[1][2] * ToLight.M[2][0]
                                  + ToWorld.M[1][3] * ToLight.M[3][0]) * Scale;
                Matrix.M[2][2] = (ToWorld.M[2][0] * ToLight.M[0][0]
                                  + ToWorld.M[2][1] * ToLight.M[1][0]
                                  + ToWorld.M[2][2] * ToLight.M[2][0]
                                  + ToWorld.M[2][3] * ToLight.M[3][0]) * Scale;
                Matrix.M[2][3] = (ToWorld.M[3][0] * ToLight.M[0][0]
                                  + ToWorld.M[3][1] * ToLight.M[1][0]
                                  + ToWorld.M[3][2] * ToLight.M[2][0]
                                  + ToWorld.M[3][3] * ToLight.M[3][0]) * Scale;
                *(FMatrix *)&VertexLights[Slot.Matrix] = Matrix;
                VertexOptions[Slot.Option] = 1;
                PixelOptions[Slot.Option] = 1;
                if (Actor->bEnableSpecular)
                    PixelOptions[Slot.SpecularOption] = HasSpecular;
                SpotCount++;
                Light->Flags |= 0x800;
            }
            Spots = Spots->Next;
            if (!Spots) {
                Spots = MoreSpots;
                MoreSpots = 0;
            }
        }

        if (LightCount) {
            RenDev->SetVertexShaderConstants(0x66, &VertexLights[0x66].x, LightCount);
            if (!IsSkin)
                RenDev->SetPixelShaderConstants(6, &PixelLights[6].x, LightCount * 2);
        }
        if (SpotCount) {
            UINT Register = LightCount ? 0x71 - (SpotCount - 1) * 5 : 0x67;
            RenDev->SetVertexShaderConstants(Register, &VertexLights[Register].x, SpotCount * 5);
            Register = LightCount ? (6 - (SpotCount - 1)) * 2 : 8;
            RenDev->SetPixelShaderConstants(Register, &PixelLights[Register].x, SpotCount * 2);
            if (HasWrap) {
                Register = LightCount ? 0x12 - (SpotCount - 1) : 0x10;
                RenDev->SetPixelShaderConstants(Register, &PixelLights[Register].x, SpotCount);
            }
        }

        bool LastPass = !Lights && !Spots && (ShadowPass || !HasShadowSpots)
                        && RI->VirtualSlot100();
        if (LastPass || LightCount || SpotCount || Ambient.x != 0.f || Ambient.y != 0.f
            || Ambient.z != 0.f || Ambient.w != 0.f || Fog.x != 0.f || Fog.y != 0.f
            || Fog.z != 0.f || HasLightmap || !Drawn) {
            if (LastPass) {
                // The alpha of the target
                RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ONE);
                RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ZERO);
            }
            RenDev->Device->SetVertexShaderConstantB(0, VertexOptions, 8);
            SetPixelShaderOptions(RenDev, PixelOptions);
            RecordShader(RenDev, VertexOptions, PixelOptions, Pass->Kind);
            if (Pass->Kind == 1 || Pass->Kind == 3)
                RenDev->SetVertexShaderConstants(0x7d, &Ambient.x, 1);
            PixelLights[14] = Fog;
            SetVector(PixelLights[15], Ambient.x, Ambient.y, Ambient.z, 0.0001f);
            INT Register = Fogged ? 14 : 15;
            RenDev->SetPixelShaderConstants(Register, &PixelLights[Register].x, Fogged ? 2 : 1);
            SetVector(Ambient, 0.f, 0.f, 0.f, 0.f);
            SetVector(Fog, 0.f, 0.f, 0.f, 0.f);
            RI->DrawSides(Pass, Material.BackLight, Material.BackLightScale);
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
            if (Pass->Kind == 0)
                RenDev->SetTexture(9, RI->GetTexture(RI->GetSharedTexture(0))->Texture);
            HasLightmap = false;
            Drawn = true;
        }

        if (!Lights && !Spots && !ShadowPass && HasShadowSpots) {
            // The lights with a shadow come in a second round. They count where the alpha of the
            // target lets them.
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_DESTALPHA);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
            ShadowPass = true;
            Spots = Constants->SpotLights;
            MoreSpots = Constants->unk_8;
        }
    } while (Lights || Spots);

    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
    if (HasEnvironment) {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
        IDirect3DTexture9 *SelfNormal = Material.unk_3c ? Normal : 0;
        IDirect3DTexture9 *RainNormal = RI->GetTexture(Material.RainNormal)->Texture;
        IDirect3DCubeTexture9 *Environment = RI->GetTexture(Material.Environment)->CubeTexture;
        FD3DEnvironmentPass1 Options = {
            SelfNormal, RainNormal, Environment, SpecularMask, Height,
            FGetHSV(Material.State.EnvironmentHue, Material.State.EnvironmentSaturation,
                    Material.State.EnvironmentBrightness),
            Material.State.WaterLevel,
            Material.RainScale,
            Material.IsRaining,
            Material.RainFade,
            Material.RainFade2,
            Material.State.SpecularMaskMapFactor * (1.f / 255.f),
            Material.State.SpecularMaskLevel * (1.f / 255.f),
            Material.State.SpecularFresnelTerm,
            HeightScale,
            { false, Fogged, FogAlpha, FogLight }
        };
        DrawEnvironment3(RI, Pass, Options);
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
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    if (Material.State.PunchThroughLevel > 0)
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    if (RI->VirtualSlot100())
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
}
