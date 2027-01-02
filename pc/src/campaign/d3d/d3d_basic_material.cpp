// d3d_basic_material.cpp -- how the Direct3D interface prepares and draws the basic material
#include "../actor/controllers.h"
#include "../actor/lights.h"
#include "../core/app_memory.h"
#include "../lib/d3dx/math_functions.h"
#include "../materials/color_conversion.h"
#include "d3d_basic_material.h"
#include "shader_vectors.h"

// The constants that all passes of a surface have. The name is invented.
static inline const FSurfaceConstants *GetConstants(const FMaterialPass *Pass)
{
    return (const FSurfaceConstants *)Pass->Constants;
}

// BlendStates: a state between two others, for a material that is getting wet or dry. The name is invented.
void BlendStates(FSCX_basic_material_state &Out, const FSCX_basic_material_state *First,
                 const FSCX_basic_material_state *Second, FLOAT Alpha)
{
    Out.SpecularExponentMapFactor = (BYTE)(First->SpecularExponentMapFactor * (1.f - Alpha) + Second->SpecularExponentMapFactor * Alpha);
    Out.SpecularExponentLevel = (BYTE)(First->SpecularExponentLevel * (1.f - Alpha) + Second->SpecularExponentLevel * Alpha);
    Out.SpecularMaskMapFactor = (BYTE)(First->SpecularMaskMapFactor * (1.f - Alpha) + Second->SpecularMaskMapFactor * Alpha);
    Out.SpecularMaskLevel = (BYTE)(First->SpecularMaskLevel * (1.f - Alpha) + Second->SpecularMaskLevel * Alpha);
    Out.SpecularFresnelTerm = (BYTE)(First->SpecularFresnelTerm * (1.f - Alpha) + Second->SpecularFresnelTerm * Alpha);
    Out.LightingTranslucency = (BYTE)(First->LightingTranslucency * (1.f - Alpha) + Second->LightingTranslucency * Alpha);
    Out.SpecularBrightness = (BYTE)(First->SpecularBrightness * (1.f - Alpha) + Second->SpecularBrightness * Alpha);
    Out.SpecularHue = (BYTE)(First->SpecularHue * (1.f - Alpha) + Second->SpecularHue * Alpha);
    Out.SpecularSaturation = (BYTE)(First->SpecularSaturation * (1.f - Alpha) + Second->SpecularSaturation * Alpha);
    Out.DiffuseBrightness = (BYTE)(First->DiffuseBrightness * (1.f - Alpha) + Second->DiffuseBrightness * Alpha);
    Out.DiffuseHue = (BYTE)(First->DiffuseHue * (1.f - Alpha) + Second->DiffuseHue * Alpha);
    Out.DiffuseSaturation = (BYTE)(First->DiffuseSaturation * (1.f - Alpha) + Second->DiffuseSaturation * Alpha);
    Out.EnvironmentBrightness = (BYTE)(First->EnvironmentBrightness * (1.f - Alpha) + Second->EnvironmentBrightness * Alpha);
    Out.EnvironmentHue = (BYTE)(First->EnvironmentHue * (1.f - Alpha) + Second->EnvironmentHue * Alpha);
    Out.EnvironmentSaturation = (BYTE)(First->EnvironmentSaturation * (1.f - Alpha) + Second->EnvironmentSaturation * Alpha);
    Out.PunchThroughLevel = (BYTE)(First->PunchThroughLevel * (1.f - Alpha) + Second->PunchThroughLevel * Alpha);
    Out.WaterLevel = (BYTE)(First->WaterLevel * (1.f - Alpha) + Second->WaterLevel * Alpha);
}

// ReadState: the dry state of a material, which has the members of a state among its own. The name is invented.
void ReadState(FSCX_basic_material_state &Out, USCX_basic_material *Material)
{
    Out.SpecularExponentMapFactor = Material->SpecularExponentMapFactor;
    Out.SpecularExponentLevel = Material->SpecularExponentLevel;
    Out.SpecularMaskMapFactor = Material->SpecularMaskMapFactor;
    Out.SpecularMaskLevel = Material->SpecularMaskLevel;
    Out.SpecularFresnelTerm = Material->SpecularFresnelTerm;
    Out.LightingTranslucency = Material->LightingTranslucency;
    Out.SpecularBrightness = Material->SpecularBrightness;
    Out.SpecularHue = Material->SpecularHue;
    Out.SpecularSaturation = Material->SpecularSaturation;
    Out.DiffuseBrightness = Material->DiffuseBrightness;
    Out.DiffuseHue = Material->DiffuseHue;
    Out.DiffuseSaturation = Material->DiffuseSaturation;
    Out.EnvironmentBrightness = Material->EnvironmentBrightness;
    Out.EnvironmentHue = Material->EnvironmentHue;
    Out.EnvironmentSaturation = Material->EnvironmentSaturation;
    Out.PunchThroughLevel = Material->PunchThroughLevel;
    Out.WaterLevel = Material->WaterLevel;
}

// FD3DRenderInterface::SetMaterial: the first pass of a basic material, by what the device can do.
void FD3DRenderInterface::SetMaterial(USCX_basic_material *Material, FMaterialPass *Pass)
{
    UD3DRenderDevice *Device = RenDev;
    INT Side = Pass->unk_10;
    Device->SetRenderState(D3DSI_CullMode, Device->RenderInterface.bMirrored ? GMirroredCullModes[Side] : GCullModes[Side]);
    Device->SetTextureTransform(0, Material->BaseTransform);
    Device->SetTextureTransform(1, Material->NormalTransform);
    Device->SetTextureTransform(2, Material->SpecularTransform);
    Device->SetSamplerState(0, D3DSI_MinFilter, Device->MinFilter);
    Device->SetSamplerState(0, D3DSI_MagFilter, Device->MagFilter);
    Device->SetSamplerState(1, D3DSI_MinFilter, Device->MinFilter);
    Device->SetSamplerState(1, D3DSI_MagFilter, Device->MagFilter);

    FD3DBasicMaterial Values;
    ReadBasicMaterial(Values, Material, this, Pass);
    if (Device->ShaderLevel >= 4)
        DrawBasicMaterial3(this, Pass, Values);
    else if (Device->ShaderLevel >= 2)
        DrawBasicMaterial2(this, Pass, Values, Device->ShaderLevel == 3);
    else
        DrawBasicMaterial1(this, Pass, Values);

    if (Material->BaseTransform)
        Device->ResetTextureTransform(0);
    if (Material->NormalTransform)
        Device->ResetTextureTransform(1);
    if (Material->SpecularTransform)
        Device->ResetTextureTransform(2);
    Device->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
    Device->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
    Device->SetSamplerState(1, D3DSI_MinFilter, D3DTEXF_LINEAR);
    Device->SetSamplerState(1, D3DSI_MagFilter, D3DTEXF_LINEAR);
}

