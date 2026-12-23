// versus_d3d_lit_setup_shader.cpp -- what a shader material becomes in the setup that draws a
// material's opacity together with its lighting
//
// Class and member names are invented unless a comment says otherwise.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_lit_setup_stages.h"

/*
================
FD3DLitOpacitySetup::SetShaderStages

The vertex lighting and the lightmap alone for an opaque shader. Otherwise one pass takes the alpha
from the opacity material, or from the diffuse material when the shader has no other. Lighting that
finds no free stage goes to a second pass.
================
*/
UBOOL FD3DLitOpacitySetup::SetShaderStages(FD3DRenderInterface *RI, UShader *Shader,
    FModifierInfo ModifierInfo)
{
    FD3DStageState *Stage;
    INT MaxTextures = RI->RenDev->MaxSimultaneousTextures;
    INT MaxExtraStages = RI->RenDev->MaxTextureBlendStages - MaxTextures;
    FRenderState *State = RI->CurrentState;
    INT StageIndex = 0;
    INT PassIndex = 0;
    INT ExtraStages = 0;
    UMaterial *Diffuse = Shader->Diffuse;
    UBOOL UseLightmap = State->Lightmap != 0;
    UBOOL UseLighting = State->UseStaticLighting || State->UseDynamicLighting;

    if (Shader->SelfIllumination && !Shader->SelfIlluminationMask) {
        Diffuse = Shader->SelfIllumination;
        UseLighting = 0;
        UseLightmap = 0;
    }

    UBOOL LightmapFirst =
        UseLightmap && !ModifierInfo.ModifyFramebufferBlending && RI->EffectAlpha;

    UMaterial *Opacity = Shader->Opacity;
    UBOOL ModifyOpacityTexture = 1;
    if (ModifierInfo.ModifyOpacity) {
        Opacity = ModifierInfo.Opacity;
        ModifyOpacityTexture = !ModifierInfo.OpacityOverrideTexModifier;
    }

    UBOOL AlphaTest = (Shader->OutputBlending == OB_Normal && Opacity) ||
        Shader->OutputBlending == OB_Masked ||
        (ModifierInfo.ModifyColor && ModifierInfo.AlphaBlend);
    INT AlphaRef = Shader->OutputBlending == OB_Masked ? 127 : 0;

    if (!AlphaTest) {
        SetStageLighting(&State->Passes[PassIndex]->Stages[StageIndex], LightmapFirst,
            State->Lightmap, UseLighting);
        StageIndex++;
    } else if (!Opacity || Opacity == Diffuse) {
        if (!RI->SetMaterialStages(Diffuse, PassIndex, StageIndex, ExtraStages, ModifierInfo, 0,
                0)) {
            return 0;
        }

        if (StageIndex == 1) {
            if (UseLighting) {
                Stage = &State->Passes[PassIndex]->Stages[0];
                Stage->AlphaArg2 = D3DTA_DIFFUSE;
                Stage->ColorArg2 = D3DTA_DIFFUSE;
                Stage->ColorOp = D3DTOP_SELECTARG2;
            }
            if (UseLightmap) {
                SetStageLightmap(&State->Passes[PassIndex]->Stages[StageIndex], State->Lightmap,
                    LightmapFirst);
                StageIndex++;
            }
        } else if (StageIndex < MaxTextures && UseLightmap && !UseLighting) {
            SetStageLightmap(&State->Passes[PassIndex]->Stages[StageIndex], State->Lightmap,
                LightmapFirst);
            StageIndex++;
        } else if (StageIndex < MaxTextures && !UseLightmap && UseLighting) {
            if (StageIndex) {
                SetStageDiffuse(&State->Passes[PassIndex]->Stages[StageIndex]);
                StageIndex++;
            }
        } else if (UseLighting || UseLightmap) {
            State->Passes[PassIndex]->StagesUsed = StageIndex;
            PassIndex++;
            StageIndex = 0;
            State->Passes[PassIndex] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
            State->Passes[PassIndex]->ZWrite = 0;
            SetStageLighting(&State->Passes[PassIndex]->Stages[StageIndex], LightmapFirst,
                State->Lightmap, UseLighting);
            StageIndex++;
            State->Passes[PassIndex]->AlphaBlending = 0;
            State->Passes[PassIndex]->ZWrite = 0;
            State->Passes[PassIndex]->AlphaTest = 0;
            State->Passes[PassIndex]->ZTest = 2;
        }
    } else {
        if (UseLighting) {
            if (StageIndex >= MaxTextures + MaxExtraStages) {
                return 0;
            }
            SetStageDiffuse(&State->Passes[PassIndex]->Stages[StageIndex]);
            StageIndex++;
            if (MaxExtraStages) {
                ExtraStages++;
            }
        }
        if (UseLightmap) {
            if (StageIndex >= MaxTextures + ExtraStages) {
                return 0;
            }
            SetStageLightmap(&State->Passes[PassIndex]->Stages[StageIndex], State->Lightmap,
                LightmapFirst);
            StageIndex++;
        }

        FModifierInfo OpacityModifierInfo =
            ModifyOpacityTexture ? ModifierInfo : FModifierInfo();
        UBitmapMaterial *OpacityBitmap =
            CheckMaterial<UBitmapMaterial>(RI, Opacity, &OpacityModifierInfo, 0);
        if (OpacityBitmap) {
            if (StageIndex >= MaxTextures + ExtraStages) {
                return 0;
            }
            Stage = &State->Passes[PassIndex]->Stages[StageIndex];
            RI->SetStageTexture(OpacityBitmap, Stage);
            Stage->AlphaArg1 = D3DTA_TEXTURE;
            Stage->AlphaArg2 = D3DTA_CURRENT;
            Stage->AlphaOp = D3DTOP_SELECTARG1;
            Stage->ColorArg2 = D3DTA_CURRENT;
            Stage->ColorOp = D3DTOP_SELECTARG2;
            RI->SetStageTransform(&State->Passes[PassIndex]->Stages[StageIndex],
                &OpacityModifierInfo);
            StageIndex++;
        } else {
            UConstantMaterial *OpacityConstant =
                CheckMaterial<UConstantMaterial>(RI, Opacity, &OpacityModifierInfo, 0);
            if (OpacityConstant) {
                if (StageIndex >= MaxTextures + ExtraStages) {
                    return 0;
                }
                FColor Color =
                    OpacityConstant->GetColor(RI->LockedViewport->Actor->Level->TimeSeconds);
                if (State->Passes[PassIndex]->TextureFactor &&
                    State->Passes[PassIndex]->TextureFactor != Color) {
                    return 0;
                }
                State->Passes[PassIndex]->TextureFactor = Color;
                State->Passes[PassIndex]->Stages[StageIndex].AlphaArg1 = D3DTA_TFACTOR;
                State->Passes[PassIndex]->Stages[StageIndex].AlphaOp = D3DTOP_SELECTARG1;
                State->Passes[PassIndex]->Stages[StageIndex].ColorArg1 = D3DTA_CURRENT;
                State->Passes[PassIndex]->Stages[StageIndex].ColorOp = D3DTOP_SELECTARG2;
                StageIndex++;
            } else {
                UVertexColor *OpacityColor =
                    CheckMaterial<UVertexColor>(RI, Opacity, &OpacityModifierInfo, 0);
                if (OpacityColor && StageIndex < MaxTextures + ExtraStages) {
                    RI->SetStageVertexColor(&State->Passes[PassIndex]->Stages[StageIndex],
                        OpacityColor);
                    StageIndex++;
                } else {
                    return 0;
                }
            }
        }
    }

    State->Passes[0]->AlphaBlending = 0;
    State->Passes[0]->AlphaTest = AlphaTest;
    State->Passes[0]->AlphaRef = AlphaRef;
    State->Passes[0]->ZWrite = 1;
    State->Passes[0]->ZTest = 1;
    State->Passes[0]->TwoSided = Shader->TwoSided;
    State->Passes[0]->FillMode = Shader->Wireframe ? FM_Wireframe : FM_Solid;
    State->Passes[PassIndex]->StagesUsed = StageIndex;
    PassIndex++;
    State->NumPasses = PassIndex;
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_SetShaderStages(FD3DLitOpacitySetup *Setup, FD3DRenderInterface *RI, UShader *Shader,
    const FModifierInfo &ModifierInfo)
{
    return Setup->SetShaderStages(RI, Shader, ModifierInfo);
}
