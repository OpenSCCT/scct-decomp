// reflection_lights.cpp -- the lights on the dirt of a reflecting surface
#include "../materials/color_conversion.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

// VIEW: part of ALight, to be joined with actor/lights.h: its slot 166 answers a question there.
class ALightView : public AActor {
public:
    virtual UBOOL VirtualSlot166();
};

// The constants that all passes of a surface have. The name is invented.
static inline const FSurfaceConstants *GetConstants(const FMaterialPass *Pass)
{
    return (const FSurfaceConstants *)Pass->Constants;
}

// Moves the coordinates of a texture where the material says so. The name is invented.
static __forceinline void UpdateTextureTransform(UD3DRenderDevice *RenDev, INT Index,
                                                 UTexTransform *Transform)
{
    if (Transform) {
        Transform->Update(RenDev->RenderInterface.Viewport->LevelTime);
        RenDev->SetTextureTransform(Index, Transform->m_transform);
    }
}

// DrawReflectionLights: draws the dirt on a reflecting surface as the lights show it, first the
// lights without a texture and then those with one. The name is invented.
void DrawReflectionLights(FD3DRenderInterface *RI, USCX_reflection_material *Material,
                          FMaterialPass *Pass)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    const FSurfaceConstants *Constants = GetConstants(Pass);
    bool First = true;
    bool FirstOfKind = true;
    INT Kind = 0;
    FDynamicLightLink *Link = Constants->Lights;
    if (!Link) {
        Link = Constants->SpotLights;
        Kind = 1;
        if (!Link)
            return;
    }

    TShaderConstants<0, 2> Colors;
    do {
        if (Link->Light && (((ALightView *)Link->Light->Actor)->VirtualSlot166() ||
                            Link->Light->Actor->bForceLightInclusion)) {
            FDynamicLight *Light = Link->Light;
            if (First) {
                First = false;
                FBaseTexture *Lightmap = GetConstants(Pass)->unk_14;
                RenDev->SetTexture(
                    3, (Lightmap ? RI->CacheTexture(Lightmap)
                                 : RI->GetTexture(RI->GetSharedTexture(0)))->Texture);
                if (RI->UsesSecondTarget()) {
                    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
                    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ZERO);
                    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
                    RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
                    RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ONE);
                    RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ZERO);
                } else {
                    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 8);
                    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
                }
                RenDev->SetVertexShader(77, Pass->Kind);
                if (RI->UsesSecondTarget())
                    RenDev->SetPixelShaderFamily(38);
                else
                    RenDev->SetPlainPixelShader(44);
                TShaderConstants<0, 2> Values;
                SetVector(Values[0], 0.f, 0.f, 0.f, 1.f);
                SetVector(Values[1], 0.f, 0.f, 0.f, 0.f);
                RenDev->SetPixelShaderConstants(0, &Values[0].x, Values.GetCount());
                Pass->Draw(RI);
                if (RI->UsesSecondTarget()) {
                    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
                    RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
                } else {
                    RenDev->SetRenderState(D3DSI_ColorWriteEnable, 0xf);
                }
                RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
                RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);

                RenDev->SetTexture(
                    0, RI->GetTexture(Material->Base ? Material->Base
                                                     : RI->GetSharedTexture(1))->Texture);
                RenDev->SetTexture(
                    1, RI->GetTexture(!Material->Dirt ? RI->GetSharedTexture(0)
                                      : Material->CleanMask ? Material->CleanMask
                                                            : RI->GetSharedTexture(11))->Texture);
                RenDev->SetTexture(
                    2, RI->GetTexture(Material->Dirt ? Material->Dirt
                                                     : RI->GetSharedTexture(0))->Texture);
                UpdateTextureTransform(RenDev, 1, Material->CleanMaskTransform);
                RenDev->SetChosenFilters(0);
                RenDev->SetChosenFilters(1);
                RenDev->SetChosenFilters(2);
            }
            if (Link->Light->Actor->bForceLightInclusion)
                RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
            else
                RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_DESTALPHA);

            switch (Kind) {
            case 1: {
                if (FirstOfKind) {
                    FirstOfKind = false;
                    RenDev->SetVertexShader(96, Pass->Kind);
                    if (RI->UsesSecondTarget())
                        RenDev->SetPixelShaderFamily(29);
                    else
                        RenDev->SetPlainPixelShader(76);
                    FPlane Diffuse = FGetHSV(Material->DiffuseHue, Material->DiffuseSaturation,
                                             Material->DiffuseBrightness);
                    SetVector(Colors[0], Diffuse.X, Diffuse.Y, Diffuse.Z,
                              Material->Reflectivity * (1.f / 255.f));
                    RenDev->SetPixelShaderConstants(0, &Colors[0].x, 1);
                    RenDev->SetSamplerState(3, D3DSI_AddressU, D3DTADDRESS_BORDER);
                    RenDev->SetSamplerState(3, D3DSI_AddressV, D3DTADDRESS_BORDER);
                    RenDev->SetStageState(3, D3DSI_TextureTransformFlags, D3DTTFF_PROJECTED);
                }
                RenDev->SetTexture(
                    3, RI->GetTexture(Light->Actor->SpotTexture
                                          ? Light->Actor->SpotTexture
                                          : RI->GetSharedTexture(1))->Texture);
                TShaderConstants<0x14, 8> Spot;
                SetVector(Spot[0x16], Light->DiffuseColor.X, Light->DiffuseColor.Y,
                          Light->DiffuseColor.Z, 0.f);
                *(FMatrix *)&Spot[0x18] = Light->WorldToTexture;
                // guess: where the light points
                const FVector &Direction = *(const FVector *)Light->unk_30;
                SetVector(Spot[0x17], Direction.X, Direction.Y, Direction.Z, 0.f);
                RenDev->SetVertexShaderConstants(0x14, &Spot[0x14].x, Spot.GetCount());
                Pass->Draw(RI);
                break;
            }
            case 0: {
                if (FirstOfKind) {
                    FirstOfKind = false;
                    RenDev->SetTexture(3, RI->GetTexture(RI->GetSharedTexture(2))->CubeTexture);
                    RenDev->SetVertexShader(95, Pass->Kind);
                    if (RI->UsesSecondTarget())
                        RenDev->SetPixelShaderFamily(28);
                    else
                        RenDev->SetPlainPixelShader(75);
                    FPlane Diffuse = FGetHSV(Material->DiffuseHue, Material->DiffuseSaturation,
                                             Material->DiffuseBrightness);
                    SetVector(Colors[0], Diffuse.X, Diffuse.Y, Diffuse.Z,
                              Material->Reflectivity * (1.f / 255.f));
                }
                TShaderConstants<0x15, 1> Position;
                SetVector(Position[0x15], Light->Position.X, Light->Position.Y, Light->Position.Z,
                          0.f);
                FLOAT Falloff = 100.f / Light->Actor->DiffuseRadius;
                FLOAT Rate = -((Falloff * 0.5f + 2.f) * Falloff);
                SetVector(Colors[1], Light->DiffuseColor.X, Light->DiffuseColor.Y,
                          Light->DiffuseColor.Z, Rate * 0.5f);
                RenDev->SetVertexShaderConstants(0x15, &Position[0x15].x, Position.GetCount());
                RenDev->SetPixelShaderConstants(0, &Colors[0].x, Colors.GetCount());
                Pass->Draw(RI);
                break;
            }
            }
        }
        Link = Link->Next;
        if (!Link && Kind == 0) {
            FirstOfKind = true;
            Link = Constants->SpotLights;
            Kind = 1;
        }
    } while (Link);

    if (!First) {
        if (Material->CleanMaskTransform)
            RenDev->ResetTextureTransform(1);
        RenDev->ResetFilters(0);
        RenDev->ResetFilters(1);
        RenDev->ResetFilters(2);
    }
    if (!FirstOfKind) {
        RenDev->SetSamplerState(3, D3DSI_AddressU, D3DTADDRESS_CLAMP);
        RenDev->SetSamplerState(3, D3DSI_AddressV, D3DTADDRESS_CLAMP);
        RenDev->SetStageState(3, D3DSI_TextureTransformFlags, 0);
    }
}
