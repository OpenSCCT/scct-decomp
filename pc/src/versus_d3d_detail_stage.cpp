// versus_d3d_detail_stage.cpp -- the detail texture of a material, as one more stage of the current
// pass or as a pass of its own.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

/*
================
FD3DRenderInterface::SetDetailStage

Without a free stage the detail texture multiplies the frame buffer in a pass of its own, unless
the material is blended.
================
*/
void FD3DRenderInterface::SetDetailStage(UBitmapMaterial *Material, INT &PassIndex, INT &StageIndex,
    INT &ExtraStages, FModifierInfo ModifierInfo, UBOOL Blended)
{
    INT MaxTextures = RenDev->MaxSimultaneousTextures;

    if (StageIndex >= MaxTextures + ExtraStages) {
        if (ModifierInfo.ModifyFramebufferBlending && ModifierInfo.FrameBufferBlending) {
            return;
        }
        if (Blended) {
            return;
        }
        CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
        PassIndex++;
        StageIndex = 0;
        CurrentState->Passes[PassIndex] = MaterialStates.Get(&DefaultMaterialState);
        CurrentState->Passes[PassIndex]->ZWrite = 0;

        FD3DStageState *Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
        SetStageTexture(Material, Stage);
        Stage->ColorArg1 = D3DTA_TEXTURE;
        Stage->ColorOp = D3DTOP_SELECTARG1;
        Stage->AlphaArg1 = D3DTA_DIFFUSE;
        Stage->AlphaOp = D3DTOP_SELECTARG1;
        Stage->MipBias = RenDev->DetailTexMipBias;
        SetStageTransform(Stage, &ModifierInfo);
        StageIndex++;

        CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_DESTCOLOR;
        CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_SRCCOLOR;
        CurrentState->Passes[PassIndex]->AlphaBlending = 1;
        CurrentState->Passes[PassIndex]->ZWrite = 0;
        CurrentState->Passes[PassIndex]->ZTest = 1;
        CurrentState->Passes[PassIndex]->OverrideFogColor = 1;
        CurrentState->Passes[PassIndex]->FogColor = FColor(127, 127, 127, 0);
        CurrentState->Passes[PassIndex]->TwoSided = ModifierInfo.TwoSided;
    } else {
        FD3DStageState *Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
        SetStageTexture(Material, Stage);
        Stage->ColorArg1 = D3DTA_TEXTURE;
        Stage->ColorArg2 = D3DTA_CURRENT;
        Stage->ColorOp = D3DTOP_MODULATE2X;
        Stage->AlphaArg1 = D3DTA_CURRENT;
        Stage->AlphaOp = D3DTOP_SELECTARG1;
        Stage->MipBias = RenDev->DetailTexMipBias;
        SetStageTransform(Stage, &ModifierInfo);
        StageIndex++;
    }
}

/*
================
FModifierInfo::FModifierInfo
================
*/
FModifierInfo::FModifierInfo()
{
    ModifyTextureTransforms = 0;
    ModifyFramebufferBlending = 0;
    ModifyColor = 0;
    ModifyOpacity = 0;
    Matrix = FMatrix::Identity;
    TexCoordSource = 0;
    TexCoordCount = 0;
    TexCoordProjected = 0;
    FrameBufferBlending = 0;
    ZWrite = 1;
    ZTest = 1;
    AlphaTest = 0;
    TwoSided = 0;
    AlphaRef = 0;
    Color = FColor((DWORD)0);
    AlphaBlend = 0;
    UsedModifier = 0;
    Opacity = 0;
    OpacityOverrideTexModifier = 0;
}

/*
================
FModifierInfo::Scale
================
*/
void FModifierInfo::Scale(FLOAT Amount)
{
    ModifyTextureTransforms = 1;
    Matrix *= FMatrix(FPlane(Amount, 0, 0, 0), FPlane(0, Amount, 0, 0), FPlane(0, 0, 1, 0),
        FPlane(0, 0, 0, 1));
}