// What the vertex shaders of a spot light need. The names are invented.
struct FD3DSpotConstants {
    FMatrix WorldToTexture;
    D3DXVECTOR4 Position;
    D3DXVECTOR4 Color;
    D3DXVECTOR4 BackColor;
    D3DXVECTOR4 DistancePlane;
};

// The lights that the vertex shaders get at once. The name is invented.
struct FD3DLightConstants {
    D3DXVECTOR4 Positions[4];
    D3DXVECTOR4 Colors[4];
};

// The same and how much light comes through from behind. The name is invented.
struct FD3DDiffuseConstants : public FD3DLightConstants {
    D3DXVECTOR4 BackLight;
};

// Draws the light of one light that has a texture. The constants hold the matrix for the texture (0x14), the place of the
// light in the space of the surface (0x18), its color (0x19, 0x1a) and the depth of a point in the light (0x1b). The name
// is invented.
static __forceinline void DrawSpotLight(FD3DRenderInterface *RI, UD3DRenderDevice *RenDev, FD3DBasicMaterial &Material,
                                        FD3DBasicPasses1 &Passes, const FDynamicLight *Light, ALight *Actor,
                                        bool WithShadow)
{
    RenDev->SetTexture(0, RI->GetTexture((UBitmapMaterial *)(Actor->SpotTexture ? Actor->SpotTexture
                                                                                : RI->GetSharedTexture(1)))->Texture);

    TShaderConstants<0x14, 8> Constants;
    D3DXVec3Transform(&Constants[0x18], (D3DXVECTOR3 *)&Light->Position, (D3DXMATRIX *)&RI->State.Transforms[1]);
    FLOAT Back = -Material.BackLight;
    FLOAT Front = Material.State.LightingTranslucency ? 1.f - Back : 0.f;
    FLOAT Red = Light->DiffuseColor.X * Passes.Diffuse.x;
    Constants[0x19].x = Red;
    FLOAT Green = Light->DiffuseColor.Y * Passes.Diffuse.y;
    Constants[0x19].y = Green;
    FLOAT Blue = Light->DiffuseColor.Z * Passes.Diffuse.z;
    Constants[0x19].z = Blue;
    Constants[0x19].w = Front;
    Constants[0x1a].x = Red * Back;
    Constants[0x1a].y = Green * Back;
    Constants[0x1a].z = Blue * Back;
    Constants[0x1a].w = 5.f;
    D3DXVECTOR4 Color(0.f, 0.f, 0.f, 1.f);
    if (!WithShadow) {
        Color.x = Passes.Ambient.x * Passes.Diffuse.x * 0.5f;
        Color.y = Passes.Ambient.y * Passes.Diffuse.y * 0.5f;
        Color.z = Passes.Ambient.z * Passes.Diffuse.z * 0.5f;
        SetVector(Passes.Ambient, 0.f, 0.f, 0.f, 0.f);
    }
    SetPixelVector(RenDev, 1, Color);

    const FMatrix &ToWorld = RI->State.Transforms[0];
    memcpy(&Constants[0x14], &Light->WorldToTexture, sizeof(FMatrix));
    FLOAT Scale = 1.f / Actor->DiffuseRadius;
    Constants[0x1b].x = (ToWorld.M[0][0] * Light->WorldToLight.M[0][0]
                         + (ToWorld.M[0][1] * Light->WorldToLight.M[1][0]
                         + ToWorld.M[0][2] * Light->WorldToLight.M[2][0]
                         + ToWorld.M[0][3] * Light->WorldToLight.M[3][0])) * Scale;
    Constants[0x1b].y = (ToWorld.M[1][0] * Light->WorldToLight.M[0][0]
                         + ToWorld.M[1][1] * Light->WorldToLight.M[1][0]
                         + ToWorld.M[1][2] * Light->WorldToLight.M[2][0]
                         + ToWorld.M[1][3] * Light->WorldToLight.M[3][0]) * Scale;
    Constants[0x1b].z = (ToWorld.M[2][0] * Light->WorldToLight.M[0][0]
                         + ToWorld.M[2][1] * Light->WorldToLight.M[1][0]
                         + ToWorld.M[2][2] * Light->WorldToLight.M[2][0]
                         + ToWorld.M[2][3] * Light->WorldToLight.M[3][0]) * Scale;
    Constants[0x1b].w = (ToWorld.M[3][0] * Light->WorldToLight.M[0][0]
                         + ToWorld.M[3][1] * Light->WorldToLight.M[1][0]
                         + ToWorld.M[3][2] * Light->WorldToLight.M[2][0]
                         + ToWorld.M[3][3] * Light->WorldToLight.M[3][0]) * Scale;
    RenDev->SetVertexShaderConstants(0x14, Constants.Values[0], 8);
}

