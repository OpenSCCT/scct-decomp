// versus_d3d_mask_setup.cpp -- the setups that write only depth, or depth and a spotlight's texture
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_setup_classes.h"

/*
================
FD3DSetup3c::Set

One pass that writes no color.
================
*/
void FD3DSetup3c::Set(FD3DRenderInterface *RI)
{
    // Give up the passes of the current state. A state that nobody holds is free for reuse.
    for (INT i = 0; i < RI->CurrentState->NumPasses; i++) {
        RI->CurrentState->Passes[i]->RefCount--;
        FD3DMaterialState *Pass = RI->CurrentState->Passes[i];
        if (!Pass->RefCount) {
            RI->MaterialStates.AddItem(Pass);
        }
        RI->CurrentState->Passes[i] = 0;
    }
    RI->CurrentState->NumPasses = 1;
    RI->CurrentState->Passes[0] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
    RI->CurrentState->Passes[0]->ZWrite = 1;
    if (RI->unk_24) {
        RI->CurrentState->Passes[0]->ZTest = 3;
    } else {
        RI->CurrentState->Passes[0]->ZTest = 1;
    }
    RI->CurrentState->Passes[0]->AlphaBlending = 0;
    RI->CurrentState->Passes[0]->AlphaTest = 0;
    RI->CurrentState->Passes[0]->AlphaRef = 0x7f;
    RI->CurrentState->Passes[0]->Stages[0].ColorOp = D3DTOP_SELECTARG1;
    RI->CurrentState->Passes[0]->Stages[0].ColorArg1 = D3DTA_DIFFUSE;
    RI->CurrentState->Passes[0]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
    RI->CurrentState->Passes[0]->Stages[0].AlphaArg1 = D3DTA_TEXTURE;
    RI->CurrentState->Passes[0]->Stages[0].Texture = 0;
    RI->CurrentState->Passes[0]->PixelShader = 0;
    RI->CurrentState->Passes[0]->StagesUsed = 1;
    RI->CurrentState->NumPasses = 1;
    RI->EnableColorWrite(0, 0, 0, 0);
}

/*
================
FD3DSetup3c::Restore
================
*/
void FD3DSetup3c::Restore(FD3DRenderInterface *RI)
{
    RI->EnableColorWrite(1, 1, 1, 1);
}

/*
================
FD3DSetup3c::SetMaterial

Only the transparent parts of the material count.
================
*/
void FD3DSetup3c::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->Stages[0].TexCoordIndex = 0;
    RI->CurrentState->Passes[0]->Stages[0].TextureTransformFlags = 2;
    RI->CurrentState->Passes[0]->Stages[0].UseMatrix = 0;
    if (Material) {
        SetOpacityStage(RI, Material, Pass);
    } else {
        RI->CurrentState->Passes[0]->AlphaTest = 0;
        RI->CurrentState->Passes[0]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
        RI->CurrentState->Passes[0]->Stages[0].Texture = 0;
    }
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

/*
================
FD3DSetup40::Set
================
*/
void FD3DSetup40::Set(FD3DRenderInterface *RI)
{
    FD3DSetup3c::Set(RI);
    RI->EnableColorWrite(0, 1, 1, 1);
}

