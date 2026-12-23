// versus_d3d_shader_material.cpp -- the Direct3D render interface's setup of a UShader.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

/*
================
FD3DRenderInterface::SetShaderMaterial

The diffuse material with its lighting, the self illumination, the detail texture and the specular
material, in one pass where the stages allow it. A shader with an opacity material keeps its alpha
in every pass.
================
*/
UBOOL FD3DRenderInterface::SetShaderMaterial(UShader *Shader, FModifierInfo ModifierInfo)
{
    FD3DStageState *Stage;
    INT MaxTextures = RenDev->MaxSimultaneousTextures;
    INT MaxExtraStages = RenDev->MaxTextureBlendStages - MaxTextures;
    INT StageIndex = 0;
    INT PassIndex = 0;
    INT ExtraStages = 0;
    UMaterial *Diffuse = Shader->Diffuse;
    UBOOL SelfIlluminationOnly = 0;
    UBOOL UseLightmap = CurrentState->Lightmap != 0;
    UBOOL UseLighting = CurrentState->UseStaticLighting || CurrentState->UseDynamicLighting;

    if (Shader->SelfIllumination && !Shader->SelfIlluminationMask) {
        Diffuse = Shader->SelfIllumination;
        SelfIlluminationOnly = 1;
        UseLighting = 0;
        UseLightmap = 0;
    }

    UBOOL LightmapFirst = UseLightmap && !ModifierInfo.ModifyFramebufferBlending && unk_c;
    UMaterial *Opacity = Shader->Opacity;
    UBOOL ModifyOpacityTexture = 1;
    if (ModifierInfo.ModifyOpacity) {
        Opacity = ModifierInfo.Opacity;
        ModifyOpacityTexture = !ModifierInfo.OpacityOverrideTexModifier;
    }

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

    if (!Opacity) {
        if (!SetMaterialStages(Diffuse, PassIndex, StageIndex, ExtraStages, ModifierInfo, 0,
            LightmapFirst)) {
            return 0;
        }

        if (StageIndex == 1) {
            if (UseLighting) {
                SetStageDiffuseModulate(&CurrentState->Passes[PassIndex]->Stages[0], 0);
            }
            if (!LightmapFirst && UseLightmap) {
                SetStageLightmap(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    CurrentState->Lightmap);
                StageIndex++;
            }
        } else if (StageIndex < MaxTextures && !LightmapFirst && UseLightmap && !UseLighting) {
            SetStageLightmap(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                CurrentState->Lightmap);
            StageIndex++;
        } else if (StageIndex < MaxTextures && !UseLightmap && UseLighting) {
            if (StageIndex) {
                SetStageCurrentModulate(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    Shader->ModulateStaticLighting2X);
                StageIndex++;
            }
        } else if (UseLighting || (!LightmapFirst && UseLightmap)) {
            CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
            PassIndex++;
            StageIndex = 0;
            CurrentState->Passes[PassIndex] = MaterialStates.Get(&DefaultMaterialState);
            CurrentState->Passes[PassIndex]->ZWrite = 0;
            SetStageLightmapAlone(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                CurrentState->Lightmap, UseLighting);
            StageIndex++;
            if (UseLighting && !UseLightmap && !Shader->ModulateStaticLighting2X) {
                CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_DESTCOLOR;
                CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_ZERO;
            } else {
                CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_DESTCOLOR;
                CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_SRCCOLOR;
                CurrentState->Passes[PassIndex]->FogColor = FColor(127, 127, 127, 0);
                CurrentState->Passes[PassIndex]->OverrideFogColor = 1;
            }
            CurrentState->Passes[PassIndex]->TwoSided = Shader->TwoSided;
            CurrentState->Passes[PassIndex]->AlphaBlending = 1;
        }

        UBOOL MaskInAlpha = 0;
        if (!SelfIlluminationOnly && Shader->SelfIllumination) {
            FModifierInfo SelfIlluminationModifierInfo = ModifierInfo;
            FModifierInfo MaskModifierInfo = ModifierInfo;
            UBitmapMaterial *SelfIlluminationBitmap =
                CheckMaterial<UBitmapMaterial>(this, Shader->SelfIllumination,
                    &SelfIlluminationModifierInfo, 0);
            UBitmapMaterial *MaskBitmap =
                CheckMaterial<UBitmapMaterial>(this, Shader->SelfIlluminationMask,
                    &MaskModifierInfo, 0);

            if (PassIndex == 0 && StageIndex < MaxTextures - 1 && SelfIlluminationBitmap &&
                MaskBitmap) {
                Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
                SetStageTexture(MaskBitmap, Stage);
                Stage->AlphaArg1 = D3DTA_TEXTURE;
                Stage->AlphaArg2 = D3DTA_CURRENT;
                Stage->AlphaOp = D3DTOP_SELECTARG1;
                Stage->ColorArg2 = D3DTA_CURRENT;
                Stage->ColorOp = D3DTOP_SELECTARG2;
                SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    &MaskModifierInfo);
                StageIndex++;
                SetStageEnvironment(SelfIlluminationBitmap,
                    &CurrentState->Passes[PassIndex]->Stages[StageIndex]);
                SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    &SelfIlluminationModifierInfo);
                StageIndex++;
                MaskInAlpha = 1;
            } else {
                CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
                PassIndex++;
                StageIndex = 0;
                CurrentState->Passes[PassIndex] = MaterialStates.Get(&DefaultMaterialState);
                CurrentState->Passes[PassIndex]->ZWrite = 0;
                CurrentState->Passes[PassIndex]->TwoSided = Shader->TwoSided;
                if (!SetMaterialStages(Shader->SelfIllumination, PassIndex, StageIndex,
                    ExtraStages, ModifierInfo, 0, 0)) {
                    return 0;
                }
                if (Shader->SelfIlluminationMask == Shader->SelfIllumination) {
                    CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
                    CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_INVSRCALPHA;
                    CurrentState->Passes[PassIndex]->AlphaBlending = 1;
                } else {
                    if (!MaskBitmap || StageIndex >= MaxTextures) {
                        return 0;
                    }
                    Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
                    SetStageTexture(MaskBitmap, Stage);
                    Stage->AlphaArg1 = D3DTA_TEXTURE;
                    Stage->AlphaArg2 = D3DTA_CURRENT;
                    Stage->AlphaOp = D3DTOP_SELECTARG1;
                    Stage->ColorArg2 = D3DTA_CURRENT;
                    Stage->ColorOp = D3DTOP_SELECTARG2;
                    SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                        &MaskModifierInfo);
                    StageIndex++;
                    CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
                    CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_INVSRCALPHA;
                    CurrentState->Passes[PassIndex]->AlphaBlending = 1;
                }
            }
        }

        if (RenDev->DetailTextures && CurrentState->DetailTextureEnabled) {
            UMaterial *Detail = 0;
            FLOAT DetailScale;
            if (Shader->Detail) {
                Detail = Shader->Detail;
                DetailScale = Shader->DetailScale;
            } else {
                UTexture *Texture = CheckMaterial<UTexture>(this, Diffuse, 0, 0);
                if (Texture) {
                    Detail = Texture->Detail;
                    DetailScale = Texture->DetailScale;
                }
            }
            if (Detail) {
                FModifierInfo DetailModifierInfo = ModifierInfo;
                DetailModifierInfo.Scale(DetailScale);
                UBitmapMaterial *DetailBitmap =
                    CheckMaterial<UBitmapMaterial>(this, Detail, &DetailModifierInfo, 0);
                if (DetailBitmap) {
                    SetDetailStage(DetailBitmap, PassIndex, StageIndex, ExtraStages,
                        DetailModifierInfo, 0);
                }
            }
        }

        if (Shader->Specular) {
            FModifierInfo SpecularModifierInfo = ModifierInfo;
            FModifierInfo MaskModifierInfo = ModifierInfo;
            UBitmapMaterial *SpecularBitmap =
                CheckMaterial<UBitmapMaterial>(this, Shader->Specular, &SpecularModifierInfo, 0);
            UBitmapMaterial *MaskBitmap =
                CheckMaterial<UBitmapMaterial>(this, Shader->SpecularityMask, &MaskModifierInfo, 0);
            UConstantMaterial *MaskConstant =
                CheckMaterial<UConstantMaterial>(this, Shader->SpecularityMask, &MaskModifierInfo,
                    0);

            if (PassIndex == 0 && StageIndex < MaxTextures && SpecularBitmap &&
                (!Shader->SpecularityMask ||
                (Shader->SpecularityMask == Shader->Diffuse && !MaskInAlpha) || MaskConstant)) {
                if (MaskConstant) {
                    BYTE Alpha =
                        MaskConstant->GetColor(LockedViewport->Actor->Level->TimeSeconds).A;
                    CurrentState->Passes[PassIndex]->TextureFactor =
                        FColor(Alpha, Alpha, Alpha, Alpha);
                }
                SetStageSpecular(SpecularBitmap,
                    &CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    Shader->SpecularityMask != 0, MaskConstant != 0);
                SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    &SpecularModifierInfo);
                StageIndex++;
            } else if (PassIndex == 0 && StageIndex < MaxTextures - 1 && SpecularBitmap &&
                MaskBitmap) {
                Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
                SetStageTexture(MaskBitmap, Stage);
                Stage->AlphaArg1 = D3DTA_TEXTURE;
                Stage->AlphaArg2 = D3DTA_CURRENT;
                Stage->AlphaOp = D3DTOP_SELECTARG1;
                Stage->ColorArg2 = D3DTA_CURRENT;
                Stage->ColorOp = D3DTOP_SELECTARG2;
                SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    &MaskModifierInfo);
                StageIndex++;
                Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
                SetStageTexture(SpecularBitmap, Stage);
                Stage->AlphaArg1 = D3DTA_CURRENT;
                Stage->AlphaOp = D3DTOP_SELECTARG1;
                Stage->ColorArg1 = D3DTA_CURRENT;
                Stage->ColorArg2 = D3DTA_TEXTURE;
                Stage->ColorOp = D3DTOP_MODULATEALPHA_ADDCOLOR;
                SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    &SpecularModifierInfo);
                StageIndex++;
            } else {
                CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
                PassIndex++;
                StageIndex = 0;
                CurrentState->Passes[PassIndex] = MaterialStates.Get(&DefaultMaterialState);
                CurrentState->Passes[PassIndex]->ZWrite = 0;
                CurrentState->Passes[PassIndex]->TwoSided = Shader->TwoSided;
                if (!SetMaterialStages(Shader->Specular, PassIndex, StageIndex, ExtraStages,
                    ModifierInfo, 0, 0)) {
                    return 0;
                }
                if (!Shader->SpecularityMask) {
                    CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_ONE;
                    CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_ONE;
                    CurrentState->Passes[PassIndex]->AlphaBlending = 1;
                    CurrentState->Passes[PassIndex]->OverrideFogColor = 1;
                    CurrentState->Passes[PassIndex]->FogColor = FColor(0, 0, 0, 0);
                } else {
                    if (MaskConstant || !MaskBitmap || StageIndex >= MaxTextures) {
                        return 0;
                    }
                    Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
                    SetStageTexture(MaskBitmap, Stage);
                    Stage->AlphaArg1 = D3DTA_TEXTURE;
                    Stage->AlphaArg2 = D3DTA_CURRENT;
                    Stage->AlphaOp = D3DTOP_SELECTARG1;
                    Stage->ColorArg2 = D3DTA_CURRENT;
                    Stage->ColorOp = D3DTOP_SELECTARG2;
                    SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                        &MaskModifierInfo);
                    StageIndex++;
                    CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
                    CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_ONE;
                    CurrentState->Passes[PassIndex]->AlphaBlending = 1;
                    CurrentState->Passes[PassIndex]->OverrideFogColor = 1;
                    CurrentState->Passes[PassIndex]->FogColor = FColor(0, 0, 0, 0);
                }
            }
        }
    } else {
        if (!SetMaterialStages(Diffuse, PassIndex, StageIndex, ExtraStages, ModifierInfo, 0,
            LightmapFirst)) {
            return 0;
        }

        if (UseLighting) {
            if (StageIndex == 1) {
                SetStageDiffuseModulate(&CurrentState->Passes[PassIndex]->Stages[0], 0);
            } else {
                if (StageIndex >= MaxTextures + MaxExtraStages) {
                    return 0;
                }
                SetStageCurrentModulate(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    Shader->ModulateStaticLighting2X);
                StageIndex++;
                if (MaxExtraStages) {
                    ExtraStages++;
                }
            }
        }
        if (UseLightmap) {
            if (StageIndex >= MaxTextures + ExtraStages) {
                return 0;
            }
            SetStageLightmap(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                CurrentState->Lightmap);
            StageIndex++;
        }

        if (Opacity != Diffuse) {
            FModifierInfo OpacityModifierInfo =
                ModifyOpacityTexture ? ModifierInfo : FModifierInfo();
            UBitmapMaterial *OpacityBitmap =
                CheckMaterial<UBitmapMaterial>(this, Opacity, &OpacityModifierInfo, 0);
            if (OpacityBitmap) {
                if (StageIndex >= MaxTextures + ExtraStages) {
                    return 0;
                }
                Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
                SetStageTexture(OpacityBitmap, Stage);
                Stage->AlphaArg1 = D3DTA_TEXTURE;
                Stage->AlphaArg2 = D3DTA_CURRENT;
                Stage->AlphaOp = D3DTOP_SELECTARG1;
                Stage->ColorArg2 = D3DTA_CURRENT;
                Stage->ColorOp = D3DTOP_SELECTARG2;
                SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    &OpacityModifierInfo);
                StageIndex++;
            } else {
                UConstantMaterial *OpacityConstant =
                    CheckMaterial<UConstantMaterial>(this, Opacity, &OpacityModifierInfo, 0);
                if (OpacityConstant) {
                    if (StageIndex >= MaxTextures + ExtraStages) {
                        return 0;
                    }
                    FColor Color =
                        OpacityConstant->GetColor(LockedViewport->Actor->Level->TimeSeconds);
                    if (CurrentState->Passes[PassIndex]->TextureFactor &&
                        CurrentState->Passes[PassIndex]->TextureFactor != Color) {
                        return 0;
                    }
                    CurrentState->Passes[PassIndex]->TextureFactor = Color;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_TFACTOR;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                    CurrentState->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG1;
                    StageIndex++;
                } else {
                    UVertexColor *OpacityColor =
                        CheckMaterial<UVertexColor>(this, Opacity, &OpacityModifierInfo, 0);
                    if (!OpacityColor || StageIndex >= MaxTextures + ExtraStages) {
                        return 0;
                    }
                    SetStageVertexColor(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                        OpacityColor);
                    StageIndex++;
                }
            }
        }

        if (!SelfIlluminationOnly && Shader->SelfIllumination) {
            CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
            PassIndex++;
            StageIndex = 0;
            CurrentState->Passes[PassIndex] = MaterialStates.Get(&DefaultMaterialState);
            CurrentState->Passes[PassIndex]->ZWrite = 0;
            CurrentState->Passes[PassIndex]->TwoSided = Shader->TwoSided;

            FModifierInfo OpacityModifierInfo =
                ModifyOpacityTexture ? ModifierInfo : FModifierInfo();
            UBitmapMaterial *OpacityBitmap =
                CheckMaterial<UBitmapMaterial>(this, Opacity, &OpacityModifierInfo, 0);
            if (!OpacityBitmap) {
                return 0;
            }
            FModifierInfo MaskModifierInfo = ModifierInfo;
            UBitmapMaterial *MaskBitmap =
                CheckMaterial<UBitmapMaterial>(this, Shader->SelfIlluminationMask,
                    &MaskModifierInfo, 0);
            if (!SetMaterialStages(Shader->SelfIllumination, PassIndex, StageIndex, ExtraStages,
                ModifierInfo, 0, 0)) {
                return 0;
            }
            if (!MaskBitmap || StageIndex >= MaxTextures - 1) {
                return 0;
            }
            Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
            SetStageTexture(MaskBitmap, Stage);
            Stage->AlphaArg1 = D3DTA_TEXTURE;
            Stage->AlphaArg2 = D3DTA_CURRENT;
            Stage->AlphaOp = D3DTOP_SELECTARG1;
            Stage->ColorArg2 = D3DTA_CURRENT;
            Stage->ColorOp = D3DTOP_SELECTARG2;
            SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                &MaskModifierInfo);
            StageIndex++;
            Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
            SetStageTexture(OpacityBitmap, Stage);
            Stage->AlphaArg1 = D3DTA_TEXTURE;
            Stage->AlphaArg2 = D3DTA_CURRENT;
            Stage->AlphaOp = D3DTOP_MODULATE;
            Stage->ColorArg2 = D3DTA_CURRENT;
            Stage->ColorOp = D3DTOP_SELECTARG2;
            SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                &OpacityModifierInfo);
            StageIndex++;
            CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
            CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_INVSRCALPHA;
            CurrentState->Passes[PassIndex]->AlphaBlending = 1;
        }

        if (Shader->Specular) {
            FModifierInfo MaskModifierInfo = ModifierInfo;
            UBitmapMaterial *MaskBitmap =
                CheckMaterial<UBitmapMaterial>(this, Shader->SpecularityMask, &MaskModifierInfo, 0);
            UConstantMaterial *MaskConstant =
                CheckMaterial<UConstantMaterial>(this, Shader->SpecularityMask, &MaskModifierInfo,
                    0);

            CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
            PassIndex++;
            StageIndex = 0;
            CurrentState->Passes[PassIndex] = MaterialStates.Get(&DefaultMaterialState);
            CurrentState->Passes[PassIndex]->ZWrite = 0;
            CurrentState->Passes[PassIndex]->TwoSided = Shader->TwoSided;
            if (SetMaterialStages(Shader->Specular, PassIndex, StageIndex, ExtraStages,
                ModifierInfo, 0, 0)) {
                if (Shader->SpecularityMask) {
                    if (MaskConstant || !MaskBitmap || StageIndex >= MaxTextures) {
                        return 0;
                    }
                    Stage = &CurrentState->Passes[PassIndex]->Stages[StageIndex];
                    SetStageTexture(MaskBitmap, Stage);
                    Stage->AlphaArg1 = D3DTA_TEXTURE;
                    Stage->AlphaArg2 = D3DTA_CURRENT;
                    Stage->AlphaOp = D3DTOP_SELECTARG1;
                    Stage->ColorArg2 = D3DTA_CURRENT;
                    Stage->ColorOp = D3DTOP_SELECTARG2;
                    SetStageTransform(&CurrentState->Passes[PassIndex]->Stages[StageIndex],
                        &MaskModifierInfo);
                    StageIndex++;
                }
                CurrentState->Passes[PassIndex]->SrcBlend =
                    Shader->SpecularityMask ? D3DBLEND_SRCALPHA : D3DBLEND_ONE;
                CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_ONE;
                CurrentState->Passes[PassIndex]->AlphaBlending = 1;
                CurrentState->Passes[PassIndex]->OverrideFogColor = 1;
                CurrentState->Passes[PassIndex]->FogColor = FColor(0, 0, 0, 0);
            } else {
                return 0;
            }
        }
    }

    if (ModifierInfo.ModifyFramebufferBlending) {
        SetFramebufferBlending(&ModifierInfo);
    } else {
        switch (Shader->OutputBlending) {
        case OB_Normal:
            if (Opacity) {
                CurrentState->Passes[0]->SrcBlend = D3DBLEND_SRCALPHA;
                CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCALPHA;
                CurrentState->Passes[0]->AlphaBlending = 1;
                CurrentState->Passes[0]->AlphaTest = 1;
                CurrentState->Passes[0]->ZWrite = 0;
            } else {
                CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
                CurrentState->Passes[0]->DestBlend = D3DBLEND_ZERO;
                CurrentState->Passes[0]->AlphaBlending = 0;
                CurrentState->Passes[0]->AlphaTest = 0;
                CurrentState->Passes[0]->ZWrite = 1;
            }
            break;
        case OB_Masked:
            CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
            CurrentState->Passes[0]->DestBlend = D3DBLEND_ZERO;
            CurrentState->Passes[0]->AlphaBlending = 0;
            CurrentState->Passes[0]->AlphaTest = 1;
            CurrentState->Passes[0]->AlphaRef = 127;
            CurrentState->Passes[0]->ZWrite = 1;
            break;
        case OB_Modulate:
            CurrentState->Passes[0]->SrcBlend = D3DBLEND_DESTCOLOR;
            CurrentState->Passes[0]->DestBlend = D3DBLEND_SRCCOLOR;
            CurrentState->Passes[0]->AlphaBlending = 1;
            CurrentState->Passes[0]->ZWrite = 0;
            CurrentState->Passes[0]->OverrideFogColor = 1;
            CurrentState->Passes[0]->FogColor = FColor(127, 127, 127, 0);
            break;
        case OB_Translucent:
            CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
            CurrentState->Passes[0]->DestBlend = D3DBLEND_ONE;
            CurrentState->Passes[0]->AlphaBlending = 1;
            CurrentState->Passes[0]->ZWrite = 0;
            CurrentState->Passes[0]->OverrideFogColor = 1;
            CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
            break;
        case OB_Brighten:
            CurrentState->Passes[0]->SrcBlend = D3DBLEND_ONE;
            CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCCOLOR;
            CurrentState->Passes[0]->AlphaBlending = 1;
            CurrentState->Passes[0]->ZWrite = 0;
            CurrentState->Passes[0]->OverrideFogColor = 1;
            CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
            break;
        case OB_Darken:
            CurrentState->Passes[0]->SrcBlend = D3DBLEND_ZERO;
            CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCCOLOR;
            CurrentState->Passes[0]->AlphaBlending = 1;
            CurrentState->Passes[0]->ZWrite = 0;
            CurrentState->Passes[0]->OverrideFogColor = 1;
            CurrentState->Passes[0]->FogColor = FColor(0, 0, 0, 0);
            break;
        case OB_Invisible:
            CurrentState->Passes[0]->SrcBlend = D3DBLEND_ZERO;
            CurrentState->Passes[0]->DestBlend = D3DBLEND_ONE;
            CurrentState->Passes[0]->AlphaBlending = 1;
            CurrentState->Passes[0]->ZWrite = 0;
            break;
        }
        CurrentState->Passes[0]->TwoSided = Shader->TwoSided;
    }
    CurrentState->Passes[0]->FillMode = Shader->Wireframe ? FM_Wireframe : FM_Solid;

    if (ModifierInfo.ModifyColor) {
        if (ModifierInfo.AlphaBlend && CurrentState->Passes[0]->SrcBlend == D3DBLEND_ONE &&
            CurrentState->Passes[0]->DestBlend == D3DBLEND_ZERO) {
            CurrentState->Passes[0]->SrcBlend = D3DBLEND_SRCALPHA;
            CurrentState->Passes[0]->DestBlend = D3DBLEND_INVSRCALPHA;
        }
        SetStageTextureFactor(&CurrentState->Passes[0]->Stages[StageIndex]);
        CurrentState->Passes[0]->TextureFactor = ModifierInfo.Color;
        CurrentState->Passes[0]->AlphaBlending |= ModifierInfo.AlphaBlend;
        CurrentState->Passes[0]->TwoSided |= ModifierInfo.TwoSided;
        StageIndex++;
    }

    CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
    PassIndex++;
    CurrentState->NumPasses = PassIndex;
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_SetShaderMaterial(FD3DRenderInterface *RI, UShader *Shader,
    const FModifierInfo &ModifierInfo)
{
    return RI->SetShaderMaterial(Shader, ModifierInfo);
}