// DrawSpotLights: adds the lights that have a texture, either those with a shadow or the others. The name is invented.
void DrawSpotLights(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                    FD3DBasicPasses1 &Passes, bool WithShadow)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    FDynamicLightLink *Link = GetConstants(Pass)->SpotLights;
    if (!Link)
        return;
    bool Drew = false;
    for (; Link; Link = Link->Next) {
        FDynamicLight *Light = Link->Light;
        ALight *Actor = Light->Actor;
        bool HasShadow = Actor->ShadowsTurnOffDistance == 0.f || Light->unk_90 < 1.f;
        if (((Light->Flags & 0x10) && RI->unk_194 && HasShadow) != WithShadow)
            continue;
        if (!Drew) {
            RenDev->SetVertexShader(GSpotLightVertexShaders[Pass->Kind], Pass->Kind);
            RenDev->SetPlainPixelShader(GSpotLightPixelShaders[Pass->Kind]);
            RenDev->SetTexture(1, Passes.Normal);
            RenDev->SetTexture(2, Passes.DiffuseCube);
            RenDev->SetTexture(3, RI->GetTexture((UBitmapMaterial *)RI->GetSharedTexture(6))->Texture);
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_BORDER);
            RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_BORDER);
            RenDev->SetSamplerState(3, D3DSI_AddressU, D3DTADDRESS_BORDER);
            RenDev->SetStageState(0, D3DSI_TextureTransformFlags, D3DTTFF_PROJECTED);
            Passes.unk_45 = true;
            Passes.Drawn = true;
        }
        DrawSpotLight(RI, RenDev, Material, Passes, Light, Actor, WithShadow);
        RI->DrawSides(Pass, Material.BackLight, Material.BackLightScale);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        Drew = true;
    }
    RenDev->SetStageState(0, D3DSI_TextureTransformFlags, 0);
    if (!WithShadow)
        Passes.unk_47 = Drew;
}

// SetDiffuseLights: hands up to four lights to the vertex shader. The name is invented.
bool SetDiffuseLights(FD3DRenderInterface *RI, FDynamicLightLink *Link, FLOAT BackLight, const D3DXVECTOR4 &Color)
{
    FD3DDiffuseConstants Lights;
    appMemset(&Lights, 0, sizeof(Lights));
    UINT Count = 0;
    while (Link) {
        FDynamicLight *Light = Link->Light;
        if ((Light->Flags & 0x800) || Count >= 4)
            break;
        ALight *Actor = Light->Actor;
        D3DXVec3Transform(&Lights.Positions[Count], (D3DXVECTOR3 *)&Light->Position,
                          (D3DXMATRIX *)&RI->State.Transforms[1]);
        Lights.Positions[Count].w = Light->unk_88;
        FLOAT Falloff = 100.f / Actor->DiffuseRadius;
        FLOAT Rate = -((Falloff * 0.5f + 2.f) * Falloff);
        FLOAT Scale = RI->RenDev->ShaderLevel >= 4 ? Actor->SM3_LightIntensity * (2.f / 255.f) : 1.f;
        SetColor(Lights.Colors[Count], Light->DiffuseColor.X * Color.x * Scale, Light->DiffuseColor.Y * Color.y * Scale,
                 Light->DiffuseColor.Z * Color.z * Scale);
        Lights.Colors[Count].w = Rate;
        Link = Link->Next;
        Light->Flags |= 0x800;
        Count++;
    }
    if (!Count)
        return false;
    SetColor(Lights.BackLight, BackLight, BackLight, BackLight, 5.f);
    RI->RenDev->SetVertexShaderConstants(0x14, &Lights.Positions[0].x, 9);
    return true;
}

// SetSpecularLights: hands the highlights of up to four lights to the vertex shader. The name is invented.
bool SetSpecularLights(FD3DRenderInterface *RI, FMaterialPass *Pass, const D3DXVECTOR4 &Color, FDynamicLightLink *Link)
{
    FD3DLightConstants Lights;
    appMemset(&Lights, 0, sizeof(Lights));
    UINT Count = 0;
    for (; Link; Link = Link->Next) {
        if (Count >= 4)
            break;
        FDynamicLight *Light = Link->Light;
        ALight *Actor = Light->Actor;
        D3DXVec3Transform(&Lights.Positions[Count], (D3DXVECTOR3 *)&Light->Position,
                          (D3DXMATRIX *)&RI->State.Transforms[1]);
        Lights.Positions[Count].w = Light->unk_8c;
        FLOAT Range = Actor->DiffuseRadius * 0.01f;
        FLOAT Scale = RI->RenDev->ShaderLevel >= 2 ? Actor->SM3_LightSpecularIntensity * (2.f / 255.f) : 1.f;
        SetColor(Lights.Colors[Count], Light->SpecularColor.X * Color.x * Scale * 4.f,
                 Light->SpecularColor.Y * Color.y * Scale * 4.f, Light->SpecularColor.Z * Color.z * Scale * 4.f);
        Lights.Colors[Count].w = 2.f / Range - 0.5f / (Range * Range);
        Count++;
    }
    if (!Count)
        return false;
    RI->RenDev->SetVertexShaderConstants(0x7e, &Lights.Positions[0].x, 8);
    return true;
}

// DrawDiffuseLights: adds the light of all lights, for a mesh at once and else one after the other. The name is
// invented.
void DrawDiffuseLights(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                       FD3DBasicPasses1 &Passes)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    FDynamicLightLink *Link = GetConstants(Pass)->Lights;
    if (!Link)
        return;
    bool Drew = false;
    if (Pass->Kind == 2) {
        if (SetDiffuseLights(RI, Link, -Material.BackLight, Passes.Diffuse)) {
            RenDev->SetVertexShader(14, Pass->Kind);
            RenDev->SetPlainPixelShader(15);
            RenDev->SetTexture(1, Passes.Normal);
            RenDev->SetTexture(3, Passes.DiffuseCube);
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            FLOAT Color[4] = { Passes.Ambient.x * Passes.Diffuse.x * 0.5f, Passes.Ambient.y * Passes.Diffuse.y * 0.5f,
                Passes.Ambient.z * Passes.Diffuse.z * 0.5f, 1.f };
            SetVector(Passes.Ambient, 0.f, 0.f, 0.f, 0.f);
            RenDev->SetPixelShaderConstants(1, Color, 1);
            RI->DrawSides(Pass, Material.BackLight, Material.BackLightScale);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
            Drew = true;
            Passes.DrewLights = true;
            Passes.Drawn = true;
        }
    } else {
        for (; Link; Link = Link->Next) {
            FDynamicLight *Light = Link->Light;
            if (!(Light->Flags & 0x800)) {
                if (!Drew) {
                    RenDev->SetVertexShader(GDiffuseVertexShaders[Pass->Kind], Pass->Kind);
                    RenDev->SetPlainPixelShader(GDiffusePixelShaders[Pass->Kind]);
                    RenDev->SetTexture(1, Passes.Normal);
                    RenDev->SetTexture(2, Passes.DiffuseCube);
                    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
                    Passes.DrewLights = true;
                    Passes.Drawn = true;
                }
                FLOAT Color[4] = { Passes.Ambient.x * Passes.Diffuse.x, Passes.Ambient.y * Passes.Diffuse.y,
                    Passes.Ambient.z * Passes.Diffuse.z, 1.f };
                SetVector(Passes.Ambient, 0.f, 0.f, 0.f, 0.f);
                DrawLitPass(RI, Pass, 1, Material, Passes, *(D3DXVECTOR4 *)Color, false);
                RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
                Light->Flags |= 0x800;
                Drew = true;
            }
        }
    }
    Passes.DrewDiffuse |= Drew;
}

