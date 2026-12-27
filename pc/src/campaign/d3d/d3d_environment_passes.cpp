// d3d_environment_passes.cpp -- the reflection of the surroundings on a surface
#include "../lib/d3dx/math_functions.h"
#include "../render/dynamic_light.h"
#include "d3d_basic_material.h"
#include "shader_vectors.h"

// SetEnvironmentShaders: chooses the shaders for a reflection on a surface with a normal map. The name is invented.
void SetEnvironmentShaders(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DEnvironmentPass1 &Options,
                           UBOOL WithOptions, UBOOL WithHeight, UBOOL Model3)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    if (WithOptions) {
        if (Model3) {
            INT Shader = GEnvironmentVertexShaders3[Pass->Kind];
            if (Options.More.unk_0 && Shader == 19 && Pass->unk_d)
                Shader = 15;
            RenDev->SetVertexShader3(Shader, Pass->Kind);
            RenDev->SetPlainPixelShader3(7);
        } else {
            INT Shader = GEnvironmentVertexShaders2[Pass->Kind];
            if (Options.More.unk_0 && Shader == 17 && Pass->unk_d)
                Shader = 13;
            RenDev->SetVertexShader2(Shader, Pass->Kind);
            if (RI->UsesSecondTarget())
                RenDev->SetPixelShaderFamily(16);
            else
                RenDev->SetPixelShaderFamily(15);
        }
        RenDev->SetPixelShaderOption(0, WithHeight);
        if (WithHeight) {
            RenDev->SetTexture(4, Options.unk_10);
            RenDev->SetSamplerState(4, D3DSI_AddressU, D3DTADDRESS_WRAP);
            RenDev->SetSamplerState(4, D3DSI_AddressV, D3DTADDRESS_WRAP);
            SetPixelVector(RenDev, 3, D3DXVECTOR4(Options.unk_44, Options.unk_44 * 0.5f, 0.f, 0.f));
        }
    } else {
        RenDev->SetVertexShader(GEnvironmentVertexShaders[Pass->Kind], Pass->Kind);
        RenDev->SetPlainPixelShader(22);
    }
}

// What the vertex shaders of a reflection need: 11 constants. The names are invented.
struct FD3DEnvironmentConstants {
    FPlane Color;               // 0x0
    D3DXVECTOR4 Fade;           // 0x10
    D3DXVECTOR4 Rain;           // 0x20
    D3DXVECTOR4 RainDirection;  // 0x30
    D3DXMATRIX World;           // 0x40
    D3DXVECTOR4 Rows[3];        // 0x80
};

