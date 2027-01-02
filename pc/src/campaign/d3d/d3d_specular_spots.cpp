// d3d_specular_spots.cpp -- the highlights of lights with a texture that the first shader version adds to a surface
#include "../actor/lights.h"
#include "../core/app_memory.h"
#include "../lib/d3dx/math_functions.h"
#include "d3d_basic_material.h"
#include "shader_vectors.h"

// What the vertex shaders need for the highlight of a light with a texture. The names are invented.
struct FD3DSpecularSpotConstants {
    D3DXVECTOR4 Position;       // 0x0
    D3DXVECTOR4 Color;          // 0x10
    FMatrix WorldToTexture;     // 0x20
    D3DXVECTOR4 Rain;           // 0x60
    D3DXVECTOR4 Fade;           // 0x70
};

// Adds the highlight of one light with a texture. The name is invented.
static __forceinline void DrawSpecularSpot(FD3DRenderInterface *RI, UD3DRenderDevice *RenDev, FMaterialPass *Pass,
                                           FD3DSpecularPasses1 &Options, const FDynamicLight *Light, ALight *Actor,
                                           const FMatrix &ToView)
{
    RenDev->SetTexture(0, RI->GetTexture((UBitmapMaterial *)(Actor->SpotTexture ? Actor->SpotTexture
                                                             : RI->GetSharedTexture(1)))->Texture);

    FD3DSpecularSpotConstants Constants;
    D3DXVec3Transform(&Constants.Position, (D3DXVECTOR3 *)&Light->Position,
                      (D3DXMATRIX *)&ToView);
    Constants.Position.w = Options.WaterLevel * (1.f / 128.f);
    Constants.Color.w = 0.f;
    Constants.Color.x = Light->SpecularColor.X * Options.Color.X;
    Constants.Color.y = Light->SpecularColor.Y * Options.Color.Y;
    Constants.Color.z = Light->SpecularColor.Z * Options.Color.Z;
    SetPixelVector(RenDev, 1, D3DXVECTOR4(0.f, 0.f, Options.ExponentLevel * (1.f / 255.f),
                                          Options.ExponentMapFactor * (1.f / 255.f)));
    Constants.WorldToTexture = Light->WorldToTexture;
    FLOAT Water = Actor->bEnableSpecularSpotRain ? Options.WaterLevel * (1.f / 128.f) : 0.f;
    SetVector(Constants.Rain, -Water, 1.f, 0.f, 1.f);
    FLOAT FadeScale = GetRainFadeScale(Options);
    FLOAT FadeOffset = GetRainFadeOffset(Options, FadeScale);
    SetVector(Constants.Fade, Options.RainFade2 != 0.f && Water != 0.f ? 1.f : 0.f, 0.f, FadeScale, FadeOffset);
    RenDev->SetVertexShaderConstants(0x14, &Constants.Position.x, 8);
    RI->DrawSides(Pass, 0.f, 0.f);
    if (Water != 0.f && !Options.IsRaining) {
        RenDev->SetTexture(1, Options.RainNormal);
        D3DXVECTOR4 Rows[2];
        SetVector(Rows[0], ToView.M[0][0], ToView.M[0][1], ToView.M[0][2], 0.f);
        SetVector(Rows[1], ToView.M[1][0], ToView.M[1][1], ToView.M[1][2], 0.f);
        RenDev->SetVertexShaderConstants(0xe, &Rows[0].x, 2);
        SetVertexVector(RenDev, 0x1a, D3DXVECTOR4(Water, 0.f, Options.RainScale * 0.01f, 0.f));
        RI->DrawSides(Pass, 0.f, 0.f);
        RenDev->SetVertexShaderConstants(0xe, RenDev->TextureTransforms[1], 2);
    }
}

// DrawSpecularSpots: adds the highlights of the lights with a texture, either those with a shadow or the others.
// The name is invented.
void DrawSpecularSpots(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DSpecularPasses1 &Options, bool WithShadow)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    bool Drew = false;
    const FMatrix &ToView = RI->State.Transforms[1];
    for (FDynamicLightLink *Link = ((const FSurfaceConstants *)Pass->Constants)->unk_8; Link; Link = Link->Next) {
        FDynamicLight *Light = Link->Light;
        ALight *Actor = Light->Actor;
        bool HasShadow = Actor->ShadowsTurnOffDistance == 0.f || Light->unk_90 < 1.f;
        if (((Light->Flags & 0x10) && RI->unk_194 && HasShadow) != WithShadow)
            continue;
        if (!Actor->bEnableSpecular)
            continue;
        if (!Drew) {
            RenDev->SetVertexShader(GSpecularSpotVertexShaders[Pass->Kind], Pass->Kind);
            RenDev->SetPlainPixelShader(GSpecularSpotPixelShaders[Pass->Kind]);
            RenDev->SetTexture(1, Options.Normal);
            RenDev->SetTexture(2, Options.NormalizeCube);
            RenDev->SetTexture(3, Options.NormalizeCube);
            if (Options.WaterLevel) {
                D3DXVECTOR4 Rain;
                D3DXVec3TransformNormal((D3DXVECTOR3 *)&Rain, (D3DXVECTOR3 *)&RI->unk_174,
                                        (D3DXMATRIX *)&ToView);
                Rain.w = 0.f;
                RenDev->SetVertexShaderConstants(0x1e, &Rain.x, 1);
            }
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
            RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_BORDER);
            RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_BORDER);
            RenDev->SetStageState(0, D3DSI_TextureTransformFlags, D3DTTFF_PROJECTED);
            Drew = true;
        }
        DrawSpecularSpot(RI, RenDev, Pass, Options, Light, Actor, ToView);
    }
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetStageState(0, D3DSI_TextureTransformFlags, 0);
}
