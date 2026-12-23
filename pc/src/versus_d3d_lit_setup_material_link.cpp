// versus_d3d_lit_setup_material_link.cpp -- the stages that SetMaterial takes for a texture, a
// combiner or a constant material, linked in as context
//
// Never a unit of its own: versus_d3d_lit_setup_bitmap.cpp has 0x7d4a0, and this is that function
// as a member.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_lit_setup_material.h"

/*
================
FD3DLitOpacitySetup::SetBitmapStages

The vertex lighting and the lightmap in the shape of the material's alpha. A texture that asks for
masking or alpha blending does so when no modifier decides it.
================
*/
UBOOL FD3DLitOpacitySetup::SetBitmapStages(FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo ModifierInfo)
{
    UTexture *Texture = Cast<UTexture>(Material);
    UBOOL AlphaTest = 0;
    INT AlphaRef = 0x7f;

    if (ModifierInfo.ModifyFramebufferBlending) {
        if (ModifierInfo.AlphaTest) {
            AlphaTest = 1;
            AlphaRef = ModifierInfo.AlphaRef;
        } else if (ModifierInfo.FrameBufferBlending == FB_AlphaBlend) {
            AlphaTest = 1;
            AlphaRef = 0;
        }
    } else if (Texture) {
        if (Texture->bMasked || Texture->bAlphaTexture) {
            AlphaTest = 1;
            AlphaRef = Texture->bAlphaTexture ? 0 : 0x7f;
        }
        if (Texture->bMasked) {
            ModifierInfo.ModifyFramebufferBlending = 1;
            ModifierInfo.FrameBufferBlending = ModifierInfo.ModifyColor && ModifierInfo.AlphaBlend ?
                FB_AlphaBlend : FB_Overwrite;
            ModifierInfo.ZWrite = 1;
            ModifierInfo.ZTest = 1;
            ModifierInfo.AlphaTest = 1;
            ModifierInfo.AlphaRef = 0x7f;
            if (!ModifierInfo.ModifyColor) {
                ModifierInfo.TwoSided = Texture->bTwoSided;
            }
        } else if (Texture->bAlphaTexture) {
            ModifierInfo.ModifyFramebufferBlending = 1;
            ModifierInfo.FrameBufferBlending = FB_AlphaBlend;
            ModifierInfo.ZWrite = 1;
            ModifierInfo.ZTest = 1;
            ModifierInfo.AlphaTest = 1;
            ModifierInfo.AlphaRef = 0;
            if (!ModifierInfo.ModifyColor) {
                ModifierInfo.TwoSided = Texture->bTwoSided;
            }
        } else if (!ModifierInfo.ModifyColor) {
            ModifierInfo.TwoSided = Texture->bTwoSided;
        }
    }

    INT StageIndex = 0;
    INT PassIndex = 0;
    INT ExtraStages = 0;
    FRenderState *State = RI->CurrentState;
    UBOOL LightmapFirst = State->Lightmap && !ModifierInfo.ModifyFramebufferBlending &&
        RI->EffectAlpha;

    if (!RI->SetMaterialStages(Material, PassIndex, StageIndex, ExtraStages, ModifierInfo, 0, 0)) {
        return 0;
    }
    if (!AlphaTest && StageIndex == 1) {
        State->Passes[0]->Stages[0].Texture = 0;
        State->Passes[0]->TextureFactor = 0xff000000;
        State->Passes[0]->Stages[0].ColorOp = D3DTOP_SELECTARG1;
        State->Passes[0]->Stages[0].ColorArg1 = D3DTA_TFACTOR;
        State->Passes[0]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
        State->Passes[0]->Stages[0].AlphaArg1 = D3DTA_TFACTOR;
    }
    if (State->Lightmap) {
        SetStageLightmap(&State->Passes[PassIndex]->Stages[StageIndex++], State->Lightmap,
            LightmapFirst);
    }
    if (State->UseStaticLighting || State->UseDynamicLighting) {
        FD3DStageState *Stage = &State->Passes[PassIndex]->Stages[0];
        Stage->AlphaArg2 = D3DTA_DIFFUSE;
        Stage->ColorArg2 = D3DTA_DIFFUSE;
        Stage->ColorOp = D3DTOP_SELECTARG2;
    }
    State->Passes[0]->AlphaBlending = 0;
    State->Passes[0]->AlphaTest = AlphaTest;
    State->Passes[0]->AlphaRef = AlphaRef;
    State->Passes[0]->ZWrite = 1;
    State->Passes[0]->ZTest = 1;
    State->Passes[0]->TwoSided = ModifierInfo.TwoSided;
    if (PassIndex == 2) {
        State->Passes[1]->AlphaBlending = 0;
        State->Passes[1]->AlphaTest = 0;
        State->Passes[1]->ZWrite = 0;
        State->Passes[1]->ZTest = 2;
        State->Passes[1]->TwoSided = ModifierInfo.TwoSided;
    }
    State->Passes[PassIndex]->StagesUsed = StageIndex;
    PassIndex++;
    State->NumPasses = PassIndex;
    return 1;
}
