// versus_d3d_material_stages.cpp -- the texture stages of one material of the Direct3D render
// interface: a texture, the vertex color, a constant color or a combiner of two materials.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

// How a combiner mixes the colors of its materials. The names are UnrealScript's.
enum EColorOperation {
    CO_Use_Color_From_Material1,
    CO_Use_Color_From_Material2,
    CO_Multiply,
    CO_Add,
    CO_Subtract,
    CO_AlphaBlend_With_Mask,
    CO_Add_With_Mask_Modulation
};

// How a combiner mixes the alpha of its materials. The names are UnrealScript's.
enum EAlphaOperation {
    AO_Use_Mask,
    AO_Multiply,
    AO_Add,
    AO_Use_Alpha_From_Material1,
    AO_Use_Alpha_From_Material2
};

/*
================
FD3DRenderInterface::SetMaterialStages

Adds the stages of Material to the pass. Returns 0 when they do not fit. InvertAlpha asks for the
complement of the material's alpha, Modulate for the product with the stages before it.
================
*/
UBOOL FD3DRenderInterface::SetMaterialStages(UMaterial *Material, INT &PassIndex, INT &StageIndex,
    INT &ExtraStages, FModifierInfo ModifierInfo, UBOOL InvertAlpha, UBOOL Modulate)
{
    INT MaxTextures = RenDev->MaxSimultaneousTextures;
    INT MaxExtraStages = RenDev->MaxTextureBlendStages - MaxTextures;

    if (!Material) {
        if (Modulate && CurrentState->LightingModulate2X) {
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_ADD;
            StageIndex++;
        }
        return 1;
    }

    UBitmapMaterial *Bitmap = CheckMaterial<UBitmapMaterial>(this, Material, &ModifierInfo, 0);
    if (Bitmap) {
        if (StageIndex >= MaxTextures + ExtraStages) {
            return 0;
        }
        SetStageTexture(Bitmap, &CurrentState->Passes[PassIndex]->Stages[StageIndex]);
        CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
            D3DTA_TEXTURE + (InvertAlpha ? D3DTA_COMPLEMENT : 0);
        CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
        if (Modulate) {
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp =
                CurrentState->LightingModulate2X ? D3DTOP_MODULATE2X : D3DTOP_MODULATE;
        } else {
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
        }
        SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex], &ModifierInfo);
        StageIndex++;
        return 1;
    }

    if (CheckMaterial<UVertexColor>(this, Material, &ModifierInfo, 0)) {
        if (StageIndex >= MaxTextures + MaxExtraStages) {
            return 0;
        }
        CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
        CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG2;
        CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_DIFFUSE;
        CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
        StageIndex++;
        if (MaxExtraStages) {
            ExtraStages++;
        }
        return 1;
    }

    UCombiner *Combiner = CheckMaterial<UCombiner>(this, Material, &ModifierInfo, 0);
    if (Combiner) {
        UBitmapMaterial *Bitmap1 = CheckMaterial<UBitmapMaterial>(this, Combiner->Material1, 0, 0);
        UBitmapMaterial *Bitmap2 = CheckMaterial<UBitmapMaterial>(this, Combiner->Material2, 0, 0);
        UMaterial *First;
        UMaterial *Second;
        UBOOL Swapped;

        if (!Combiner->Material1) {
            return 0;
        }
        if (!Bitmap1 && !Bitmap2) {
            return 0;
        }
        if (Bitmap1 && !Bitmap2) {
            First = Combiner->Material2;
            Second = Combiner->Material1;
            Swapped = 1;
        } else if (Combiner->InvertMask && Bitmap1 && Combiner->Mask == Combiner->Material2) {
            First = Combiner->Material2;
            Second = Combiner->Material1;
            Swapped = 1;
        } else {
            First = Combiner->Material1;
            Second = Combiner->Material2;
            Swapped = 0;
        }

        if (!SetMaterialStages(First, PassIndex, StageIndex, ExtraStages, ModifierInfo,
                Combiner->Mask == First && Combiner->InvertMask, 0)) {
            return 0;
        }

        // Where the mask ends up.
        UBOOL TextureAlpha = 0;
        UBOOL FactorAlpha = 0;
        UBOOL DiffuseAlpha = 0;

        if (Combiner->Mask) {
            if (Combiner->Mask == Second) {
                if (Combiner->InvertMask) {
                    if (StageIndex >= MaxTextures + ExtraStages) {
                        return 0;
                    }
                    FModifierInfo MaskModifierInfo = ModifierInfo;
                    UBitmapMaterial *MaskBitmap =
                        CheckMaterial<UBitmapMaterial>(this, Combiner->Mask, &MaskModifierInfo, 0);
                    SetStageTexture(MaskBitmap,
                        &CurrentState->Passes[PassIndex]->Stages[StageIndex]);
                    SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                        &MaskModifierInfo);
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                        D3DTA_TEXTURE | D3DTA_COMPLEMENT;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                    StageIndex++;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                        D3DTA_CURRENT | (InvertAlpha ? D3DTA_COMPLEMENT : 0);
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                } else {
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                        D3DTA_TEXTURE | (InvertAlpha ? D3DTA_COMPLEMENT : 0);
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    TextureAlpha = 1;
                }
            } else if (Combiner->Mask != First) {
                if (CheckMaterial<UBitmapMaterial>(this, Combiner->Mask, 0, 0)) {
                    if (StageIndex >= MaxTextures + ExtraStages) {
                        return 0;
                    }
                    FModifierInfo MaskModifierInfo = ModifierInfo;
                    UBitmapMaterial *MaskBitmap =
                        CheckMaterial<UBitmapMaterial>(this, Combiner->Mask, &MaskModifierInfo, 0);
                    SetStageTexture(MaskBitmap,
                        &CurrentState->Passes[PassIndex]->Stages[StageIndex]);
                    SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                        &MaskModifierInfo);
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                        D3DTA_TEXTURE | (Combiner->InvertMask ? D3DTA_COMPLEMENT : 0);
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                    StageIndex++;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                        D3DTA_CURRENT | (InvertAlpha ? D3DTA_COMPLEMENT : 0);
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                } else if (CheckMaterial<UVertexColor>(this, Combiner->Mask, 0, 0)) {
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_DIFFUSE;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    DiffuseAlpha = 1;
                } else {
                    UConstantMaterial *Constant =
                        CheckMaterial<UConstantMaterial>(this, Combiner->Mask, 0, 0);
                    if (!Constant) {
                        return 0;
                    }
                    FColor Color = Constant->GetColor(LockedViewport->Actor->Level->TimeSeconds);
                    if (CurrentState->Passes[PassIndex]->TextureFactor &&
                        CurrentState->Passes[PassIndex]->TextureFactor != Color) {
                        return 0;
                    }
                    CurrentState->Passes[PassIndex]->TextureFactor = Color;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_TFACTOR;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    FactorAlpha = 1;
                }
            }
        }

        if (StageIndex >= MaxTextures + ExtraStages) {
            return 0;
        }
        FModifierInfo SecondModifierInfo = ModifierInfo;
        UBitmapMaterial *SecondBitmap =
            CheckMaterial<UBitmapMaterial>(this, Second, &SecondModifierInfo, 0);
        SetStageTexture(SecondBitmap,
            &CurrentState->Passes[PassIndex]->Stages[StageIndex]);
        SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
            &SecondModifierInfo);

        switch (Combiner->CombineOperation) {
        case CO_Use_Color_From_Material1:
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp =
                Swapped ? D3DTOP_SELECTARG1 : D3DTOP_SELECTARG2;
            break;
        case CO_Use_Color_From_Material2:
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp =
                Swapped ? D3DTOP_SELECTARG2 : D3DTOP_SELECTARG1;
            break;
        case CO_Multiply:
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp =
                Combiner->Modulate4X ? D3DTOP_MODULATE4X :
                Combiner->Modulate2X ? D3DTOP_MODULATE2X : D3DTOP_MODULATE;
            break;
        case CO_Add:
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_ADD;
            break;
        case CO_Subtract:
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 =
                Swapped ? D3DTA_CURRENT : D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 =
                Swapped ? D3DTA_TEXTURE : D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SUBTRACT;
            break;
        case CO_AlphaBlend_With_Mask:
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 =
                Swapped ? D3DTA_CURRENT : D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 =
                Swapped ? D3DTA_TEXTURE : D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp =
                TextureAlpha ? D3DTOP_BLENDTEXTUREALPHA :
                FactorAlpha ? D3DTOP_BLENDFACTORALPHA :
                DiffuseAlpha ? D3DTOP_BLENDDIFFUSEALPHA : D3DTOP_BLENDCURRENTALPHA;
            break;
        case CO_Add_With_Mask_Modulation:
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 =
                Swapped ? D3DTA_CURRENT : D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg2 =
                Swapped ? D3DTA_TEXTURE : D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp =
                D3DTOP_MODULATEALPHA_ADDCOLOR;
            break;
        }

        switch (Combiner->AlphaOperation) {
        case AO_Multiply:
            if (Combiner->Mask && Combiner->Mask != Combiner->Material1 &&
                Combiner->Mask != Combiner->Material2) {
                return 0;
            }
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_MODULATE;
            if (InvertAlpha) {
                StageIndex++;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                    D3DTA_CURRENT | D3DTA_COMPLEMENT;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
            }
            break;
        case AO_Add:
            if (Combiner->Mask && Combiner->Mask != Combiner->Material1 &&
                Combiner->Mask != Combiner->Material2) {
                return 0;
            }
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_ADD;
            if (InvertAlpha) {
                StageIndex++;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                    D3DTA_CURRENT | D3DTA_COMPLEMENT;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
            }
            break;
        case AO_Use_Alpha_From_Material1:
            if (Combiner->Mask && Combiner->Mask != Combiner->Material1 &&
                Combiner->Mask != Combiner->Material2) {
                return 0;
            }
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp =
                Swapped ? D3DTOP_SELECTARG1 : D3DTOP_SELECTARG2;
            if (InvertAlpha) {
                StageIndex++;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                    D3DTA_CURRENT | D3DTA_COMPLEMENT;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
            }
            break;
        case AO_Use_Alpha_From_Material2:
            if (Combiner->Mask && Combiner->Mask != Combiner->Material1 &&
                Combiner->Mask != Combiner->Material2) {
                return 0;
            }
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_TEXTURE;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg2 = D3DTA_CURRENT;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp =
                Swapped ? D3DTOP_SELECTARG2 : D3DTOP_SELECTARG1;
            if (InvertAlpha) {
                StageIndex++;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 =
                    D3DTA_CURRENT | D3DTA_COMPLEMENT;
                CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
            }
            break;
        }
        StageIndex++;
    } else {
        UConstantMaterial *Constant =
            CheckMaterial<UConstantMaterial>(this, Material, &ModifierInfo, 0);
        if (Constant) {
            FColor Color = Constant->GetColor(LockedViewport->Actor->Level->TimeSeconds);
            if (CurrentState->Passes[PassIndex]->TextureFactor &&
                CurrentState->Passes[PassIndex]->TextureFactor != Color) {
                return 0;
            }
            if (StageIndex >= MaxTextures + MaxExtraStages) {
                return 0;
            }
            CurrentState->Passes[PassIndex]->TextureFactor = Color;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_TFACTOR;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_TFACTOR;
            CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
            if (MaxExtraStages) {
                ExtraStages++;
            }
            StageIndex++;
        }
    }
    return 1;
}