// DrawEnvironmentPasses: draws the reflection, and that of the wet surface behind it. The name is invented.
void DrawEnvironmentPasses(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DEnvironmentPass1 &Options,
                           UBOOL WithOptions, UBOOL Model3)
{
    UD3DRenderDevice *RenDev = RI->RenDev;
    FD3DEnvironmentConstants Constants;
    Constants.Color.X = Options.Color.X;
    Constants.Color.Y = Options.Color.Y;
    Constants.Color.Z = Options.Color.Z;
    Constants.Color.W = Options.Color.W;
    SetVector(Constants.Rain, Options.WaterLevel * (-1.f / 128.f), 1.f, 0.f, 1.f);
    FLOAT FadeScale = GetRainFadeScale(Options);
    FLOAT FadeOffset = GetRainFadeOffset(Options, FadeScale);
    SetVector(Constants.Fade, Options.RainFade2 != 0.f && Options.WaterLevel != 0.f ? 1.f : 0.f, 0.f, FadeScale,
              FadeOffset);
    const FMatrix &ToView = RI->State.Transforms[1];
    if (Options.WaterLevel != 0.f) {
        D3DXVec3TransformNormal((D3DXVECTOR3 *)&Constants.RainDirection, (D3DXVECTOR3 *)&RI->unk_174,
                                (D3DXMATRIX *)&ToView);
    } else {
        Constants.RainDirection.x = 0.f;
        Constants.RainDirection.y = 0.f;
        Constants.RainDirection.z = 0.f;
    }
    Constants.RainDirection.w = 0.f;
    D3DXMatrixTranspose(&Constants.World, (D3DXMATRIX *)&RI->State.Transforms[0]);

    RenDev->SetTexture(3, Options.Environment);
    if (WithOptions) {
        FLOAT Mask = Options.unk_40 * (1.f / 255.f);
        SetPixelVector(RenDev, 1, D3DXVECTOR4(Options.unk_38 * 2.f, Options.unk_3c * 2.f, 1.f - Mask, Mask));
        SetPixelVector(RenDev, 2, D3DXVECTOR4(Options.More.unk_4, Options.More.unk_8, 0.f, 0.f));
        UBOOL Option1 = Options.More.unk_0 ? 1 : 0;
        RenDev->SetPixelShaderOption(1, Option1);
        UBOOL Option2 = Options.unk_40 < 0xff;
        RenDev->SetPixelShaderOption(2, Option2);
        UBOOL Option3 = Options.More.unk_1 ? 1 : 0;
        RenDev->SetPixelShaderOption(3, Option3);
        RenDev->SetTexture(2, Options.SpecularMask);
    }
    if (Options.Normal) {
        UBOOL WithHeight = RenDev->unk_4c5d && Options.unk_10 && Options.unk_44 > 0.f;
        SetEnvironmentShaders(RI, Pass, Options, WithOptions, WithHeight, Model3);
        RenDev->SetTexture(0, Options.Normal);
        SetVector(Constants.Rows[0], ToView.M[0][0], ToView.M[0][1], ToView.M[0][2], ToView.M[0][3]);
        SetVector(Constants.Rows[1], ToView.M[1][0], ToView.M[1][1], ToView.M[1][2], ToView.M[1][3]);
        SetVector(Constants.Rows[2], ToView.M[2][0], ToView.M[2][1], ToView.M[2][2], ToView.M[2][3]);
        RenDev->SetVertexShaderConstants(0x14, &Constants.Color.X, 11);
        RI->DrawSides(Pass, 0.f, 0.f);
        if (WithOptions && WithHeight) {
            RenDev->SetSamplerState(4, D3DSI_AddressU, D3DTADDRESS_CLAMP);
            RenDev->SetSamplerState(4, D3DSI_AddressV, D3DTADDRESS_CLAMP);
        }
    } else {
        if (WithOptions) {
            if (Model3) {
                INT Shader = GFlatEnvironmentVertexShaders3[Pass->Kind];
                if (Options.More.unk_0 && Shader == 18 && Pass->unk_d)
                    Shader = 14;
                RenDev->SetVertexShader3(Shader, Pass->Kind);
                RenDev->SetPlainPixelShader3(6);
            } else {
                INT Shader = GFlatEnvironmentVertexShaders2[Pass->Kind];
                if (Options.More.unk_0 && Shader == 16 && Pass->unk_d)
                    Shader = 12;
                RenDev->SetVertexShader2(Shader, Pass->Kind);
                if (RI->UsesSecondTarget())
                    RenDev->SetPixelShaderFamily(14);
                else
                    RenDev->SetPixelShaderFamily(13);
            }
        } else {
            RenDev->SetVertexShader(GFlatEnvironmentVertexShaders[Pass->Kind], Pass->Kind);
            RenDev->SetPlainPixelShader(21);
        }
        D3DXMATRIX ToLocal;
        D3DXMatrixInverse(&ToLocal, 0, (D3DXMATRIX *)&RI->State.Transforms[0]);
        SetVector(Constants.Rows[0], ToLocal.m[0][0], ToLocal.m[0][1], ToLocal.m[0][2], 0.f);
        SetVector(Constants.Rows[1], ToLocal.m[1][0], ToLocal.m[1][1], ToLocal.m[1][2], 0.f);
        SetVector(Constants.Rows[2], ToLocal.m[2][0], ToLocal.m[2][1], ToLocal.m[2][2], 0.f);
        RenDev->SetVertexShaderConstants(0x14, &Constants.Color.X, 11);
        RI->DrawSides(Pass, 0.f, 0.f);
        if (Options.WaterLevel != 0.f && !Options.IsRaining) {
            SetEnvironmentShaders(RI, Pass, Options, WithOptions, 0, Model3);
            SetVector(Constants.Rows[0], ToView.M[0][0], ToView.M[0][1], ToView.M[0][2], ToView.M[0][3]);
            SetVector(Constants.Rows[1], ToView.M[1][0], ToView.M[1][1], ToView.M[1][2], ToView.M[1][3]);
            SetVector(Constants.Rows[2], ToView.M[2][0], ToView.M[2][1], ToView.M[2][2], ToView.M[2][3]);
            RenDev->SetVertexShaderConstants(0x14, &Constants.Color.X, 11);
        }
    }
    if (Options.WaterLevel != 0.f && !Options.IsRaining && Options.RainNormal) {
        RenDev->SetTexture(0, Options.RainNormal);
        FLOAT Rows[2][4] = { { ToView.M[0][0], ToView.M[0][1], ToView.M[0][2], 0.f },
                             { ToView.M[1][0], ToView.M[1][1], ToView.M[1][2], 0.f } };
        RenDev->SetVertexShaderConstants(0xe, Rows[0], 2);
        SetVertexVector(RenDev, 0x16, D3DXVECTOR4(Options.WaterLevel * (1.f / 128.f), 0.f, Options.RainScale * 0.01f, 0.f));
        RI->DrawSides(Pass, 0.f, 0.f);
        RenDev->SetVertexShaderConstants(0xe, RenDev->TextureTransforms[1], 2);
    }
}
