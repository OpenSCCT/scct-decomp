// d3d_specular_passes.cpp -- the highlights of lights that the first shader version adds to a surface
#include "../actor/lights.h"
#include "../core/app_memory.h"
#include "../lib/d3dx/math_functions.h"
#include "d3d_basic_material.h"
#include "shader_vectors.h"

// Hands three constants of four numbers to the vertex shader. The name is invented.
static __forceinline void SetVertexVectors(UD3DRenderDevice *RenDev, UINT Register,
                                           FLOAT X0, FLOAT Y0, FLOAT Z0, FLOAT W0,
                                           FLOAT X1, FLOAT Y1, FLOAT Z1, FLOAT W1,
                                           FLOAT X2, FLOAT Y2, FLOAT Z2, FLOAT W2)
{
    D3DXVECTOR4 Vectors[3];
    SetVector(Vectors[0], X0, Y0, Z0, W0);
    SetVector(Vectors[1], X1, Y1, Z1, W1);
    SetVector(Vectors[2], X2, Y2, Z2, W2);
    RenDev->SetVertexShaderConstants(Register, &Vectors[0].x, 3);
}

// 1 where rain falls on the surface. The name is invented.
static __forceinline FLOAT GetFadeSwitch(const FD3DSpecularPasses1 &Options)
{
    return Options.RainFade2 != 0.f && Options.WaterLevel ? 1.f : 0.f;
}

// What the vertex shader needs for the highlights of four lights at once. The names are invented.
struct FD3DSpecularLightConstants {
    FLOAT Positions[4][4];      // 0x0
    FLOAT Colors[4][4];         // 0x40
    FLOAT RainRows[2][4];       // 0x80
    FLOAT RainDirection[4];     // 0xa0
    FLOAT unk_b0[4];            // 0xb0
    FLOAT Fade[4];              // 0xc0
};

