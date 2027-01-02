// d3d_light_passes.cpp -- the light without direction and up to four lights in one pass
#include "../actor/lights.h"
#include "../core/app_memory.h"
#include "../lib/d3dx/math_functions.h"
#include "d3d_basic_material.h"
#include "shader_vectors.h"

// What the vertex shader of DrawLightPasses needs: 12 constants. The names are invented.
struct FD3DLightPassConstants {
    FLOAT Positions[4][4];                  // 0x0: the fourth number is the falloff
    FLOAT Colors[4][4];                     // 0x40
    D3DXVECTOR4 Ambient;                    // 0x80: the fourth number is the fog
    D3DXVECTOR4 Diffuse;                    // 0x90
    D3DXVECTOR4 FogPlane;                   // 0xa0: the depth of a point, scaled to the fog
    D3DXVECTOR4 unk_b0;                     // 0xb0
};

// Sets the color of a light. The bytes show this order of the stores. The name is invented.
static inline void SetLightColor(D3DXVECTOR4 &Color, FLOAT Red, FLOAT Green, FLOAT Blue, FLOAT Rate)
{
    Color.x = Red;
    Color.w = Rate;
    Color.y = Green;
    Color.z = Blue;
}

// DrawLightPasses: draws the light without direction and up to four lights in one pass. The name is
// invented.
void DrawLightPasses(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DLightPasses &Options)
{
    if (!Pass->Kind)
        return;
    UD3DRenderDevice *RenDev = RI->RenDev;
    INT Mode = Options.unk_30 ? 2 : 0;
    // FAKEMATCH: most likely a plain zero. Retail calculates the address of the first color from
    // the index, so its compiler did not know the number that the loop starts with.
    FLOAT Zero = 0.f;
    UINT Index = *(UINT *)&Zero;
    FDynamicLightLink *Link = 0;
    if (Options.unk_24)
        Link = ((const FSurfaceConstants *)Pass->Constants)->Lights;

    FD3DLightPassConstants Constants;
    appMemset(&Constants, 0, sizeof(Constants));
    for (; Link && Index < 4; Link = Link->Next) {
        FLOAT Falloff = 100.f / Link->Light->Actor->DiffuseRadius;
        D3DXVec3Transform((D3DXVECTOR4 *)Constants.Positions[Index],
                          (D3DXVECTOR3 *)&Link->Light->Position,
                          (D3DXMATRIX *)&RI->State.Transforms[1]);
        Constants.Positions[Index][3] = -((2.f - Falloff * 0.5f) * Falloff);
        SetLightColor(*(D3DXVECTOR4 *)Constants.Colors[Index], Link->Light->DiffuseColor.X,
                      Link->Light->DiffuseColor.Y, Link->Light->DiffuseColor.Z, 0.f);
        Index++;
        Mode = 2;
    }
    if (Pass->unk_c)
        Mode = Mode == 2 ? 3 : 1;
    else if (!Mode)
        return;
    INT Shader = Options.unk_31 ? GFoggedLightVertexShaders[Mode] : GLightVertexShaders[Mode];

    FLOAT Scale = 0.f;
    FLOAT Offset = 1.f;
    if (RI->State.FogEnd - RI->State.FogStart > 0.f) {
        Scale = 1.f / (RI->State.FogEnd - RI->State.FogStart);
        Offset = -(Scale * RI->State.FogStart);
    }
    const FMatrix &World = RI->State.Transforms[0];
    const FMatrix &View = RI->State.Transforms[2];
    Constants.FogPlane.x = (World.M[0][0] * View.M[0][2] + World.M[0][1] * View.M[1][2] +
                            World.M[0][2] * View.M[2][2] + World.M[0][3] * View.M[3][2]) * Scale;
    Constants.FogPlane.y = (World.M[1][0] * View.M[0][2] + World.M[1][1] * View.M[1][2] +
                            World.M[1][2] * View.M[2][2] + World.M[1][3] * View.M[3][2]) * Scale;
    Constants.FogPlane.z = (World.M[2][0] * View.M[0][2] + World.M[2][1] * View.M[1][2] +
                            World.M[2][2] * View.M[2][2] + World.M[2][3] * View.M[3][2]) * Scale;
    Constants.FogPlane.w = (World.M[3][0] * View.M[0][2] + World.M[3][1] * View.M[1][2] +
                            World.M[3][2] * View.M[2][2] + World.M[3][3] * View.M[3][2]) * Scale +
                           Offset;
    FLOAT FogAlpha = RI->State.FogEnabled ? RI->State.unk_16c * (1.f / 255.f) : 0.f;

    RenDev->SetVertexShader(Shader, Pass->Kind);
    if (RI->UsesSecondTarget()) {
        switch (Options.unk_0) {
        case 0x4d:
            RenDev->SetPixelShaderFamily(18);
            break;
        case 0x32:
            RenDev->SetPixelShaderFamily(41);
            break;
        default:
            RenDev->SetPlainPixelShader(Options.unk_0);
            break;
        }
    } else {
        RenDev->SetPlainPixelShader(Options.unk_0);
    }

    SetVector(Constants.Ambient, Options.unk_14.x * Options.Diffuse.x,
              Options.unk_14.y * Options.Diffuse.y, Options.unk_14.z * Options.Diffuse.z, FogAlpha);
    Constants.Diffuse = Options.Diffuse;
    if (Options.unk_31) {
        SetPixelVector(RenDev, 7,
                       D3DXVECTOR4(RI->State.FogColor.R * (1.f / 255.f),
                                   RI->State.FogColor.G * (1.f / 255.f),
                                   RI->State.FogColor.B * (1.f / 255.f), FogAlpha));
        RenDev->SetTexture(3, RI->GetTexture(RI->GetSharedTexture(8))->Texture);
    }
    RenDev->SetVertexShaderConstants(0x14, Constants.Positions[0], 12);
    RI->DrawSides(Pass, Options.BackLight, Options.BackLightScale);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    Options.Drawn = true;
}