// DrawBaseOverLight: multiplies the light in the target by the texture and takes the highlight mask along. The name is
// invented.
void DrawBaseOverLight(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                       FD3DBasicPasses1 &Passes)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    RenDev->SetTexture(0, Passes.Base);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_DESTCOLOR);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_SRCCOLOR);
    if (!Passes.HasSpecular) {
        RenDev->SetVertexShader(35, Pass->Kind);
        RenDev->SetPlainPixelShader(46);
        RenDev->SetPixelShaderConstant(0, 1.f, 1.f, 1.f, 0.f);
        Pass->Draw(RI);
        return;
    }
    RenDev->SetTexture(2, Passes.SpecularMask);
    FLOAT MapFactor = Material.State.SpecularMaskMapFactor * (1.f / 512.f);
    FLOAT Level = Material.State.SpecularMaskLevel * (1.f / 512.f);
    if (Material.State.SpecularFresnelTerm < 255) {
        RenDev->SetTexture(1, Passes.Normal);
        RenDev->SetVertexShader(Pass->unk_c && !Pass->unk_d ? 71 : GBaseMaskVertexShaders[Pass->Kind], Pass->Kind);
        RenDev->SetPlainPixelShader(5);
        RenDev->SetVertexShaderConstant(0x14, 0.f, 0.f, MapFactor, Level);
        FLOAT Fresnel = Material.State.SpecularFresnelTerm * (1.f / 255.f);
        RenDev->SetPixelShaderConstant(0, 0.f, 0.f, 1.f - Fresnel, Fresnel);
        RenDev->SetTexture(3, Passes.NormalizeCube);
        RI->DrawSides(Pass, 0.f, 0.f);
    } else {
        RenDev->SetVertexShader(Pass->unk_c && !Pass->unk_d ? 70 : 35, Pass->Kind);
        RenDev->SetPlainPixelShader(4);
        RenDev->SetVertexShaderConstant(0x14, 0.f, 0.f, MapFactor, Level);
        Pass->Draw(RI);
    }
}

// DrawSpecularMask: writes how strong the highlights are into the alpha of the target. The name is invented.
void DrawSpecularMask(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                      FD3DBasicPasses1 &Passes, FLOAT Scale)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    RenDev->SetTexture(2, Passes.SpecularMask);
    FLOAT MapFactor = Material.State.SpecularMaskMapFactor * Scale * (1.f / 255.f);
    FLOAT Level = Material.State.SpecularMaskLevel * Scale * (1.f / 255.f);
    if (Material.State.SpecularFresnelTerm < 255) {
        RenDev->SetTexture(1, Passes.Normal);
        RenDev->SetVertexShader(Pass->unk_d ? 55 : GSpecularMaskVertexShaders[Pass->Kind], Pass->Kind);
        RenDev->SetPlainPixelShader(7);
        RenDev->SetVertexShaderConstant(0x14, 0.f, 0.f, MapFactor, Level);
        FLOAT Fresnel = Material.State.SpecularFresnelTerm * (1.f / 255.f);
        RenDev->SetPixelShaderConstant(0, 0.f, 0.f, 1.f - Fresnel, Fresnel);
        RenDev->SetTexture(3, Passes.NormalizeCube);
        RI->DrawSides(Pass, 0.f, 0.f);
        Passes.Drawn = true;
    } else {
        RenDev->SetVertexShader(Pass->unk_c && !Pass->unk_d ? 70 : 35, Pass->Kind);
        RenDev->SetPlainPixelShader(6);
        RenDev->SetVertexShaderConstant(0x14, 0.f, 0.f, MapFactor, Level);
        Pass->Draw(RI);
        Passes.Drawn = true;
    }
}

// DrawLitPass: draws with up to two lights and hands their colors to the pixel shader. The name is invented.
void DrawLitPass(FD3DRenderInterface *RI, FMaterialPass *Pass, UINT Count, FD3DBasicMaterial &Material,
                 FD3DBasicPasses1 &Passes, const D3DXVECTOR4 &LastColor, bool AddDiffuse)
{
    const FSurfaceConstants *Surface = GetConstants(Pass);
    D3DXVECTOR4 Positions[2];
    D3DXVECTOR4 Colors[4];
    UINT Index = 0;
    for (FDynamicLightLink *Link = Surface->Lights; Link && Index < Count; Link = Link->Next) {
        FDynamicLight *Light = Link->Light;
        ALight *Actor = Light->Actor;
        if (!(Light->Flags & 0x800)) {
            D3DXVec3Transform(&Positions[Index], (D3DXVECTOR3 *)&Light->Position,
                              (D3DXMATRIX *)&RI->State.Transforms[1]);
            Positions[Index].w = Material.State.LightingTranslucency ? Material.BackLight + 1.f : 0.f;
            FLOAT Falloff = 100.f / Actor->DiffuseRadius;
            SetColor(Colors[Index], Light->DiffuseColor.X * Passes.Diffuse.x, Light->DiffuseColor.Y * Passes.Diffuse.y,
                     Light->DiffuseColor.Z * Passes.Diffuse.z);
            Colors[Index].w = (-(Falloff * 0.5f + 2.f) * Falloff) * 0.5f;
            Index++;
            Light->Flags |= 0x800;
        }
    }
    Colors[Count] = LastColor;
    if (AddDiffuse) {
        Count++;
        Colors[Count] = Passes.Diffuse;
    }
    RI->RenDev->SetVertexShaderConstants(0x14, &Positions[0].x, Count);
    RI->RenDev->SetPixelShaderConstants(0, &Colors[0].x, Count + 1);
    RI->DrawSides(Pass, Material.BackLight, Material.BackLightScale);
}

