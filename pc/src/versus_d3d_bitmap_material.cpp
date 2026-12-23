// versus_d3d_bitmap_material.cpp -- the Direct3D render interface's setup of a material that is a
// texture under modifiers.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

/*
================
FD3DRenderInterface::SetBitmapMaterial

The texture, its lighting, the color of the modifiers and the detail texture. A texture that asks
for masking or alpha blending does so when no modifier decides it.
================
*/
UBOOL FD3DRenderInterface::SetBitmapMaterial(UMaterial *Material, FModifierInfo ModifierInfo)
{
    UBOOL LightmapFirst =
        CurrentState->Lightmap && !ModifierInfo.ModifyFramebufferBlending && unk_c;
    UMaterial *Detail = 0;
    FLOAT DetailScale = 8.f;

    if (!ModifierInfo.ModifyFramebufferBlending) {
        UTexture *Texture = Cast<UTexture>(Material);
        if (Texture) {
            if (Texture->bMasked) {
                ModifierInfo.ModifyFramebufferBlending = 1;
                ModifierInfo.FrameBufferBlending =
                    ModifierInfo.ModifyColor && ModifierInfo.AlphaBlend ?
                    FB_AlphaBlend : FB_Overwrite;
                ModifierInfo.ZWrite = 1;
                ModifierInfo.ZTest = 1;
                ModifierInfo.AlphaTest = 1;
                ModifierInfo.AlphaRef = 127;
                if (!ModifierInfo.ModifyColor) {
                    ModifierInfo.TwoSided = Texture->bTwoSided;
                }
            } else if (Texture->bAlphaTexture) {
                ModifierInfo.ModifyFramebufferBlending = 1;
                ModifierInfo.FrameBufferBlending = FB_AlphaBlend;
                ModifierInfo.ZWrite = 0;
                ModifierInfo.ZTest = 1;
                ModifierInfo.AlphaTest = 1;
                ModifierInfo.AlphaRef = 0;
                if (!ModifierInfo.ModifyColor) {
                    ModifierInfo.TwoSided = Texture->bTwoSided;
                }
            } else if (!ModifierInfo.ModifyColor) {
                ModifierInfo.TwoSided = Texture->bTwoSided;
            }
            Detail = Texture->Detail;
            DetailScale = Texture->DetailScale;
        }
    }

    INT StageIndex = 0;
    INT PassIndex = 0;
    INT ExtraStages = 0;
    INT MaxTextures = RenDev->MaxSimultaneousTextures;
    INT MaxExtraStages = RenDev->MaxTextureBlendStages - MaxTextures;

    if (LightmapFirst) {
        CurrentState->Passes[0]->Stages[0].AlphaArg1 = D3DTA_DIFFUSE;
        CurrentState->Passes[0]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
        CurrentState->Passes[0]->Stages[0].ColorArg1 = D3DTA_DIFFUSE;
        CurrentState->Passes[0]->Stages[0].ColorArg2 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[0].ColorOp = D3DTOP_ADD;
        CurrentState->Passes[0]->Stages[0].Texture = CurrentState->Lightmap;
        CurrentState->Passes[0]->Stages[0].AddressU = D3DTADDRESS_CLAMP;
        CurrentState->Passes[0]->Stages[0].AddressV = D3DTADDRESS_CLAMP;
        CurrentState->Passes[0]->Stages[0].TexCoordIndex = 1;
        CurrentState->Passes[0]->Stages[0].UseMatrix = 0;
        StageIndex++;
    }

    if (!SetMaterialStages(Material, PassIndex, StageIndex, ExtraStages, ModifierInfo, 0,
            LightmapFirst)) {
        return 0;
    }

    if (CurrentState->UseStaticLighting || CurrentState->UseDynamicLighting) {
        SetStageDiffuseModulate(&CurrentState->Passes[PassIndex]->Stages[0], 0);
    }
    if (!LightmapFirst && CurrentState->Lightmap) {
        if (StageIndex < MaxTextures) {
            SetStageLightmap(&CurrentState->Passes[PassIndex]->Stages[StageIndex++],
                CurrentState->Lightmap);
        } else {
            CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
            PassIndex++;
            StageIndex = 0;
            CurrentState->Passes[PassIndex] = MaterialStates.Get(&DefaultMaterialState);
            CurrentState->Passes[PassIndex]->ZWrite = 0;
            SetStageLightmapAlone(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                CurrentState->Lightmap, CurrentState->UseStaticLighting);
            StageIndex++;
            CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_DESTCOLOR;
            CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_SRCCOLOR;
            CurrentState->Passes[PassIndex]->FogColor = FColor(127, 127, 127, 0);
            CurrentState->Passes[PassIndex]->OverrideFogColor = 1;
            CurrentState->Passes[PassIndex]->TwoSided = ModifierInfo.TwoSided;
            CurrentState->Passes[PassIndex]->AlphaBlending = 1;
        }
    }

    if (ModifierInfo.ModifyFramebufferBlending) {
        SetFramebufferBlending(&ModifierInfo);
    }
    if (ModifierInfo.ModifyColor) {
        if (StageIndex < MaxTextures + MaxExtraStages) {
            if (ModifierInfo.AlphaBlend &&
                CurrentState->Passes[PassIndex]->SrcBlend == D3DBLEND_ONE &&
                CurrentState->Passes[PassIndex]->DestBlend == D3DBLEND_ZERO) {
                CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
                CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_INVSRCALPHA;
            }
            SetStageTextureFactor(&CurrentState->Passes[PassIndex]->Stages[StageIndex]);
            CurrentState->Passes[PassIndex]->TextureFactor = ModifierInfo.Color;
            CurrentState->Passes[PassIndex]->AlphaBlending |= ModifierInfo.AlphaBlend;
            CurrentState->Passes[PassIndex]->TwoSided |= ModifierInfo.TwoSided;
            StageIndex++;
            if (MaxExtraStages) {
                ExtraStages++;
            }
        } else {
            return 0;
        }
    } else if (!ModifierInfo.ModifyFramebufferBlending) {
        CurrentState->Passes[PassIndex]->TwoSided |= ModifierInfo.TwoSided;
    }

    if (RenDev->DetailTextures && CurrentState->DetailTextureEnabled && Detail) {
        FModifierInfo DetailModifierInfo = ModifierInfo;
        DetailModifierInfo.Scale(DetailScale);
        UBitmapMaterial *DetailBitmap =
            CheckMaterial<UBitmapMaterial>(this, Detail, &DetailModifierInfo, 0);
        if (DetailBitmap) {
            SetDetailStage(DetailBitmap, PassIndex, StageIndex, ExtraStages, DetailModifierInfo,
                0);
        }
    }

    CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
    PassIndex++;
    CurrentState->NumPasses = PassIndex;
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_SetBitmapMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    const FModifierInfo &ModifierInfo)
{
    return RI->SetBitmapMaterial(Material, ModifierInfo);
}
