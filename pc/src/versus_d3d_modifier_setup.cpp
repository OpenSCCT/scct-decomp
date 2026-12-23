// versus_d3d_modifier_setup.cpp -- turns what a chain of material modifiers asks for into Direct3D
// state: the texture transform of one stage, and the blending, depth and alpha tests of the first
// pass. The member names are invented.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

extern "C" FMatrix *__stdcall D3DXMatrixInverse(FMatrix *Out, FLOAT *Determinant, const FMatrix *M);
extern "C" FMatrix *__stdcall D3DXMatrixMultiply(FMatrix *Out, const FMatrix *A, const FMatrix *B);
extern "C" FMatrix *__stdcall D3DXMatrixTranspose(FMatrix *Out, const FMatrix *M);

// Where a texture stage takes its coordinates from.
enum ETexCoordSrc {
    TCS_Stream0,
    TCS_Stream1,
    TCS_Stream2,
    TCS_Stream3,
    TCS_Stream4,
    TCS_Stream5,
    TCS_Stream6,
    TCS_Stream7,
    TCS_WorldCoords,
    TCS_CameraCoords,
    TCS_WorldEnvMapCoords,
    TCS_CameraEnvMapCoords,
    TCS_ProjectorCoords,
    TCS_NoChange
};

/*
================
FD3DRenderInterface::SetFramebufferBlending

Gives the first pass the blending and the depth and alpha tests that the modifiers ask for.
================
*/
void FD3DRenderInterface::SetFramebufferBlending(FModifierInfo *ModifierInfo)
{
    switch (ModifierInfo->FrameBufferBlending) {
    case FB_Overwrite:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_ZERO;
        CurrentState->Passes[0]->AlphaBlending = 0;
        break;
    case FB_AlphaBlend:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_SRCALPHA;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCALPHA;
        CurrentState->Passes[0]->AlphaBlending = 1;
        break;
    case FB_AlphaModulate_MightNotFogCorrectly:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCALPHA;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    case FB_Modulate:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_DESTCOLOR;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_SRCCOLOR;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(127, 127, 127, 0);
        break;
    case FB_Translucent:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCCOLOR;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    case FB_Darken:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ZERO;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCCOLOR;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    case FB_Brighten:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_SRCALPHA;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    case FB_Invisible:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_ZERO;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    case FB_ShadowBlend:
        CurrentState->Passes[0]->SrcBlend = D3DBLEND_DESTCOLOR;
        CurrentState->Passes[0]->DestBlend = D3DBLEND_ONE;
        CurrentState->Passes[0]->AlphaBlending = 1;
        CurrentState->Passes[0]->OverrideFogColor = 1;
        CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
        break;
    }
    CurrentState->Passes[0]->ZWrite = ModifierInfo->ZWrite;
    CurrentState->Passes[0]->ZTest = ModifierInfo->ZTest != 0;
    CurrentState->Passes[0]->TwoSided = ModifierInfo->TwoSided;
    CurrentState->Passes[0]->AlphaTest = ModifierInfo->AlphaTest;
    CurrentState->Passes[0]->AlphaRef = ModifierInfo->AlphaRef;
}

/*
================
FMatrix::operator==
================
*/
UBOOL FMatrix::operator==(const FMatrix &Other) const
{
    for (INT X = 0; X < 4; X++) {
        for (INT Y = 0; Y < 4; Y++) {
            if (M[X][Y] != Other.M[X][Y]) {
                return 0;
            }
        }
    }
    return 1;
}

/*
================
FD3DRenderInterface::SetStageTransform

Gives the stage the texture transform that the modifiers ask for.
================
*/
void FD3DRenderInterface::SetStageTransform(FD3DStageState *Stage, FModifierInfo *ModifierInfo)
{
    if (!ModifierInfo->ModifyTextureTransforms) {
        return;
    }

    switch (ModifierInfo->TexCoordCount) {
    case 0:
        Stage->TextureTransformFlags = D3DTTFF_COUNT2;
        break;
    case 1:
        Stage->TextureTransformFlags = D3DTTFF_COUNT3;
        break;
    case 2:
        Stage->TextureTransformFlags = D3DTTFF_COUNT4;
        break;
    }
    if (ModifierInfo->TexCoordProjected) {
        Stage->TextureTransformFlags |= D3DTTFF_PROJECTED;
    }

    switch (ModifierInfo->TexCoordSource) {
    case TCS_NoChange:
        Stage->TexCoordIndex = 0;
        Stage->UseMatrix = 0;
        break;
    case TCS_Stream0:
    case TCS_Stream1:
    case TCS_Stream2:
    case TCS_Stream3:
    case TCS_Stream4:
    case TCS_Stream5:
    case TCS_Stream6:
    case TCS_Stream7:
        Stage->TexCoordIndex = ModifierInfo->TexCoordSource;
        if (ModifierInfo->TexCoordProjected || !(ModifierInfo->Matrix == FMatrix::Identity)) {
            Stage->Matrix = ModifierInfo->Matrix;
            Stage->UseMatrix = 1;
        } else {
            Stage->UseMatrix = 0;
        }
        break;
    case TCS_WorldCoords: {
        FMatrix CameraToWorld;
        D3DXMatrixInverse(&CameraToWorld, 0, &CurrentState->WorldToCamera);
        if (!(ModifierInfo->Matrix == FMatrix::Identity)) {
            FMatrix CameraToTexture;
            D3DXMatrixMultiply(&CameraToTexture, &CameraToWorld, &ModifierInfo->Matrix);
            Stage->Matrix = CameraToTexture;
        } else {
            Stage->Matrix = CameraToWorld;
        }
        Stage->UseMatrix = 1;
        Stage->TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        break;
    }
    case TCS_CameraCoords:
        if (!(ModifierInfo->Matrix == FMatrix::Identity)) {
            Stage->Matrix = ModifierInfo->Matrix;
            Stage->UseMatrix = 1;
        } else {
            Stage->UseMatrix = 0;
        }
        Stage->TexCoordIndex = D3DTSS_TCI_CAMERASPACEPOSITION;
        break;
    case TCS_WorldEnvMapCoords: {
        FMatrix Rotation;
        if (!(ModifierInfo->Matrix == FMatrix::Identity)) {
            D3DXMatrixMultiply(&Rotation, &CurrentState->WorldToCamera, &ModifierInfo->Matrix);
            D3DXMatrixTranspose(&Rotation, &Rotation);
        } else {
            D3DXMatrixTranspose(&Rotation, &CurrentState->WorldToCamera);
        }
        Stage->Matrix = Rotation;
        Stage->UseMatrix = 1;
        Stage->TexCoordIndex = D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR;
        break;
    }
    case TCS_CameraEnvMapCoords:
        if (!(ModifierInfo->Matrix == FMatrix::Identity)) {
            Stage->Matrix = ModifierInfo->Matrix;
            Stage->UseMatrix = 1;
        } else {
            Stage->UseMatrix = 0;
        }
        Stage->TexCoordIndex = D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR;
        break;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ModifierSetup(FD3DRenderInterface *RI, FModifierInfo *Info, INT Pass, INT Stage)
{
    RI->SetStageTransform(&RI->CurrentState->Passes[Pass]->Stages[Stage], Info);
    RI->SetFramebufferBlending(Info);
}
void Driver_ModifierSetupAgain(FD3DRenderInterface *RI, FModifierInfo *Info, INT Pass, INT Stage)
{
    RI->SetFramebufferBlending(Info);
    RI->SetStageTransform(&RI->CurrentState->Passes[Pass]->Stages[Stage], Info);
}