// The same with the last color as four numbers.
static __forceinline void DrawLitPass(FD3DRenderInterface *RI, FMaterialPass *Pass, UINT Count, FD3DBasicMaterial &Material,
                                      FD3DBasicPasses1 &Passes, FLOAT Red, FLOAT Green, FLOAT Blue, FLOAT Alpha,
                                      bool AddDiffuse)
{
    FLOAT Color[4] = { Red, Green, Blue, Alpha };
    DrawLitPass(RI, Pass, Count, Material, Passes, *(D3DXVECTOR4 *)Color, AddDiffuse);
}

// DrawCombinedPass: draws the texture, the light and the highlight mask of a surface at once where few lights reach it.
// Returns whether it did. The name is invented.
bool DrawCombinedPass(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material, FD3DBasicPasses1 &Passes)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    const FSurfaceConstants *Constants = GetConstants(Pass);
    switch (Pass->Kind) {
    case 0:
        switch (Constants->CombinedPasses) {
        case 1: {
            RenDev->SetTexture(0, Passes.Base);
            RenDev->SetTexture(2, Passes.SpecularMask);
            RenDev->SetTexture(3, Passes.Lightmap);
            RenDev->SetVertexShader(37, Pass->Kind);
            RenDev->SetPlainPixelShader(45);
            FLOAT Colors[2][4] = {
                { Passes.Ambient.x, Passes.Ambient.y, Passes.Ambient.z,
                  Material.State.SpecularMaskMapFactor * (1.f / 255.f) },
                { Passes.Diffuse.x * 0.5f, Passes.Diffuse.y * 0.5f, Passes.Diffuse.z * 0.5f,
                  Material.State.SpecularMaskLevel * (1.f / 255.f) }
            };
            Colors[0][0] *= Colors[1][0];
            Colors[0][1] *= Colors[1][1];
            Colors[0][2] *= Colors[1][2];
            RenDev->SetPixelShaderConstants(0, Colors[0], 2);
            Pass->Draw(RI);
            Passes.Drawn = true;
            Passes.DrewMask = Material.State.SpecularFresnelTerm == 255;
            return true;
        }
        case 2: {
            RenDev->SetTexture(0, Passes.Base);
            RenDev->SetTexture(1, Passes.Normal);
            RenDev->SetTexture(2, Passes.DiffuseCube);
            RenDev->SetTexture(3, Passes.Lightmap);
            RenDev->SetVertexShader(2, Pass->Kind);
            RenDev->SetPlainPixelShader(9);
            DrawLitPass(RI, Pass, 1, Material, Passes, Passes.Ambient.x * Passes.Diffuse.x * 0.5f, Passes.Ambient.y * Passes.Diffuse.y * 0.5f, Passes.Ambient.z * Passes.Diffuse.z * 0.5f, 0.f, true);
            Passes.DrewDiffuse = true;
            Passes.Drawn = true;
            return true;
        }
        }
        break;
    case 1:
    case 3:
        switch (Constants->CombinedPasses) {
        case 1: {
            FLOAT MapFactor = Material.State.SpecularMaskMapFactor * (1.f / 255.f);
            FLOAT Level = Material.State.SpecularMaskLevel * (1.f / 255.f);
            RenDev->SetTexture(0, Passes.Base);
            RenDev->SetTexture(2, Passes.SpecularMask);
            if (Pass->unk_c) {
                RenDev->SetVertexShader(80, Pass->Kind);
                FLOAT Values[2][4];
                Values[0][0] = Passes.Ambient.x * Passes.Diffuse.x;
                Values[0][1] = Passes.Ambient.y * Passes.Diffuse.y;
                Values[0][2] = Passes.Ambient.z * Passes.Diffuse.z;
                Values[0][3] = Level;
                D3DXVECTOR4 Half = Passes.Diffuse;
                ScaleVector(Half, 0.5f);
                *(D3DXVECTOR4 *)Values[1] = Half;
                RenDev->SetVertexShaderConstants(0x1c, Values[0], 2);
            } else {
                RenDev->SetVertexShader(35, Pass->Kind);
                SetVertexVector(RenDev, 0x14, D3DXVECTOR4(Passes.Ambient.x * Passes.Diffuse.x,
                                                Passes.Ambient.y * Passes.Diffuse.y,
                                                Passes.Ambient.z * Passes.Diffuse.z, Level));
            }
            RenDev->SetPlainPixelShader(55);
            SetPixelVector(RenDev, 0, D3DXVECTOR4(0.f, 0.f, 0.f, MapFactor));
            RI->DrawSides(Pass, 0.f, 0.f);
            Passes.Drawn = true;
            Passes.DrewMask = Material.State.SpecularFresnelTerm == 255;
            return true;
        }
        case 2: {
            RenDev->SetTexture(0, Passes.Base);
            RenDev->SetTexture(1, Passes.Normal);
            RenDev->SetTexture(2, Passes.SpecularMask);
            RenDev->SetTexture(3, Passes.DiffuseCube);
            RenDev->SetPlainPixelShader(58);
            FLOAT Level = Material.State.SpecularMaskLevel * (1.f / 255.f);
            if (Pass->unk_c) {
                FLOAT OtherLevel = 0.f;
                if (Pass->unk_d) {
                    FLOAT Temp = Level;
                    Level = OtherLevel;
                    OtherLevel = Temp;
                }
                RenDev->SetVertexShader(72, Pass->Kind);
                FLOAT Colors[2][4] = {
                    { Passes.Ambient.x * 2.f, Passes.Ambient.y * 2.f, Passes.Ambient.z * 2.f,
                      Level },
                    { Passes.Diffuse.x * 0.25f, Passes.Diffuse.y * 0.25f, Passes.Diffuse.z * 0.25f,
                      OtherLevel }
                };
                RenDev->SetVertexShaderConstants(0x15, Colors[0], 2);
            } else {
                RenDev->SetVertexShader(57, Pass->Kind);
                SetVertexVector(RenDev, 0x15, D3DXVECTOR4(Passes.Ambient.x * Passes.Diffuse.x * 0.5f,
                                                Passes.Ambient.y * Passes.Diffuse.y * 0.5f,
                                                Passes.Ambient.z * Passes.Diffuse.z * 0.5f, Level));
            }
            DrawLitPass(RI, Pass, 1, Material, Passes, 0.f, 0.f, 0.f, Material.State.SpecularMaskMapFactor * (1.f / 255.f), false);
            Passes.DrewDiffuse = true;
            Passes.DrewMask = Material.State.SpecularFresnelTerm == 255;
            Passes.Drawn = true;
            return true;
        }
        case 3: {
            RenDev->SetTexture(0, Passes.Base);
            RenDev->SetTexture(1, Passes.Normal);
            RenDev->SetTexture(2, Passes.DiffuseCube);
            RenDev->SetTexture(3, Passes.DiffuseCube);
            RenDev->SetPlainPixelShader(60);
            if (Pass->unk_c) {
                RenDev->SetVertexShader(73, Pass->Kind);
                FLOAT Colors[2][4] = {
                    { Passes.Ambient.x, Passes.Ambient.y, Passes.Ambient.z,
                      0.f },
                    { Passes.Diffuse.x * 0.5f, Passes.Diffuse.y * 0.5f, Passes.Diffuse.z * 0.5f,
                      0.f }
                };
                RenDev->SetVertexShaderConstants(0x16, Colors[0], 2);
            } else {
                RenDev->SetVertexShader(58, Pass->Kind);
                SetVertexVector(RenDev, 0x16, D3DXVECTOR4(Passes.Ambient.x * Passes.Diffuse.x * 0.5f,
                                                Passes.Ambient.y * Passes.Diffuse.y * 0.5f,
                                                Passes.Ambient.z * Passes.Diffuse.z * 0.5f, 0.f));
            }
            DrawLitPass(RI, Pass, 2, Material, Passes, 1.f, 1.f, 1.f, 0.f, false);
            Passes.DrewDiffuse = true;
            Passes.Drawn = true;
            return true;
        }
        }
        break;
    case 2:
        if (Constants->CombinedPasses >= 2 && Constants->CombinedPasses <= 4) {
            FLOAT MapFactor = Material.State.SpecularMaskMapFactor * (1.f / 255.f);
            FLOAT Level = Material.State.SpecularMaskLevel * (1.f / 255.f);
            RenDev->SetVertexShader(14, 2);
            RenDev->SetPlainPixelShader(16);
            RenDev->SetTexture(0, Passes.Base);
            RenDev->SetTexture(1, Passes.Normal);
            RenDev->SetTexture(2, Passes.SpecularMask);
            RenDev->SetTexture(3, Passes.DiffuseCube);
            SetDiffuseLights(RI, Constants->Lights, -Material.BackLight, Passes.Diffuse);
            FLOAT Colors[2][4] = {
                { Passes.Ambient.x * Passes.Diffuse.x * 0.5f, Passes.Ambient.y * Passes.Diffuse.y * 0.5f,
                  Passes.Ambient.z * Passes.Diffuse.z * 0.5f, 0.f },
                { 0.f, 0.f, MapFactor, Level }
            };
            RenDev->SetPixelShaderConstants(0, Colors[0], 2);
            RI->DrawSides(Pass, Material.BackLight, Material.BackLightScale);
            Passes.DrewLights = true;
            Passes.DrewDiffuse = true;
            Passes.DrewMask = Material.State.SpecularFresnelTerm == 255;
            Passes.Drawn = true;
            return true;
        }
        break;
    }
    return false;
}

