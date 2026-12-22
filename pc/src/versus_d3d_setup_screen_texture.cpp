// versus_d3d_setup_screen_texture.cpp -- the setup that draws with a picture of the screen
//
// Class and member names are invented unless a comment says otherwise.

#include "versus_d3d_setup_passes.h"

// A matrix from its four rows, which the script's Matrix has as planes.
inline FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW)
{
    M[0][0] = InX.X; M[0][1] = InX.Y; M[0][2] = InX.Z; M[0][3] = InX.W;
    M[1][0] = InY.X; M[1][1] = InY.Y; M[1][2] = InY.Z; M[1][3] = InY.W;
    M[2][0] = InZ.X; M[2][1] = InZ.Y; M[2][2] = InZ.Z; M[2][3] = InZ.W;
    M[3][0] = InW.X; M[3][1] = InW.Y; M[3][2] = InW.Z; M[3][3] = InW.W;
}

/*
================
FD3DSetup64::Set

The texture is projected from the screen, with half a pixel added for the centers of the texels.
================
*/
void FD3DSetup64::Set(FD3DRenderInterface *RI)
{
    ReleasePasses(RI);
    RI->CurrentState->Passes[0] = GetPass(RI->MaterialStates, &RI->DefaultMaterialState);
    RI->CurrentState->NumPasses = 1;
    SwitchLightsOff(RI);

    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->ZWrite = 0;
    Pass->TwoSided = 0;
    RI->RenDev->DeferredState.SetTexture(0, RI->RenDev->unk_30e5c);
    Pass->Stages[0].Texture = 0;
    Pass->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].ColorOp = D3DTOP_SELECTARG1;
    Pass->Stages[0].ColorArg1 = D3DTA_TEXTURE;
    Pass->Stages[0].AddressU = D3DTADDRESS_CLAMP;
    Pass->Stages[0].AddressV = D3DTADDRESS_CLAMP;

    FModifierInfo ModifierInfo;
    ModifierInfo.Matrix = RI->CurrentState->CameraToScreen * FMatrix(
        FPlane(0.5f, 0, 0, 0), FPlane(0, -0.5f, 0, 0), FPlane(0, 0, 1, 0),
        FPlane(0.5f / RI->RenDev->BackBufferWidth + 0.5f,
        0.5f / RI->RenDev->BackBufferHeight + 0.5f, 0, 1));
    ModifierInfo.ModifyTextureTransforms = 1;
    ModifierInfo.TexCoordProjected = 1;
    ModifierInfo.TexCoordSource = 9;
    ModifierInfo.TexCoordCount = 2;
    RI->SetStageTransform(&Pass->Stages[0], &ModifierInfo);
    RI->CurrentState->unk_558 = 0;
    Pass->StagesUsed = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_setup_screen_texture(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(D3DMaterialStateTag) FD3DSetup64;
}
