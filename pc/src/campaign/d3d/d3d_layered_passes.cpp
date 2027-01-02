// d3d_layered_passes.cpp -- the basic material drawn in several passes, light first and texture over it
#include "../actor/controllers.h"
#include "../actor/lights.h"
#include "../core/app_memory.h"
#include "../lib/d3dx/math_functions.h"
#include "d3d_basic_material.h"
#include "shader_vectors.h"

// The constants that all passes of a surface have. The name is invented.
static inline const FSurfaceConstants *GetConstants(const FMaterialPass *Pass)
{
    return (const FSurfaceConstants *)Pass->Constants;
}

// DrawLitPass with the last color as four numbers.
static __forceinline void DrawLitPass(FD3DRenderInterface *RI, FMaterialPass *Pass, UINT Count, FD3DBasicMaterial &Material,
                                      FD3DBasicPasses1 &Passes, FLOAT Red, FLOAT Green, FLOAT Blue, FLOAT Alpha,
                                      bool AddDiffuse)
{
    FLOAT Color[4] = { Red, Green, Blue, Alpha };
    DrawLitPass(RI, Pass, Count, Material, Passes, *(D3DXVECTOR4 *)Color, AddDiffuse);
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

