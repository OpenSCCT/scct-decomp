// versus_d3d_fixed_shader.cpp -- the setup of a UShader for cards that have no pixel shaders. Its
// only caller is the seventh virtual function (slot at 0x10c0bec8) of the class whose vtable starts
// at 0x10c0beb0. The class keeps the placeholder of versus_d3d_fixed_lit_specular.cpp. The method
// carries the name of the render interface's version.

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_d3d_material_stages.h"

class UnnamedMaterialSetup_10c0bec8 {
public:
    UBOOL SetShaderMaterial(FD3DRenderInterface *RI, UShader *Shader, FModifierInfo ModifierInfo);
};

/*
================
UnnamedMaterialSetup_10c0bec8::SetShaderMaterial

The diffuse material multiplied with the frame buffer, then the self illumination, the detail
texture and the specular material, in one pass where the stages allow it.
================
*/
UBOOL UnnamedMaterialSetup_10c0bec8::SetShaderMaterial(FD3DRenderInterface *RI, UShader *Shader,
    FModifierInfo ModifierInfo)
{
    FD3DStageState *Stage;
    INT MaxTextures = RI->RenDev->MaxSimultaneousTextures;
    INT StageIndex = 0;
    INT PassIndex = 0;
    INT ExtraStages = 0;
    UMaterial *Diffuse = Shader->Diffuse;
    UBOOL SelfIlluminationOnly = 0;

    if (Shader->SelfIllumination && !Shader->SelfIlluminationMask) {
        Diffuse = Shader->SelfIllumination;
        SelfIlluminationOnly = 1;
    }

    if (!RI->SetMaterialStages(Diffuse, PassIndex, StageIndex, ExtraStages, ModifierInfo, 0, 0)) {
        return 0;
    }

    if (SelfIlluminationOnly) {
        RI->CurrentState->Passes[0]->AlphaBlending = 0;
    } else {
        RI->CurrentState->Passes[0]->AlphaBlending = 1;
        RI->CurrentState->Passes[0]->SrcBlend = D3DBLEND_DESTCOLOR;
        if (RI->CurrentState->LightingModulate2X) {
            RI->CurrentState->Passes[0]->DestBlend = D3DBLEND_SRCCOLOR;
        } else {
            RI->CurrentState->Passes[0]->DestBlend = D3DBLEND_ZERO;
        }
    }
    RI->CurrentState->Passes[0]->ZWrite = 0;
    RI->CurrentState->Passes[0]->ZTest = 2;     // where the depth is equal
    RI->CurrentState->Passes[0]->TwoSided = Shader->TwoSided;

    if (!SelfIlluminationOnly && Shader->SelfIllumination) {
        FModifierInfo MaskModifierInfo = ModifierInfo;
        UBitmapMaterial *MaskBitmap =
            CheckMaterial<UBitmapMaterial>(RI, Shader->SelfIlluminationMask, &MaskModifierInfo, 0);

        RI->CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
        PassIndex++;
        StageIndex = 0;
        RI->CurrentState->Passes[PassIndex] = RI->MaterialStates.Get(&RI->DefaultMaterialState);
        RI->CurrentState->Passes[PassIndex]->ZWrite = 0;
        RI->CurrentState->Passes[PassIndex]->TwoSided = Shader->TwoSided;
        if (!RI->SetMaterialStages(Shader->SelfIllumination, PassIndex, StageIndex, ExtraStages,
                ModifierInfo, 0, 0)) {
            return 0;
        }
        if (Shader->SelfIlluminationMask == Shader->SelfIllumination) {
            RI->CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
            RI->CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_INVSRCALPHA;
            RI->CurrentState->Passes[PassIndex]->AlphaBlending = 1;
        } else {
            if (!MaskBitmap || StageIndex >= MaxTextures) {
                return 0;
            }
            Stage = &RI->CurrentState->Passes[PassIndex]->Stages[StageIndex];
            RI->SetStageTexture(MaskBitmap, Stage);
            Stage->AlphaArg1 = D3DTA_TEXTURE;
            Stage->AlphaArg2 = D3DTA_CURRENT;
            Stage->AlphaOp = D3DTOP_SELECTARG1;
            Stage->ColorArg2 = D3DTA_CURRENT;
            Stage->ColorOp = D3DTOP_SELECTARG2;
            RI->SetStageTransform(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
                &MaskModifierInfo);
            StageIndex++;
            RI->CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
            RI->CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_INVSRCALPHA;
            RI->CurrentState->Passes[PassIndex]->AlphaBlending = 1;
        }
    }

    if (RI->RenDev->DetailTextures && RI->CurrentState->DetailTextureEnabled) {
        UMaterial *Detail = 0;
        FLOAT DetailScale;
        if (Shader->Detail) {
            Detail = Shader->Detail;
            DetailScale = Shader->DetailScale;
        } else {
            UTexture *Texture = CheckMaterial<UTexture>(RI, Diffuse, 0, 0);
            if (Texture) {
                Detail = Texture->Detail;
                DetailScale = Texture->DetailScale;
            }
        }
        if (Detail) {
            FModifierInfo DetailModifierInfo = ModifierInfo;
            DetailModifierInfo.Scale(DetailScale);
            UBitmapMaterial *DetailBitmap =
                CheckMaterial<UBitmapMaterial>(RI, Detail, &DetailModifierInfo, 0);
            if (DetailBitmap) {
                RI->SetDetailStage(DetailBitmap, PassIndex, StageIndex, ExtraStages,
                    DetailModifierInfo, 0);
            }
        }
    }

    if (Shader->Specular) {
        FModifierInfo SpecularModifierInfo = ModifierInfo;
        FModifierInfo MaskModifierInfo = ModifierInfo;
        UBitmapMaterial *SpecularBitmap =
            CheckMaterial<UBitmapMaterial>(RI, Shader->Specular, &SpecularModifierInfo, 0);
        UBitmapMaterial *MaskBitmap =
            CheckMaterial<UBitmapMaterial>(RI, Shader->SpecularityMask, &MaskModifierInfo, 0);
        UConstantMaterial *MaskConstant =
            CheckMaterial<UConstantMaterial>(RI, Shader->SpecularityMask, &MaskModifierInfo, 0);

        if (PassIndex == 0 && StageIndex < MaxTextures && SpecularBitmap &&
            (!Shader->SpecularityMask || Shader->SpecularityMask == Shader->Diffuse ||
            MaskConstant)) {
            if (MaskConstant) {
                BYTE Alpha =
                    MaskConstant->GetColor(RI->LockedViewport->Actor->Level->TimeSeconds).A;
                RI->CurrentState->Passes[PassIndex]->TextureFactor =
                    FColor(Alpha, Alpha, Alpha, Alpha);
            }
            RI->SetStageSpecular(SpecularBitmap,
                &RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
                Shader->SpecularityMask != 0, MaskConstant != 0);
            RI->SetStageTransform(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
                &SpecularModifierInfo);
            StageIndex++;
        } else if (PassIndex == 0 && StageIndex < MaxTextures - 1 && SpecularBitmap &&
            MaskBitmap) {
            Stage = &RI->CurrentState->Passes[PassIndex]->Stages[StageIndex];
            RI->SetStageTexture(MaskBitmap, Stage);
            Stage->AlphaArg1 = D3DTA_TEXTURE;
            Stage->AlphaArg2 = D3DTA_CURRENT;
            Stage->AlphaOp = D3DTOP_SELECTARG1;
            Stage->ColorArg2 = D3DTA_CURRENT;
            Stage->ColorOp = D3DTOP_SELECTARG2;
            RI->SetStageTransform(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
                &MaskModifierInfo);
            StageIndex++;
            Stage = &RI->CurrentState->Passes[PassIndex]->Stages[StageIndex];
            RI->SetStageTexture(SpecularBitmap, Stage);
            Stage->AlphaArg1 = D3DTA_CURRENT;
            Stage->AlphaOp = D3DTOP_SELECTARG1;
            Stage->ColorArg1 = D3DTA_CURRENT;
            Stage->ColorArg2 = D3DTA_TEXTURE;
            Stage->ColorOp = D3DTOP_MODULATEALPHA_ADDCOLOR;
            RI->SetStageTransform(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
                &SpecularModifierInfo);
            StageIndex++;
        } else {
            RI->CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
            PassIndex++;
            StageIndex = 0;
            RI->CurrentState->Passes[PassIndex] =
                RI->MaterialStates.Get(&RI->DefaultMaterialState);
            RI->CurrentState->Passes[PassIndex]->ZWrite = 0;
            RI->CurrentState->Passes[PassIndex]->TwoSided = Shader->TwoSided;
            if (!RI->SetMaterialStages(Shader->Specular, PassIndex, StageIndex, ExtraStages,
                    ModifierInfo, 0, 0)) {
                return 0;
            }
            if (!Shader->SpecularityMask) {
                RI->CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_ONE;
                RI->CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_ONE;
                RI->CurrentState->Passes[PassIndex]->AlphaBlending = 1;
                RI->CurrentState->Passes[PassIndex]->OverrideFogColor = 1;
                RI->CurrentState->Passes[PassIndex]->FogColor = FColor(0, 0, 0, 0);
            } else {
                if (MaskConstant || !MaskBitmap || StageIndex >= MaxTextures) {
                    return 0;
                }
                Stage = &RI->CurrentState->Passes[PassIndex]->Stages[StageIndex];
                RI->SetStageTexture(MaskBitmap, Stage);
                Stage->AlphaArg1 = D3DTA_TEXTURE;
                Stage->AlphaArg2 = D3DTA_CURRENT;
                Stage->AlphaOp = D3DTOP_SELECTARG1;
                Stage->ColorArg2 = D3DTA_CURRENT;
                Stage->ColorOp = D3DTOP_SELECTARG2;
                RI->SetStageTransform(&RI->CurrentState->Passes[PassIndex]->Stages[StageIndex],
                    &MaskModifierInfo);
                StageIndex++;
                RI->CurrentState->Passes[PassIndex]->SrcBlend = D3DBLEND_SRCALPHA;
                RI->CurrentState->Passes[PassIndex]->DestBlend = D3DBLEND_ONE;
                RI->CurrentState->Passes[PassIndex]->AlphaBlending = 1;
                RI->CurrentState->Passes[PassIndex]->OverrideFogColor = 1;
                RI->CurrentState->Passes[PassIndex]->FogColor = FColor(0, 0, 0, 0);
            }
        }
    }

    RI->CurrentState->Passes[0]->FillMode = Shader->Wireframe ? FM_Wireframe : FM_Solid;
    RI->CurrentState->Passes[PassIndex]->StagesUsed = StageIndex;
    PassIndex++;
    RI->CurrentState->NumPasses = PassIndex;
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_SetFixedShader(UnnamedMaterialSetup_10c0bec8 *Setup, FD3DRenderInterface *RI,
    UShader *Shader, const FModifierInfo &ModifierInfo)
{
    return Setup->SetShaderMaterial(RI, Shader, ModifierInfo);
}
