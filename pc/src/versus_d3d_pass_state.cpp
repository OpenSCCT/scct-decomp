// versus_d3d_pass_state.cpp -- hands one rendering pass of a material to the device's wanted state
//
// The function's name is invented. versus_d3d_interface_draw.cpp has the recorded unit; this copy
// is only link context for versus_d3d_motion_tracking.cpp.

#include "versus_d3d_motion_tracking.h"

enum D3DCMPFUNC {
    D3DCMP_EQUAL = 3,
    D3DCMP_LESSEQUAL = 4,
    D3DCMP_GREATEREQUAL = 7,
    D3DCMP_ALWAYS = 8
};
#define D3DTOP_DISABLE 1
#define D3DTOP_SELECTARG2 3

extern "C" FMatrix *__stdcall D3DXMatrixTranspose(FMatrix *Out, const FMatrix *Matrix);

// The device's comparison for a pass's depth test.
inline DWORD GetDepthFunction(INT ZTest)
{
    switch (ZTest) {
    case 1:
        return D3DCMP_LESSEQUAL;
    case 2:
        return D3DCMP_EQUAL;
    case 3:
        return D3DCMP_GREATEREQUAL;
    default:
        return D3DCMP_ALWAYS;
    }
}

/*
================
FD3DRenderInterface::SetMaterialState

Copies the pass to the wanted state of the device, unless it is there already.
================
*/
void FD3DRenderInterface::SetMaterialState(FD3DMaterialState *Pass, DWORD CullMode)
{
    if (CurrentState->CommittedPass == Pass) {
        return;
    }

    RenDev->DeferredState.AlphaBlendEnable = Pass->AlphaBlending != 0;
    RenDev->DeferredState.AlphaRef = Pass->AlphaRef;
    RenDev->DeferredState.AlphaTestEnable = Pass->AlphaTest != 0;

    switch (Pass->FillMode) {
    case 0:
    case 2:
        RenDev->DeferredState.FillMode = Pass->FillMode ? 3 : 2;
        RenDev->DeferredState.Stages[0].ColorOp = D3DTOP_MODULATE;
        break;
    case 1:
        RenDev->DeferredState.Stages[0].ColorOp = D3DTOP_SELECTARG2;
        RenDev->DeferredState.FillMode = 3;
        break;
    }

    RenDev->DeferredState.ZFunc = GetDepthFunction(Pass->ZTest);
    RenDev->DeferredState.ZWriteEnable = Pass->ZWrite != 0;
    RenDev->DeferredState.CullMode = Pass->TwoSided ? 1 : CullMode;
    RenDev->DeferredState.SrcBlend = Pass->SrcBlend;
    RenDev->DeferredState.DestBlend = Pass->DestBlend;
    RenDev->DeferredState.TextureFactor = Pass->TextureFactor;

    UBOOL bFixedFunction = !Setup->UsesVertexShader();
    DWORD i;
    for (i = 0; (INT)i < Pass->StagesUsed; i++) {
        if (Pass->Stages[i].Texture) {
            if (Pass->Stages[i].Texture->CubeTexture) {
                RenDev->DeferredState.Textures[i] = Pass->Stages[i].Texture->CubeTexture;
            } else {
                RenDev->DeferredState.Textures[i] = Pass->Stages[i].Texture->Texture;
            }
        } else {
            RenDev->DeferredState.Textures[i] = 0;
        }
        RenDev->DeferredState.Stages[i].AddressU = Pass->Stages[i].AddressU;
        RenDev->DeferredState.Stages[i].AddressV = Pass->Stages[i].AddressV;
        RenDev->DeferredState.Stages[i].AddressW = Pass->Stages[i].AddressW;
        if (Pass->Stages[i].MipBias < -100.f) {
            Pass->Stages[i].MipBias = RenDev->DefaultTexMipBias;
        }
        RenDev->DeferredState.Stages[i].MipBias = Pass->Stages[i].MipBias;
        RenDev->DeferredState.Stages[i].ColorOp = Pass->Stages[i].ColorOp;
        RenDev->DeferredState.Stages[i].AlphaOp = Pass->Stages[i].AlphaOp;
        RenDev->DeferredState.Stages[i].ColorArg0 = Pass->Stages[i].ColorArg0;
        RenDev->DeferredState.Stages[i].ColorArg1 = Pass->Stages[i].ColorArg1;
        RenDev->DeferredState.Stages[i].ColorArg2 = Pass->Stages[i].ColorArg2;
        RenDev->DeferredState.Stages[i].AlphaArg1 = Pass->Stages[i].AlphaArg1;
        RenDev->DeferredState.Stages[i].AlphaArg2 = Pass->Stages[i].AlphaArg2;
        if (bFixedFunction) {
            RenDev->DeferredState.Stages[i].TexCoordIndex = Pass->Stages[i].TexCoordIndex;
            if (Pass->Stages[i].UseMatrix) {
                RenDev->DeferredState.Stages[i].TextureTransformFlags =
                    Pass->Stages[i].TextureTransformFlags;
                RenDev->DeferredState.SetMatrix(i, &Pass->Stages[i].Matrix);
            } else {
                RenDev->DeferredState.Stages[i].TextureTransformFlags = 0;
            }
        } else {
            RenDev->DeferredState.Stages[i].TexCoordIndex = i;
            RenDev->DeferredState.Stages[i].TextureTransformFlags =
                Pass->Stages[i].TextureTransformFlags;
            if (Pass->Stages[i].UseMatrix) {
                FMatrix Transposed;
                D3DXMatrixTranspose(&Transposed, &Pass->Stages[i].Matrix);
                RenDev->Direct3DDevice8->SetVertexShaderConstant(12 + i * 4, &Transposed, 4);
            }
        }
    }

    INT NumStages = Pass->StagesUsed;
    if (NumStages < 8) {
        Pass->Stages[NumStages].ColorOp = D3DTOP_DISABLE;
        Pass->Stages[NumStages].AlphaOp = D3DTOP_DISABLE;
        Pass->Stages[NumStages].Texture = 0;
        RenDev->DeferredState.Stages[NumStages].ColorOp = D3DTOP_DISABLE;
        RenDev->DeferredState.Stages[NumStages].AlphaOp = D3DTOP_DISABLE;
        RenDev->DeferredState.Textures[NumStages] = 0;
        for (i = Pass->StagesUsed + 1; (INT)i < RenDev->MaxTextureBlendStages; i++) {
            Pass->Stages[i].Texture = 0;
            RenDev->DeferredState.Textures[i] = 0;
        }
    }

    RenDev->DeferredState.PixelShader = Pass->PixelShader;
    if (Pass->NumPixelShaderConstants) {
        RenDev->DeferredState.SetPixelShaderConstants(Pass->PixelShaderConstants);
    }

    CurrentState->CommittedPass = Pass;
}

// Scaffolding for the link, not part of the unit.
void Driver_SetMaterialState(FD3DRenderInterface *RI, FD3DMaterialState *Pass, DWORD CullMode)
{
    RI->SetMaterialState(Pass, CullMode);
    RI->SetMaterialState(RI->CurrentState->Passes[0], RI->CurrentState->CullMode);
}
