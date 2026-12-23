// versus_d3d_lit_specular_material.cpp -- the Direct3D render interface's setup of a lit material
// with a specular map.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

/*
================
FD3DRenderInterface::SetLitSpecularMaterial

One pass with a pixel shader: the lightmap, the diffuse material, the specular map and its mask,
then the color of the modifiers and the detail texture of the diffuse texture.
================
*/
UBOOL FD3DRenderInterface::SetLitSpecularMaterial(ULitSpecularMaterial *Material,
    FModifierInfo ModifierInfo)
{
    UBOOL LightmapFirst =
        CurrentState->Lightmap && !ModifierInfo.ModifyFramebufferBlending && unk_c;
    UMaterial *Detail = 0;
    FLOAT DetailScale = 8.f;

    if (!ModifierInfo.ModifyFramebufferBlending) {
        UTexture *Texture = Cast<UTexture>(Material->Diffuse);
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
                    ModifierInfo.TwoSided = Material->TwoSided;
                }
            } else if (Texture->bAlphaTexture) {
                ModifierInfo.ModifyFramebufferBlending = 1;
                ModifierInfo.FrameBufferBlending = FB_AlphaBlend;
                ModifierInfo.ZWrite = 1;
                ModifierInfo.ZTest = 1;
                ModifierInfo.AlphaTest = 1;
                ModifierInfo.AlphaRef = 0;
                if (!ModifierInfo.ModifyColor) {
                    ModifierInfo.TwoSided = Material->TwoSided;
                }
            } else if (!ModifierInfo.ModifyColor) {
                ModifierInfo.TwoSided = Material->TwoSided;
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

    if (CurrentState->Lightmap) {
        CurrentState->Passes[0]->Stages[0].AlphaArg1 = D3DTA_DIFFUSE;
        CurrentState->Passes[0]->Stages[0].AlphaOp = D3DTOP_SELECTARG1;
        CurrentState->Passes[0]->Stages[0].ColorArg1 = D3DTA_DIFFUSE;
        CurrentState->Passes[0]->Stages[0].ColorArg2 = D3DTA_TEXTURE;
        CurrentState->Passes[0]->Stages[0].ColorOp = D3DTOP_SELECTARG2;
        CurrentState->Passes[0]->Stages[0].Texture = CurrentState->Lightmap;
        CurrentState->Passes[0]->Stages[0].AddressU = D3DTADDRESS_CLAMP;
        CurrentState->Passes[0]->Stages[0].AddressV = D3DTADDRESS_CLAMP;
        CurrentState->Passes[0]->Stages[0].TexCoordIndex = 1;
        CurrentState->Passes[0]->Stages[0].UseMatrix = 0;
        StageIndex++;
        if (LightmapFirst) {
            CurrentState->Passes[0]->PixelShader = RenDev->LitSpecularLightmapShader;
        } else if (!CurrentState->UseStaticLighting && !CurrentState->UseDynamicLighting &&
            unk_10 != 15) {
            CurrentState->Passes[0]->PixelShader = RenDev->LitSpecularBlendShader;
        } else {
            CurrentState->Passes[0]->PixelShader = RenDev->LitSpecularDynamicShader;
        }
    } else {
        CurrentState->Passes[0]->PixelShader = RenDev->LitSpecularAmbientShader;
        FLOAT Ambient = unk_104 / 255.f;
        CurrentState->Passes[0]->NumPixelShaderConstants = 1;
        CurrentState->Passes[0]->PixelShaderConstants[0] = FPlane(Ambient, Ambient, Ambient, 0.f);
    }

    if (!SetMaterialStages(Material->Diffuse, PassIndex, StageIndex, ExtraStages, ModifierInfo, 0,
            LightmapFirst)) {
        return 0;
    }

    FD3DStageState *Stage;

    FModifierInfo SpecularModifierInfo = ModifierInfo;
    UBitmapMaterial *Specular =
        CheckMaterial<UBitmapMaterial>(this, Material->Specular, &SpecularModifierInfo, 0);
    Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
    SetStageTexture(Specular, Stage);
    Stage->AlphaArg1 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    Stage->ColorArg1 = D3DTA_CURRENT;
    Stage->ColorArg2 = D3DTA_TEXTURE;
    Stage->ColorOp = D3DTOP_MODULATEALPHA_ADDCOLOR;
    SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
        &SpecularModifierInfo);
    StageIndex++;

    FModifierInfo MaskModifierInfo = ModifierInfo;
    UBitmapMaterial *Mask =
        CheckMaterial<UBitmapMaterial>(this, Material->SpecularityMask, &MaskModifierInfo, 0);
    if (!Mask) {
        Mask = CheckMaterial<UBitmapMaterial>(this,
            LockedViewport->Actor->Level->DefaultTexture, &MaskModifierInfo, 0);
    }
    Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
    SetStageTexture(Mask, Stage);
    Stage->AlphaArg1 = D3DTA_TEXTURE;
    Stage->AlphaArg2 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    Stage->ColorArg2 = D3DTA_CURRENT;
    Stage->ColorOp = D3DTOP_SELECTARG2;
    SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex], &MaskModifierInfo);
    StageIndex++;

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
UBOOL Driver_SetLitSpecularMaterial(FD3DRenderInterface *RI, ULitSpecularMaterial *Material,
    const FModifierInfo &ModifierInfo)
{
    return RI->SetLitSpecularMaterial(Material, ModifierInfo);
}
