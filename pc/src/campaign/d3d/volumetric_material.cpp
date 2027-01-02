// volumetric_material.cpp -- how the Direct3D interface draws the fog in the cone of a light
#include "../materials/color_conversion.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "matrix_transpose.h"
#include "shader_vectors.h"

// VIEW: part of FMatrix, to be joined with math/core_math.h. The name of the view is invented.
struct FMatrixValues : public FMatrix {
    // FMatrixValues::FMatrixValues: takes the sixteen numbers by value. Retail keeps it as a function
    // of its own (0x1bd140). The name is invented.
    FMatrixValues(FLOAT M00, FLOAT M01, FLOAT M02, FLOAT M03,
                  FLOAT M10, FLOAT M11, FLOAT M12, FLOAT M13,
                  FLOAT M20, FLOAT M21, FLOAT M22, FLOAT M23,
                  FLOAT M30, FLOAT M31, FLOAT M32, FLOAT M33);
};

// FD3DRenderInterface::SetMaterial: draws one layer of the fog that the light with the shadow map
// throws light into (slot 25 of the table 0x11110d98).
void FD3DRenderInterface::SetMaterial(USCX_volumetric_material *Material, FMaterialPass *Pass)
{
    FDynamicLight *Light = ShadowLight;
    if (!Light)
        return;
    UD3DRenderDevice *RenDev = this->RenDev;
    ALight *Actor = Light->Actor;
    RenDev->SetTexture(1, RenDev->ShadowMapColorTexture);
    RenDev->SetSamplerState(1, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(1, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_BORDER);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_BORDER);
    RenDev->SetTexture(2, GetTexture(Actor->SpotTexture ? Actor->SpotTexture
                                                        : GetSharedTexture(1))->Texture);
    RenDev->SetTexture(3, GetTexture(GetSharedTexture(5))->Texture);
    RenDev->SetSamplerState(3, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(3, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetVertexShader(84, Pass->Kind);
    if (UsesSecondTarget())
        RenDev->SetPixelShaderFamily(47);
    else
        RenDev->SetPlainPixelShader(67);

    TShaderConstants<0x14, 7> Constants;
    (FPlane &)Constants[0x1a] = FGetHSV(Material->FogHue, Material->FogSaturation,
                                        Material->FogBrightness);
    const FMatrix &World = State.Transforms[0];
    {
        // From the surface to the texture of the light
        FMatrixValues Transform(World.M[0][0], World.M[0][1], World.M[0][2], World.M[0][3],
                                World.M[1][0], World.M[1][1], World.M[1][2], World.M[1][3],
                                World.M[2][0], World.M[2][1], World.M[2][2], World.M[2][3],
                                World.M[3][0], World.M[3][1], World.M[3][2], World.M[3][3]);
        FMatrixView &Out = (FMatrixView &)Constants[0x14];
        Out = (FMatrixView &)(Transform * unk_98);
        Out = (FMatrixView &)Out.Transpose();
    }
    D3DXVECTOR3 Direction(Light->WorldToLight.M[0][0], Light->WorldToLight.M[1][0],
                          Light->WorldToLight.M[2][0]);
    D3DXVec3TransformNormal((D3DXVECTOR3 *)&Constants[0x18], &Direction,
                            (D3DXMATRIX *)&State.Transforms[1]);
    {
        // The depth in the view of the light
        FMatrixValues Transform(World.M[0][0], World.M[0][1], World.M[0][2], World.M[0][3],
                                World.M[1][0], World.M[1][1], World.M[1][2], World.M[1][3],
                                World.M[2][0], World.M[2][1], World.M[2][2], World.M[2][3],
                                World.M[3][0], World.M[3][1], World.M[3][2], World.M[3][3]);
        Transform *= unk_58;
        (FMatrix &)Transform = ((FMatrixView &)Transform).Transpose();
        SetVector(Constants[0x19], Transform.M[2][0], Transform.M[2][1], Transform.M[2][2],
                  Transform.M[2][3]);
    }
    RenDev->SetVertexShaderConstants(0x14, Constants.Values[0], Constants.GetCount());

    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 0);
    RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
    RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
    Pass->Draw(this);
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_ZWriteEnable, 1);
    RenDev->ResetFilters(1);
    RenDev->ResetFilters(3);
}