// DrawSpecularLights: adds the highlights of the lights without a texture. The name is invented.
void DrawSpecularLights(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DSpecularPasses1 &Options)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    FDynamicLightLink *Link = ((const FSurfaceConstants *)Pass->Constants)->unk_10;
    if (!Link)
        return;
    bool Drew = false;
    if (Pass->Kind == 2) {
        RenDev->SetVertexShader(16, 2);
        RenDev->SetPlainPixelShader(18);
        RenDev->SetTexture(0, Options.RainNormal);
        RenDev->SetTexture(1, Options.Normal);
        RenDev->SetTexture(2, Options.NormalizeCube);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);

        FD3DSpecularLightConstants Constants;
        appMemset(&Constants, 0, sizeof(Constants));
        D3DXVECTOR4 Rain;
        const FMatrix &ToView = RI->State.Transforms[1];
        D3DXVec3TransformNormal((D3DXVECTOR3 *)&Rain, (D3DXVECTOR3 *)&RI->unk_174, (D3DXMATRIX *)&ToView);
        FLOAT Scale = Options.RainScale * 0.01f;
        Constants.RainDirection[0] = Rain.x;
        Constants.RainDirection[1] = Rain.y;
        Constants.RainDirection[2] = Rain.z;
        Constants.RainRows[0][0] = Scale * ToView.M[0][0];
        Constants.RainRows[0][1] = Scale * ToView.M[0][1];
        Constants.RainRows[0][2] = Scale * ToView.M[0][2];
        Constants.RainRows[0][3] = 0.f;
        Constants.RainRows[1][0] = Scale * ToView.M[1][0];
        Constants.RainRows[1][1] = Scale * ToView.M[1][1];
        Constants.RainRows[1][2] = Scale * ToView.M[1][2];
        Constants.RainRows[1][3] = 0.f;
        Constants.RainDirection[3] = Options.WaterLevel * (1.f / 128.f);
        SetPixelVector(RenDev, 1, D3DXVECTOR4(0.f, 0.f, Options.ExponentLevel * (1.f / 255.f),
                                              Options.ExponentMapFactor * (1.f / 255.f)));
        FLOAT FadeScale = GetRainFadeScale(Options);
        FLOAT FadeOffset = GetRainFadeOffset(Options, FadeScale);
        SetVector(*(D3DXVECTOR4 *)Constants.Fade, GetFadeSwitch(Options), 0.f, FadeScale, FadeOffset);
        for (UINT Index = 0; Link && Index < 4; Index++) {
            FDynamicLight *Light = Link->Light;
            ALight *Actor = Light->Actor;
            D3DXVec3Transform((D3DXVECTOR4 *)Constants.Positions[Index], (D3DXVECTOR3 *)&Light->Position,
                              (D3DXMATRIX *)&RI->State.Transforms[1]);
            Constants.Positions[Index][3] = Light->unk_8c;
            FLOAT Radius = Actor->DiffuseRadius * 0.01f;
            SetColor(*(D3DXVECTOR4 *)Constants.Colors[Index], Light->SpecularColor.X * Options.Color.X,
                     Light->SpecularColor.Y * Options.Color.Y, Light->SpecularColor.Z * Options.Color.Z);
            Constants.Colors[Index][3] = -(2.f / Radius - 0.5f / (Radius * Radius));
            Link = Link->Next;
        }
        RenDev->SetVertexShaderConstants(0x14, Constants.Positions[0], 13);
        RI->DrawSides(Pass, 0.f, 0.f);
        return;
    }
    for (; Link; Link = Link->Next) {
        FDynamicLight *Light = Link->Light;
        ALight *Actor = Light->Actor;
        if (!Actor->bEnableSpecular)
            continue;
        if (!Drew) {
            RenDev->SetVertexShader(GSpecularLightVertexShaders[Pass->Kind], Pass->Kind);
            RenDev->SetPlainPixelShader(GSpecularLightPixelShaders[Pass->Kind]);
            if (Options.WaterLevel) {
                D3DXVECTOR4 Rain;
                const FMatrix &ToView = RI->State.Transforms[1];
                D3DXVec3TransformNormal((D3DXVECTOR3 *)&Rain, (D3DXVECTOR3 *)&RI->unk_174, (D3DXMATRIX *)&ToView);
                FLOAT Scale = Options.RainScale * 0.01f;
                SetVertexVectors(RenDev, 0x1c, Scale * ToView.M[0][0], Scale * ToView.M[0][1], Scale * ToView.M[0][2],
                                 0.f, Scale * ToView.M[1][0], Scale * ToView.M[1][1], Scale * ToView.M[1][2], 0.f,
                                 Rain.x, Rain.y, Rain.z, 0.f);
                FLOAT FadeScale = GetRainFadeScale(Options);
                FLOAT FadeOffset = GetRainFadeOffset(Options, FadeScale);
                SetVertexVector(RenDev, 0x1b, D3DXVECTOR4(GetFadeSwitch(Options), 0.f, FadeScale, FadeOffset));
                RenDev->SetTexture(0, Options.RainNormal);
            }
            RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
            RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
            RenDev->SetTexture(1, Options.Normal);
            RenDev->SetTexture(2, Options.NormalizeCube);
            RenDev->SetTexture(3, Options.NormalizeCube);
            Drew = true;
        }
        FLOAT Vectors[2][4];
        D3DXVec3Transform((D3DXVECTOR4 *)Vectors[0], (D3DXVECTOR3 *)&Light->Position,
                          (D3DXMATRIX *)&RI->State.Transforms[1]);
        Vectors[0][3] = Options.WaterLevel * (1.f / 128.f);
        FLOAT Falloff = 100.f / Actor->SpecularRadius;
        FLOAT Rate = -((2.f - Falloff * 0.5f) * Falloff);
        Vectors[1][0] = Light->SpecularColor.X * Options.Color.X;
        Vectors[1][1] = Light->SpecularColor.Y * Options.Color.Y;
        Vectors[1][2] = Light->SpecularColor.Z * Options.Color.Z;
        Vectors[1][3] = Rate;
        RenDev->SetVertexShaderConstants(0x14, Vectors[0], 2);
        FLOAT Exponents[2][4] = { { 0.f, 0.f, 0.f, Rate * 0.5f },
                                  { 0.f, 0.f, Options.ExponentLevel * (1.f / 255.f),
                                    Options.ExponentMapFactor * (1.f / 255.f) } };
        RenDev->SetPixelShaderConstants(0, Exponents[0], 2);
        RI->DrawSides(Pass, 0.f, 0.f);
    }
}