/*
================
FD3DSetup40::SetSpotlightStage

A gradient texture that follows the distance along the view, over the range that the source of the
effect gives.
================
*/
void FD3DSetup40::SetSpotlightStage(FD3DRenderInterface *RI, INT Index)
{
    FD3DStageState *Stage = &RI->CurrentState->Passes[0]->Stages[Index];
    Stage->AlphaOp = D3DTOP_SELECTARG2;
    Stage->AlphaArg2 = D3DTA_CURRENT;
    Stage->Texture = 0;
    Stage->ColorOp = D3DTOP_SELECTARG1;
    Stage->ColorArg1 = D3DTA_TEXTURE;
    RI->RenDev->DeferredState.SetTexture(Index, RI->RenDev->unk_30e40);
    Stage->TextureTransformFlags = 0x103;
    Stage->TexCoordIndex = 0x20000;
    Stage->UseMatrix = 1;
    Stage->AddressU = D3DTADDRESS_CLAMP;
    Stage->AddressV = D3DTADDRESS_CLAMP;
    FMatrix &Matrix = Stage->Matrix;
    if (!(RI->unk_18->unk_34 & 0xc)) {
        Stage->TextureTransformFlags = 2;
        Matrix = FMatrix(0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0.5f, 0, 0);
        Matrix.M[2][0] = RI->unk_18->unk_278;
        Matrix.M[3][0] = RI->unk_18->unk_27c;
        if (RI->unk_18->unk_0->unk_2e8 & 0x40) {
            Matrix.M[3][0] += 5.f / 2048.f;
        } else {
            Matrix.M[3][0] +=
                Clamp(35.f - RI->unk_18->unk_0->unk_14c * 0.02f, 5.f, 15.f) * (1.f / 2048.f);
        }
    } else {
        const FMatrix &Source = RI->unk_18->unk_160;
        Stage->TextureTransformFlags = 2;
        Matrix.M[0][0] = Source.M[0][2];
        Matrix.M[1][0] = Source.M[1][2];
        Matrix.M[2][0] = Source.M[2][2];
        Matrix.M[3][0] = Source.M[3][2];
        Matrix.M[0][1] = 0;
        Matrix.M[1][1] = 0;
        Matrix.M[2][1] = 0;
        Matrix.M[3][1] = 0.5f;
        Matrix.M[0][2] = 0;
        Matrix.M[1][2] = 0;
        Matrix.M[2][2] = 1;
        Matrix.M[3][2] = 0;
        Matrix.M[0][3] = 0;
        Matrix.M[1][3] = 0;
        Matrix.M[2][3] = 1;
        Matrix.M[3][3] = 0;
    }
    RI->RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER, 1);
    RI->RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER, 1);
}

/*
================
FD3DSetup40::Restore
================
*/
void FD3DSetup40::Restore(FD3DRenderInterface *RI)
{
    RI->EnableColorWrite(1, 1, 1, 1);
    RI->RenDev->DeferredState.SetTexture(0, 0);
    RI->RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MINFILTER,
        RI->RenDev->LevelOfAnisotropy > 1 ? 3 : 2);
    RI->RenDev->Direct3DDevice8->SetTextureStageState(0, D3DTSS_MAGFILTER,
        RI->RenDev->LevelOfAnisotropy > 1 ? 3 : 2);
}

/*
================
FD3DSetup40::SetMaterial
================
*/
void FD3DSetup40::SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses)
{
    FD3DMaterialState *Pass = RI->CurrentState->Passes[0];
    Pass->StagesUsed = 0;
    Pass->AlphaTest = 0;
    RI->RenDev->DeferredState.SetTexture(0, 0);
    RI->RenDev->DeferredState.SetTexture(1, 0);
    RI->CurrentState->Passes[0]->Stages[0].TexCoordIndex = 0;
    RI->CurrentState->Passes[0]->Stages[0].TextureTransformFlags = 2;
    RI->CurrentState->Passes[0]->Stages[0].UseMatrix = 0;
    if (Material) {
        SetOpacityStage(RI, Material, Pass);
        if (Pass->AlphaTest) {
            Pass->StagesUsed++;
        }
        SetSpotlightStage(RI, Pass->StagesUsed++);
    } else {
        SetSpotlightStage(RI, 0);
        Pass->StagesUsed = 1;
    }
    if (NumPasses) {
        *NumPasses = RI->CurrentState->NumPasses;
    }
    RI->CurrentState->unk_558 = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *Pointer);

void Driver_mask_setup(FD3DMaterialSetup **Setups)
{
    Escape(&GMalloc);
    Setups[0] = new(L"D3DMaterialState") FD3DSetup40;
    Setups[1] = new(L"D3DMaterialState") FD3DSetup3c;
}