// Gives a texture to a stage. The bytes of DrawLayeredPasses prove that the stage comes as an INT. The name is invented.
static __forceinline void SetStageTexture(UD3DRenderDevice *RenDev, INT Stage, IDirect3DBaseTexture9 *Texture)
{
    RenDev->SetTexture(Stage, Texture);
}

// DrawLayeredPasses: draws the light of a surface into an empty target, multiplies it by the texture and adds the light
// that the texture does not change. The name is invented.
void DrawLayeredPasses(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                       FD3DBasicPasses1 &Passes)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    const FSurfaceConstants *Constants = GetConstants(Pass);
    if (Constants->unk_39)
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    switch (Pass->Kind) {
    case 1:
    case 3:
        if (RI->Viewport->Actor->bPassFlowOptimization && Constants->LightCount) {
            if (Constants->LightCount > 1) {
                SetStageTexture(RenDev, 1, Passes.Normal);
                SetStageTexture(RenDev, 2, Passes.DiffuseCube);
                SetStageTexture(RenDev, 3, Passes.DiffuseCube);
                RenDev->SetPlainPixelShader(59);
                if (Pass->unk_c) {
                    RenDev->SetVertexShader(73, Pass->Kind);
                    TShaderConstants<0x16, 2> Colors;
                    SetVector(Colors[0x16], Passes.Ambient.x, Passes.Ambient.y, Passes.Ambient.z, 0.f);
                    SetVector(Colors[0x17], Passes.Diffuse.x * 0.5f, Passes.Diffuse.y * 0.5f, Passes.Diffuse.z * 0.5f, 0.f);
                    RenDev->SetVertexShaderConstants(0x16, Colors.Values[0], Colors.GetCount());
                } else {
                    RenDev->SetVertexShader(58, Pass->Kind);
                    SetVertexVector(RenDev, 0x16, D3DXVECTOR4(Passes.Ambient.x * Passes.Diffuse.x * 0.5f,
                                                    Passes.Ambient.y * Passes.Diffuse.y * 0.5f,
                                                    Passes.Ambient.z * Passes.Diffuse.z * 0.5f, 0.f));
                }
                DrawLitPass(RI, Pass, 2, Material, Passes, 1.f, 1.f, 1.f, 1.f, false);
            } else {
                SetStageTexture(RenDev, 1, Passes.Normal);
                SetStageTexture(RenDev, 3, Passes.DiffuseCube);
                RenDev->SetPlainPixelShader(57);
                if (Pass->unk_c) {
                    RenDev->SetVertexShader(72, Pass->Kind);
                    TShaderConstants<0x15, 2> Colors;
                    SetVector(Colors[0x15], Passes.Ambient.x, Passes.Ambient.y, Passes.Ambient.z, 0.f);
                    SetVector(Colors[0x16], Passes.Diffuse.x * 0.5f, Passes.Diffuse.y * 0.5f, Passes.Diffuse.z * 0.5f, 0.f);
                    RenDev->SetVertexShaderConstants(0x15, Colors.Values[0], Colors.GetCount());
                } else {
                    RenDev->SetVertexShader(57, Pass->Kind);
                    SetVertexVector(RenDev, 0x15, D3DXVECTOR4(Passes.Ambient.x * Passes.Diffuse.x * 0.5f,
                                                    Passes.Ambient.y * Passes.Diffuse.y * 0.5f,
                                                    Passes.Ambient.z * Passes.Diffuse.z * 0.5f, 0.f));
                }
                DrawLitPass(RI, Pass, 1, Material, Passes, 1.f, 1.f, 1.f, 1.f, false);
            }
            SetVector(Passes.Ambient, 0.f, 0.f, 0.f, 0.f);
            Passes.DrewDiffuse = true;
            Passes.Drawn = true;
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        } else {
            FD3DLightPasses Options;
            Options.unk_0 = 0x30;
            D3DXVECTOR4 Half = Passes.Diffuse;
            ScaleVector(Half, 0.5f);
            Options.Diffuse = Half;
            SetVector(Options.unk_14, 0.f, 0.f, 0.f, 0.f);
            Options.unk_24 = false;
            Options.Drawn = false;
            Options.BackLight = Material.BackLight;
            Options.BackLightScale = Material.BackLightScale;
            Options.unk_30 = false;
            Options.unk_31 = false;
            DrawLightPasses(RI, Pass, Options);
            Passes.Drawn = Passes.Drawn || Options.Drawn;
            if (Passes.Drawn)
                RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
            else
                RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
        }
        break;
    case 0:
        if (RI->Viewport->Actor->bPassFlowOptimization && Constants->LightCount) {
            if (Constants->LightCount > 1) {
                SetStageTexture(RenDev, 0, Passes.DiffuseCube);
                SetStageTexture(RenDev, 1, Passes.Normal);
                SetStageTexture(RenDev, 2, Passes.DiffuseCube);
                SetStageTexture(RenDev, 3, Passes.Lightmap);
                RenDev->SetVertexShader(3, Pass->Kind);
                RenDev->SetPlainPixelShader(11);
                DrawLitPass(RI, Pass, 2, Material, Passes, Passes.Ambient.x * Passes.Diffuse.x * 0.5f,
                                            Passes.Ambient.y * Passes.Diffuse.y * 0.5f,
                                            Passes.Ambient.z * Passes.Diffuse.z * 0.5f, 1.f, true);
                Passes.DrewDiffuse = true;
            } else {
                SetStageTexture(RenDev, 1, Passes.Normal);
                SetStageTexture(RenDev, 2, Passes.DiffuseCube);
                SetStageTexture(RenDev, 3, Passes.Lightmap);
                RenDev->SetVertexShader(2, Pass->Kind);
                RenDev->SetPlainPixelShader(10);
                DrawLitPass(RI, Pass, 1, Material, Passes, Passes.Ambient.x * Passes.Diffuse.x * 0.5f,
                                            Passes.Ambient.y * Passes.Diffuse.y * 0.5f,
                                            Passes.Ambient.z * Passes.Diffuse.z * 0.5f, 1.f, true);
                Passes.DrewDiffuse = true;
            }
        } else {
            RenDev->SetPlainPixelShader(44);
            SetStageTexture(RenDev, 3, Passes.Lightmap);
            RenDev->SetVertexShader(37, Pass->Kind);
            FLOAT Values[2][4];
            *(D3DXVECTOR4 *)Values[0] = Passes.Diffuse;
            Values[1][0] = Passes.Ambient.x * Passes.Diffuse.x * 0.5f;
            Values[1][1] = Passes.Ambient.y * Passes.Diffuse.y * 0.5f;
            Values[1][2] = Passes.Ambient.z * Passes.Diffuse.z * 0.5f;
            Values[1][3] = 0.f;
            RenDev->SetPixelShaderConstants(0, Values[0], 2);
            Pass->Draw(RI);
        }
        SetVector(Passes.Ambient, 0.f, 0.f, 0.f, 0.f);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        Passes.Drawn = true;
        break;
    }

    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_DESTALPHA);
    DrawSpotLights(RI, Pass, Material, Passes, true);
    if (Passes.unk_45) {
        RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
        RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
        RenDev->SetSamplerState(3, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    }
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    DrawSpotLights(RI, Pass, Material, Passes, false);
    if (Passes.unk_47) {
        RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
        RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
        RenDev->SetSamplerState(3, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    }
    DrawDiffuseLights(RI, Pass, Material, Passes);
    if (Passes.Ambient.x != 0.f || Passes.Ambient.y != 0.f || Passes.Ambient.z != 0.f || Passes.Ambient.w != 0.f) {
        RenDev->SetVertexShader(35, Pass->Kind);
        RenDev->SetPlainPixelShader(42);
        SetPixelVector(RenDev, 0, D3DXVECTOR4(Passes.Ambient.x * Passes.Diffuse.x, Passes.Ambient.y * Passes.Diffuse.y,
                                              Passes.Ambient.z * Passes.Diffuse.z, 1.f));
        RI->DrawSides(Pass, 0.f, 0.f);
        Passes.Drawn = true;
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    }
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    if (Passes.Drawn) {
        DrawBaseOverLight(RI, Pass, Material, Passes);
        Passes.DrewMask = !Constants->unk_39 || (Constants->unk_34 && Constants->unk_35);
    }
}

// DrawBasicPasses1: draws the basic material with shaders of version 1.1. The name is invented.
void DrawBasicPasses1(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material, FD3DBasicPasses1 Passes)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    const FSurfaceConstants *Constants = GetConstants(Pass);
    Passes.Base = RI->GetTexture(Material.Base)->Texture;
    if (Pass->Kind == 0) {
        if (Constants->unk_14)
            Passes.Lightmap = RI->CacheTexture(Constants->unk_14)->Texture;
        else
            Passes.Lightmap = RI->GetTexture((UBitmapMaterial *)RI->GetSharedTexture(0))->Texture;
    } else {
        Passes.Lightmap = 0;
    }
    Passes.Normal = RI->GetTexture(Material.Normal)->Texture;
    Passes.SelfNormal = Material.unk_3c ? Passes.Normal : 0;
    Passes.RainNormal = RI->GetTexture(Material.RainNormal)->Texture;
    Passes.NormalizeCube = RI->GetTexture((UBitmapMaterial *)RI->GetSharedTexture(2))->CubeTexture;
    Passes.DiffuseCube = RI->GetTexture((UBitmapMaterial *)RI->GetSharedTexture(
        Material.State.LightingTranslucency ? 3 : 2))->CubeTexture;
    FPlane Diffuse = FGetHSV(Material.State.DiffuseHue, Material.State.DiffuseSaturation,
                             Material.State.DiffuseBrightness);
    Passes.Diffuse.x = Diffuse.X;
    Passes.Diffuse.y = Diffuse.Y;
    Passes.Diffuse.z = Diffuse.Z;
    Passes.Diffuse.w = 0.f;
    Passes.Ambient = Constants->Ambient;
    Passes.HasEnvironment = Constants->HasEnvironment && Material.State.EnvironmentBrightness > 0 &&
                            Material.Environment;
    bool HasLights = Constants->unk_34 && (Constants->unk_10 || Constants->unk_8);
    Passes.HasSpecular = (HasLights || Passes.HasEnvironment) &&
                         (Material.State.SpecularMaskLevel ||
                          (Material.State.SpecularMaskMapFactor && Material.SpecularMask));
    if (Passes.HasSpecular)
        Passes.SpecularMask = RI->GetTexture(
            Material.SpecularMask ? Material.SpecularMask : (UBitmapMaterial *)RI->GetSharedTexture(1))->Texture;
    else
        Passes.SpecularMask = 0;
    for (FDynamicLightLink *Link = Constants->Lights; Link; Link = Link->Next)
        Link->Light->Flags &= ~0x800;

    if (RI->StencilMode != 1) {
        if (Material.State.PunchThroughLevel)
            RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_EQUAL);
        RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    } else {
        if (Material.State.PunchThroughLevel) {
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0);
            RenDev->SetVertexShader(35, Pass->Kind);
            RenDev->SetPlainPixelShader(46);
            RenDev->SetPixelShaderConstant(0, 0.f, 0.f, 0.f, 1.f);
            RenDev->SetTexture(0, Passes.Base);
            RenDev->SetRenderState(D3DSI_AlphaTestEnable, 1);
            RenDev->SetRenderState(D3DSI_AlphaRef, Material.State.PunchThroughLevel);
            RenDev->SetRenderState(D3DSI_AlphaFunc, D3DCMP_GREATEREQUAL);
            Pass->Draw(RI);
            RenDev->SetRenderState(D3DSI_AlphaTestEnable, 0);
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
            RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_EQUAL);
            RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
        }
    }

    if (!RI->Viewport->Actor->bPassFlowOptimization || !DrawCombinedPass(RI, Pass, Material, Passes))
        DrawLayeredPasses(RI, Pass, Material, Passes);

    if (Passes.HasSpecular) {
        if (!Passes.DrewMask) {
            if (Constants->unk_39 && Constants->unk_34 && Constants->unk_35) {
                RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
                RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_DESTALPHA);
                RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
            } else {
                RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
            }
            RenDev->SetRenderState(D3DSI_ColorWriteEnable, 8);
            DrawSpecularMask(RI, Pass, Material, Passes, 1.f);
            Passes.DrewMask = true;
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        }
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_DESTALPHA);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        if (HasLights) {
            FD3DSpecularPasses1 Options = {
                Passes.Normal, Passes.RainNormal, Passes.NormalizeCube,
                FGetHSV(Material.State.SpecularHue, Material.State.SpecularSaturation,
                        Material.State.SpecularBrightness),
                Material.State.SpecularExponentMapFactor, Material.State.SpecularExponentLevel,
                Material.State.WaterLevel, Material.RainScale, Material.IsRaining, Material.RainFade,
                Material.RainFade2
            };
            if (Constants->unk_39) {
                DrawSpecularSpots(RI, Pass, Options, true);
                if ((Constants->unk_34 && Constants->unk_36) || Material.Environment) {
                    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
                    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 8);
                    DrawSpecularMask(RI, Pass, Material, Passes, 1.f);
                    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
                    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
                }
            }
            if (Constants->unk_34 && Constants->unk_36) {
                DrawSpecularSpots(RI, Pass, Options, false);
                DrawSpecularLights(RI, Pass, Options);
            }
        }
        if (Passes.HasEnvironment) {
            IDirect3DCubeTexture9 *Environment = RI->GetTexture(Material.Environment)->CubeTexture;
            FD3DEnvironmentPass1 Options = {
                Passes.SelfNormal, Passes.RainNormal, Environment,
                Passes.SpecularMask, 0,
                FGetHSV(Material.State.EnvironmentHue, Material.State.EnvironmentSaturation,
                        Material.State.EnvironmentBrightness),
                Material.State.WaterLevel, Material.RainScale, Material.IsRaining, Material.RainFade,
                Material.RainFade2, 0.f, 0.f, 0, 0.f, { false }
            };
            DrawEnvironment(RI, Pass, Options);
        }
    }
    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
    if (!Passes.Drawn) {
        RenDev->SetVertexShader(35, Pass->Kind);
        RenDev->SetPlainPixelShader(42);
        RenDev->SetPixelShaderConstant(0, 0.f, 0.f, 0.f, 0.f);
        Pass->Draw(RI);
    }
}

// DrawBasicMaterial1: draws a basic material with pixel shaders of the first version. The name is invented.
void DrawBasicMaterial1(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    FD3DBasicPasses1 Passes;
    if (!((const FSurfaceConstants *)Pass->Constants)->unk_3b)
        DrawBasicPasses1(RI, Pass, Material, Passes);
    DrawFogPass(RI, Pass);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
    if (Material.State.PunchThroughLevel > 0)
        RenDev->SetRenderState(D3DSI_ZFunc, D3DCMP_LESSEQUAL);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
}
