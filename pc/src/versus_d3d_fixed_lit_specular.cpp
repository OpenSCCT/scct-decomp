// versus_d3d_fixed_lit_specular.cpp -- the setup of a lit material with a specular map for cards
// that have no pixel shaders. The class is the one whose vtable is at 0x10c0bec8. Its name is not
// known and its method carries the name of the pixel shader version's.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

class UnnamedMaterialSetup_10c0bec8 {
public:
    UBOOL SetLitSpecularMaterial(FD3DRenderInterface *RI, ULitSpecularMaterial *Material,
        FModifierInfo ModifierInfo);
};

/*
================
UnnamedMaterialSetup_10c0bec8::SetLitSpecularMaterial

One pass: the diffuse material, the specular mask as its alpha, the specular map added through it,
then the color of the modifiers and the detail texture of the diffuse texture.
================
*/
UBOOL UnnamedMaterialSetup_10c0bec8::SetLitSpecularMaterial(FD3DRenderInterface *RI,
    ULitSpecularMaterial *Material, FModifierInfo ModifierInfo)
{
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
    INT MaxTextures = RI->RenDev->MaxSimultaneousTextures;
    INT MaxExtraStages = RI->RenDev->MaxTextureBlendStages - MaxTextures;

    if (!RI->SetMaterialStages(Material->Diffuse, PassIndex, StageIndex, ExtraStages, ModifierInfo,
            0, 0)) {
        return 0;
    }

    FD3DStageState *Stage;

    FModifierInfo MaskModifierInfo = ModifierInfo;
    UBitmapMaterial *Mask =
        CheckMaterial<UBitmapMaterial>(RI, Material->SpecularityMask, &MaskModifierInfo, 0);
    if (!Mask) {
        Mask = CheckMaterial<UBitmapMaterial>(RI,
            RI->LockedViewport->Actor->Level->DefaultTexture, &MaskModifierInfo, 0);
    }
    Stage = &RI->CurrentState->Passes[PassIndex]->Stages[StageIndex];
    RI->SetStageTexture(Mask, Stage);
    Stage->AlphaArg1 = D3DTA_TEXTURE;
    Stage->AlphaArg2 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    Stage->ColorArg2 = D3DTA_CURRENT;
    Stage->ColorOp = D3DTOP_SELECTARG2;
    RI->SetStageTransform(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
        &MaskModifierInfo);
    if (RI->unk_104 != 255) {
        // The byte in all four channels of the texture factor.
        RI->CurrentState->Passes[PassIndex]->TextureFactor =
            (((((RI->unk_104 << 8) | RI->unk_104) << 8) | RI->unk_104) << 8) | RI->unk_104;
        RI->CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg2 = D3DTA_TFACTOR;
        RI->CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE;
    }
    StageIndex++;

    FModifierInfo SpecularModifierInfo = ModifierInfo;
    UBitmapMaterial *Specular =
        CheckMaterial<UBitmapMaterial>(RI, Material->Specular, &SpecularModifierInfo, 0);
    Stage = &RI->CurrentState->Passes[PassIndex]->Stages[StageIndex];
    RI->SetStageTexture(Specular, Stage);
    Stage->AlphaArg1 = D3DTA_CURRENT;
    Stage->AlphaOp = D3DTOP_SELECTARG1;
    Stage->ColorArg1 = D3DTA_CURRENT;
    Stage->ColorArg2 = D3DTA_TEXTURE;
    Stage->ColorOp = D3DTOP_MODULATEALPHA_ADDCOLOR;
    RI->SetStageTransform(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
        &SpecularModifierInfo);
    StageIndex++;

    if (ModifierInfo.ModifyColor) {
        if (StageIndex < MaxTextures + MaxExtraStages) {
            if (ModifierInfo.AlphaBlend &&
                RI->CurrentState->Passes[PassIndex]->SrcBlend == D3DBLEND_ONE &&
                RI->CurrentState->Passes[PassIndex]->DestBlend == D3DBLEND_ZERO) {
                RI->CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
                RI->CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_INVSRCALPHA;
            }
            RI->SetStageTextureFactor(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex]);
            RI->CurrentState->Passes[PassIndex]->TextureFactor = ModifierInfo.Color;
            RI->CurrentState->Passes[PassIndex]->AlphaBlending |= ModifierInfo.AlphaBlend;
            RI->CurrentState->Passes[PassIndex]->TwoSided |= ModifierInfo.TwoSided;
            StageIndex++;
            if (MaxExtraStages) {
                ExtraStages++;
            }
        } else {
            return 0;
        }
    } else if (!ModifierInfo.ModifyFramebufferBlending) {
        RI->CurrentState->Passes[PassIndex]->TwoSided |= ModifierInfo.TwoSided;
    }

    if (RI->RenDev->DetailTextures && RI->CurrentState->DetailTextureEnabled && Detail) {
        FModifierInfo DetailModifierInfo = ModifierInfo;
        DetailModifierInfo.Scale(DetailScale);
        UBitmapMaterial *DetailBitmap =
            CheckMaterial<UBitmapMaterial>(RI, Detail, &DetailModifierInfo, 0);
        if (DetailBitmap) {
            RI->SetDetailStage(DetailBitmap, PassIndex, StageIndex, ExtraStages,
                DetailModifierInfo, 0);
        }
    }

    RI->CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
    PassIndex++;
    RI->CurrentState->NumPasses = PassIndex;
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_SetFixedLitSpecular(UnnamedMaterialSetup_10c0bec8 *Setup, FD3DRenderInterface *RI,
    ULitSpecularMaterial *Material, const FModifierInfo &ModifierInfo)
{
    return Setup->SetLitSpecularMaterial(RI, Material, ModifierInfo);
}
